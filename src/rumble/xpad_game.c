/* Rumble-only companion. Install as xpad_rumble.sprx for R12.
 * Forward actuator requests on their original port. Leave input, pad identity
 * and player assignments entirely to the game and the boot plugin.
 */
#include <stdint.h>
#include <string.h>
#include <sys/prx.h>
#include <sys/event.h>
#include <sys/ppu_thread.h>
#include <sys/timer.h>
#include <cell/pad.h>
#include <cell/cell_fs.h>
#include "../ps3/xpad_rumble.h"

#define XPAD_GAME_LOG_PATH "/dev_hdd0/plugins/ps3xpad/xpad_game.log"
#define OPD_ADDR_MIN 0x00010000u
#define OPD_ADDR_MAX 0x10000000u

SYS_MODULE_INFO(xpad_game, 0, 1, 0);
SYS_MODULE_START(xpad_game_start);
SYS_MODULE_STOP(xpad_game_stop);

int xpad_game_start(uint64_t arg);
int xpad_game_stop(void);

/* SDK 4.75 omits the cross-process port type and connect wrapper.
 * lv2 requires type 3 for sys_event_port_connect_ipc (see RPCS3 sys_event.h). */
#define XPAD_EVENT_PORT_IPC 3
static inline int32_t xpad_event_port_connect_ipc(sys_event_port_t event_port_id,
                                                   sys_ipc_key_t event_queue_key) {
  system_call_2(SYS_EVENT_PORT_CONNECT_IPC, event_port_id, event_queue_key);
  return_to_user_prog(int32_t);
}

/* -------------------------------------------------------------------------
 * Tiny runtime log. It is intentionally append-only and best effort: a log
 * failure must never affect input or game startup.
 * ------------------------------------------------------------------------- */

static void game_log(const char *text, int32_t truncate) {
  int32_t fd;
  uint64_t written;
  int32_t flags = CELL_FS_O_WRONLY | CELL_FS_O_CREAT;

  flags |= truncate ? CELL_FS_O_TRUNC : CELL_FS_O_APPEND;
  if (cellFsOpen(XPAD_GAME_LOG_PATH, flags, &fd, NULL, 0) != CELL_FS_SUCCEEDED) return;
  cellFsWrite(fd, text, (uint64_t)strlen(text), &written);
  cellFsWrite(fd, "\n", 1, &written);
  cellFsClose(fd);
}

static void game_log_code(const char *text, int32_t code) {
  static const char hex[] = "0123456789ABCDEF";
  char line[160];
  uint32_t value = (uint32_t)code;
  uint32_t i, n = 0;

  while (text[n] != 0 && n < sizeof(line) - 14) {
    line[n] = text[n];
    n++;
  }
  line[n++] = ' ';
  line[n++] = '(';
  line[n++] = '0';
  line[n++] = 'x';
  for (i = 0; i < 8; i++) {
    line[n++] = hex[(value >> (28 - i * 4)) & 0x0f];
  }
  line[n++] = ')';
  line[n] = 0;
  game_log(line, 0);
}

/* -------------------------------------------------------------------------
 * Shared-OPD detours. On PS3 ELFv1 a function pointer addresses the pair
 * {entry, TOC}. System-library importers share that pair, so replacing both
 * words redirects every caller in the process without patching executable
 * instructions or relying on firmware-specific prologues.
 * ------------------------------------------------------------------------- */

typedef struct xpad_opd_detour {
  uint32_t *opd;
  uint32_t saved[2];
} XPAD_OPD_DETOUR_t;

static int32_t opd_plausible(uint32_t addr) {
  return(addr >= OPD_ADDR_MIN && addr < OPD_ADDR_MAX);
}

static int32_t opd_install(void *target, void *replacement,
                           XPAD_OPD_DETOUR_t *detour) {
  uint32_t *opd, *rep;

  if (target == NULL || replacement == NULL || detour == NULL) return(-1);
  opd = (uint32_t *)target;
  rep = (uint32_t *)replacement;
  if (!opd_plausible((uint32_t)(uintptr_t)opd) ||
      !opd_plausible((uint32_t)(uintptr_t)rep)) return(-1);

  detour->opd = opd;
  detour->saved[0] = opd[0];
  detour->saved[1] = opd[1];
  __asm__ __volatile__("sync" ::: "memory");
  if ((((uintptr_t)opd | (uintptr_t)rep) & 7) == 0) {
    *(volatile uint64_t *)opd = *(const uint64_t *)rep;
  } else {
    opd[0] = rep[0];
    opd[1] = rep[1];
  }
  __asm__ __volatile__("sync" ::: "memory");
  return(0);
}

