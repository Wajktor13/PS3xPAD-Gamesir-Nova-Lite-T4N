#ifndef XPAD_SERIES_H
#define XPAD_SERIES_H
#include <stdint.h>
#include <string.h>

/* Microsoft 045e:0b12, wired GIP data interface only. Protocol reference:
 * https://github.com/torvalds/linux/blob/master/drivers/input/joystick/xpad.c
 * The byte layout produced here is the existing 20-byte wired XInput
 * format, including little-endian stick values for the PPU mapper. */
typedef struct {
  uint8_t enabled, configured, init, sequence, attempts;
  uint8_t guide, ack, ack_seq, valid, last[20];
  uint8_t dirty, left, right, motor_logs;
  uint64_t next, stop_at;
  uint64_t refresh_due, refresh_until, stats_due;
  uint16_t fresh_count, refresh_count;
  uint8_t stats_logs;
} SeriesState;

static inline int series_interface(uint8_t number, uint8_t alt, uint8_t cls,
                                   uint8_t subclass, uint8_t protocol) {
  return number == 0 && alt == 0 && cls == 0xff && subclass == 0x47 && protocol == 0xd0;
}

static inline uint8_t series_trigger(const uint8_t *p) {
  unsigned v = p[0] | ((unsigned)p[1] << 8);
  return v >= 1023 ? 255 : (uint8_t)(v >> 2);
}

static inline int series_input(SeriesState *s, const uint8_t *p, int n, uint8_t *out) {
  if (n < 4 || n > 64 || (p[1] & 0x0f) || p[3] > n - 4) return 0;
  if (p[0] == 7 && p[3] >= 2) {
    /* Guide arrives separately. Keep the latest ordinary pad state. */
    if (p[1] & 0x10) {
      s->ack = 1;
      s->ack_seq = p[2];
    }
    s->guide = (p[4] & 3) ? 4 : 0;
    if (!s->valid) return 0;
    s->last[3] = (s->last[3] & ~4u) | s->guide;
  } else if (p[0] == 0x20 && p[3] >= 14) {
    uint8_t face = p[4], misc = p[5];
    memset(s->last, 0, sizeof(s->last));
    s->last[1] = 20;
    s->last[2] = (misc & 0xcf) | ((face & 0x0c) << 2);
    s->last[3] = (face & 0xf0) | ((misc >> 4) & 3) | s->guide;
    s->last[4] = series_trigger(p + 6);
    s->last[5] = series_trigger(p + 8);
    memcpy(s->last + 6, p + 10, 8);
    s->valid = 1;
  } else return 0;
  memcpy(out, s->last, 20);
  return 1;
}

/* Return at most one packet per worker tick. No USB output is generated
 * before successful configuration or while a previous packet is in flight. */
static inline int series_next(SeriesState *s, uint64_t now, uint8_t out[13]) {
  if (!s->configured || now < s->next) return 0;
  memset(out, 0, 13);
  out[1] = 0x20;
  if (s->ack) {
    s->ack = 0;
    out[0] = 1; out[2] = s->ack_seq; out[3] = 9;
    out[5] = 7; out[6] = 0x20; out[7] = 2;
    return 13;
  }
  if (s->init == 3 && !s->valid && s->attempts < 3) s->init = 0;
  if (s->init < 3) {
    out[2] = s->sequence++;
    s->next = now + 10000;
    switch (s->init++) {
      case 0:
        ++s->attempts;
        out[0] = 5; out[3] = 1;
        return 5;
      case 1:
        out[0] = 10; out[3] = 3; out[5] = 1; out[6] = 20;
        return 7;
      default:
        out[0] = 6; out[3] = 2; out[4] = 1;
        if (!s->valid) s->next = now + 600000;
        return 6;
    }
  }
  if (s->stop_at && now >= s->stop_at) {
    s->left = s->right = 0;
    s->stop_at = 0;
    s->dirty = 1;
  }
  if (!s->dirty || !s->valid) return 0;
  s->dirty = 0;
  out[0] = 9; out[1] = 0; out[2] = s->sequence++; out[3] = 9;
  out[5] = 15; out[8] = s->left >> 1; out[9] = s->right >> 1;
  out[10] = out[12] = 255;
  return 13;
}
#endif
