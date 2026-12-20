#ifndef __XPAD_RUMBLE_H__
#define __XPAD_RUMBLE_H__

// The boot plugin forwards motor values from one game companion at a time.
// The R11 companion (xpad_game.sprx) can remap player ports. The rumble-only
// companion (xpad_rumble.sprx) preserves the original port and sends only
// motor events. R12 and both companions use the same event queue key.
//
// The virtual controller API accepts input but has no corresponding read
// for game vibration requests. Each companion captures cellPadSetActDirect
// inside the game and sends those requests to the boot plugin over IPC.

// lv2 event-queue / event-port IPC key, ASCII "xpadrumb". Non-zero so the
// queue is an IPC (cross-process) queue that the game side can reach with
// sys_event_port_connect_ipc().
#define RUMBLE_IPC_KEY   0x7870616472756d62ULL // "xpadrumb"

// Reserved data1 value used once by xpad_game.sprx after its hooks are
// installed. The VSH half turns this acknowledgement into an on-screen toast,
// so the user sees confirmation only after the game module really started.
#define XPAD_EV_GAME_READY 0x5850414447414D45ULL // "XPADGAME"

// Filesystem fallback for the ready acknowledgement. Some HEN/Cobra builds
// allow the game SPRX to start normally but reject cross-process event-port
// connections. The game writes this tiny marker after installing its hooks;
// the VSH plugin consumes and removes it. Rumble still prefers the event
// queue, while the activation toast remains reliable on those firmwares.
#define XPAD_GAME_READY_PATH  "/dev_hdd0/plugins/ps3xpad/xpad_game.ready"
#define XPAD_GAME_READY_MAGIC 0x58505244U // "XPRD"

typedef struct xpad_game_ready_file {
  uint32_t magic;
  uint32_t hook_count;
  uint32_t process_id;
} XPAD_GAME_READY_FILE_t;

/* Size written by the legacy companion. The VSH reader accepts it so replacing the two
   modules in either order cannot turn an old ready marker into an error. */
#define XPAD_GAME_READY_V1_SIZE 8U

// Queued events the VSH side buffers before the game side's send blocks/drops.
// Rumble updates are low-rate (a handful per second per pad), so a shallow
// queue is plenty and keeps latency low.
#define RUMBLE_QUEUE_DEPTH 8

// Wire format: each sys_event carries three data words.
//   data1 = pad port   (libpad port number, 0..6). This is the game's
//                       cellPadSetActDirect() port_no on the sender side and
//                       equals the driver's cellPadLddGetPortNo() value - a
//                       single system-wide libpad namespace, so both agree.
//   data2 = left  / large / low-frequency motor value (0..255)
//   data3 = right / small / high-frequency motor value (0..255)
//
// Only the full companion sends a ready event:
//   data1 = XPAD_EV_GAME_READY
//   data2 = number of successfully installed game hooks (R11 has five)
//   data3 = PID of the game process that installed them
//
// PS3's CellPadActParam exposes motor[0] = small motor (on/off, 0 or 1) and
// motor[1] = large motor (0..255). The game side maps:
//   left  (data2) <- motor[1]                (large, already 0..255)
//   right (data3) <- motor[0] ? 0xFF : 0x00  (small is on/off on PS3)
// which lines up with the Xbox 360 rumble command byte order used by both
// xpad_set_rumble() (wired) and xpadw_set_rumble() (wireless).
#define RUMBLE_EV_PORT(ev)  ((int32_t)((ev) & 0xFF))
#define RUMBLE_EV_LVAL(ev)  ((uint8_t)((ev) & 0xFF))
#define RUMBLE_EV_RVAL(ev)  ((uint8_t)((ev) & 0xFF))

#endif // __XPAD_RUMBLE_H__
