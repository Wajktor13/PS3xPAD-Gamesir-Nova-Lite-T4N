#ifndef XPAD_COMPANION_H
#define XPAD_COMPANION_H
#include <stdint.h>
#include <cell/pad/pad_codes.h>

#define XPAD_GAME_SPRX_PATH "/dev_hdd0/plugins/ps3xpad/xpad_game.sprx"
#define XPAD_RUMBLE_SPRX_PATH "/dev_hdd0/plugins/ps3xpad/xpad_rumble.sprx"
#define GAME_LOADER_HOLD_USEC 800000ULL

enum { COMPANION_NONE, COMPANION_FULL, COMPANION_RUMBLE };

typedef struct {
  uint64_t since;
  uint8_t mode, latched;
} CompanionHold;

/* Each controller must hold one unambiguous chord for the full interval.
 * In particular, pressing R1 and R3 together must never select R11. */
static inline uint8_t companion_hold(CompanionHold *hold, uint16_t d1,
                                     uint16_t d2, uint64_t now) {
  const uint16_t base = CELL_PAD_CTRL_SELECT | CELL_PAD_CTRL_L3;
  uint8_t mode = COMPANION_NONE;
  if ((d1 & base) == base && !(d2 & CELL_PAD_CTRL_L1)) {
    if ((d1 & CELL_PAD_CTRL_R3) && !(d2 & CELL_PAD_CTRL_R1))
      mode = COMPANION_FULL;
    if ((d2 & CELL_PAD_CTRL_R1) && !(d1 & CELL_PAD_CTRL_R3))
      mode = COMPANION_RUMBLE;
  }
  if (mode != hold->mode) {
    hold->mode = mode;
    hold->since = now;
  }
  if ((d1 & base) != base || !(d1 & CELL_PAD_CTRL_R3 || d2 & CELL_PAD_CTRL_R1))
    hold->latched = 0;
  if (mode && !hold->latched && now - hold->since >= GAME_LOADER_HOLD_USEC) {
    hold->latched = 1;
    return mode;
  }
  return COMPANION_NONE;
}

static inline const char *companion_path(uint8_t mode) {
  if (mode == COMPANION_RUMBLE) return XPAD_RUMBLE_SPRX_PATH;
  if (mode == COMPANION_FULL) return XPAD_GAME_SPRX_PATH;
  return 0;
}
#endif