static void opd_remove(XPAD_OPD_DETOUR_t *detour) {
  if (detour == NULL || detour->opd == NULL) return;
  if (((uintptr_t)detour->opd & 7) == 0) {
    uint64_t saved;
    memcpy(&saved, detour->saved, sizeof(saved));
    *(volatile uint64_t *)detour->opd = saved;
  } else {
    detour->opd[0] = detour->saved[0];
    detour->opd[1] = detour->saved[1];
  }
  __asm__ __volatile__("sync" ::: "memory");
  detour->opd = NULL;
}


static XPAD_OPD_DETOUR_t g_act_detour;
static sys_event_port_t g_rumble_port;

/* Connect once before publishing the hook. There is no file I/O, mutex,
 * retry loop or reconnect in a game thread. The boot plugin coalesces motor values and
 * stops motors on exit or inactivity. A full queue drops the current update.
 */
static int32_t hook_padSetActDirect(uint32_t port_no, CellPadActParam *param) {
  typedef int32_t (*original_t)(uint32_t, CellPadActParam *);
  original_t original = (original_t)(void *)g_act_detour.saved;
  if (param != NULL && port_no < CELL_PAD_MAX_PORT_NUM) {
    (void)sys_event_port_send(g_rumble_port, (uint64_t)port_no,
                              (uint64_t)param->motor[1],
                              param->motor[0] ? 0xffULL : 0ULL);
  }
  if (original == NULL) return CELL_PAD_ERROR_UNINITIALIZED;
  return original(port_no, param);
}

/* Only the worker touches the log and event queue during a normal start.
 * Allow the Cobra startup thread to finish before installing the hook.
 * The delay separates the stages for diagnosis, it is not a loader signal. */
static sys_ppu_thread_t worker_id;
static int worker_created;

static int initialize_rumble(void) {
  int32_t r;
  r = sys_event_port_create(&g_rumble_port, XPAD_EVENT_PORT_IPC, SYS_EVENT_PORT_NO_NAME);
  if (r != CELL_OK) {
    game_log_code("rumble IPC create failed", r);
    return 1;
  }
  game_log("worker: event port created", 0);
  r = xpad_event_port_connect_ipc(g_rumble_port, RUMBLE_IPC_KEY);
  if (r != CELL_OK) {
    sys_event_port_destroy(g_rumble_port);
    game_log_code("rumble IPC connect failed", r);
    return 1;
  }
  game_log("worker: R10 queue connected, installing actuator hook", 0);
  if (opd_install((void *)cellPadSetActDirect, (void *)hook_padSetActDirect,
                  &g_act_detour) != 0) {
    sys_event_port_disconnect(g_rumble_port);
    sys_event_port_destroy(g_rumble_port);
    game_log("worker: cellPadSetActDirect installation failed", 0);
    return 1;
  }
  game_log("worker: cellPadSetActDirect installed", 0);
  return 0;
}

static void rumble_worker(uint64_t sentinel) {
  int result;
  sys_timer_usleep(250000);
  game_log("XPAD Nova rumble-only test 2: worker started", 1);
  game_log(sentinel ? "entry: BADADD00 return marker present" :
                      "entry: BADADD00 return marker absent", 0);
  result = initialize_rumble();
  game_log(result ? "worker: inactive, exiting" : "worker: ready, exiting", 0);
  sys_ppu_thread_exit((uint64_t)result);
}

/* This module is exclusively for the manual Cobra loader, which
 * starts the entry point on a dedicated joinable thread. Do not use as a
 * library loaded synchronously by the game. Like xpadd_start in the boot
 * plugin, end that thread directly. Only the SDK worker uses the TLS wrapper. */
int xpad_game_start(uint64_t arg) {
  uint64_t lr;
  int32_t r;
  (void)arg;
  __asm__ __volatile__("mflr %0" : "=r"(lr));
  r = sys_ppu_thread_create(&worker_id, rumble_worker, (lr >> 32) == 0xBADADD00u,
                            1100, 0x4000, SYS_PPU_THREAD_CREATE_JOINABLE,
                            "XPAD rumble init");
  worker_created = (r == CELL_OK);
  if (!worker_created) {
    game_log("XPAD Nova rumble-only test 2: inactive", 1);
    game_log_code("worker creation failed", r);
  }
  system_call_1(41, (uint64_t)SYS_PRX_RESIDENT);
  return SYS_PRX_RESIDENT;
}

int xpad_game_stop(void) {
  uint64_t result = 0;
  if (worker_created) {
    if (sys_ppu_thread_join(worker_id, &result) != CELL_OK)
      return SYS_PRX_STOP_FAILED;
    worker_created = 0;
  }
  if (g_act_detour.opd != NULL) {
    opd_remove(&g_act_detour);
    sys_event_port_disconnect(g_rumble_port);
    sys_event_port_destroy(g_rumble_port);
  }
  return SYS_PRX_STOP_OK;
}
