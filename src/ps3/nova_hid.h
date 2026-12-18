#ifndef NOVA_HID_H
#define NOVA_HID_H

/* Nova Lite HID -> 20-byte Xbox 360 wire format. Decode short HID items
 * instead of assuming a fixed report ID, axis width or byte offset.
 * Button positions: SDL_GameControllerDB, 3537:1041 (Nova Lite). */
typedef struct {
  uint16_t bit;
  uint8_t width;
  int32_t min, max;
} NovaField;

typedef struct {
  NovaField button[15], axis[6], hat;
  int id, bits;
} NovaMap;

static int nova_signed(uint32_t v, int bytes) {
  if (bytes == 1) return (int8_t)v;
  if (bytes == 2) return (int16_t)v;
  return (int32_t)v;
}

static int nova_parse(NovaMap *map, const uint8_t *desc, int len) {
  int page = 0, width = 0, count = 0, lo = 0, hi = 0, id = 0;
  int usages[32], n = 0, first = -1, depth = 0, game = 0;
  int pos = 0, axes = 0;
  memset(map, 0, sizeof(*map));
  map->id = -1;
  while (pos < len) {
    int tag = desc[pos++], size = tag & 3, i;
    uint32_t v = 0;
    if (size == 3) size = 4;
    if (tag == 0xfe || pos + size > len) return 0;
    for (i = 0; i < size; i++) v |= (uint32_t)desc[pos++] << (8*i);
    switch (tag & 0xfc) {
      case 0x04: page = v & 65535; break;
      case 0x14: lo = nova_signed(v, size); break;
      case 0x24: hi = lo < 0 ? nova_signed(v, size) : (int)v; break;
      case 0x74: width = (int)v; break;
      case 0x84: id = v & 255; break;
      case 0x94: count = (int)v; break;
      case 0xa4: case 0xb4: return 0; /* no global push/pop */
      case 0x08: if (n < 32) usages[n++] = v & 65535; break;
      case 0x18: first = v & 65535; break;
      case 0xa0:
        ++depth;
        if (!game && page == 1 && n && (usages[0] == 4 || usages[0] == 5))
          game = depth;
        break;
      case 0xc0:
        if (!depth) return 0;
        if (depth-- == game) game = 0;
        break;
      case 0x80:
        if (!game) break;
        if (map->id < 0) {
          map->id = id;
          map->bits = id ? 8 : 0;
        }
        if (map->id != id) break;
        if (width < 1 || width > 32 || count < 1 || count > 512 ||
            map->bits + width * count > 512) return 0;
        for (i = 0; i < count; ++i, map->bits += width) {
          int u = i < n ? usages[i] : first >= 0 ? first + i : -1;
          NovaField *f = NULL;
          if ((v & 3) != 2 || width > 16) continue;
          if (page == 9 && u >= 1 && u <= 15) f = &map->button[u-1];
          if (page == 1 && u == 0x39) f = &map->hat;
          if (page == 1 && u >= 0x30 && u <= 0x35 && axes < 6)
            f = &map->axis[axes++];
          /* Simulation controls: Brake = LT, Accelerator = RT. */
          if (page == 2 && u == 0xc5) f = &map->axis[5];
          if (page == 2 && u == 0xc4) f = &map->axis[4];
          if (f) {
            if (lo < -32768 || hi > 65535 || hi <= lo) return 0;
            f->bit = map->bits;
            f->width = width;
            f->min = lo;
            f->max = hi;
          }
        }
        break;
    }
    if ((tag & 12) == 0) { n = 0; first = -1; }
  }
  return !depth && axes >= 4 && map->button[0].width && map->hat.width;
}

static int nova_value(const NovaField *f, const uint8_t *p) {
  int i, v = 0;
  for (i = 0; i < f->width; ++i) {
    int b = f->bit + i;
    v |= ((p[b >> 3] >> (b & 7)) & 1) << i;
  }
  if (f->min < 0 && v >= (1 << (f->width - 1))) v -= 1 << f->width;
  return v;
}

static int nova_scale(const NovaField *f, const uint8_t *p) {
  int v = nova_value(f, p), range = f->max - f->min;
  if (v <= f->min) return 0;
  if (v >= f->max) return 255;
  return ((v - f->min) * 255 + range / 2) / range;
}

static int nova_decode(const NovaMap *map, const uint8_t *p, int len, uint8_t *out) {
  /* Masks in USB little-endian order. */
  static const uint16_t buttons[15] = {
    0x1000,0x2000,0,0x4000,0x8000,0,0x100,0x200,0,0,32,16,0x400,64,128
  };
  static const uint8_t dpad[8] = {1,9,8,10,2,6,4,5};
  int i, hat;
  uint16_t mask = 0;
  if (!map->bits || len * 8 < map->bits || (map->id && p[0] != map->id)) return 0;
  memset(out, 0, 20);
  out[1] = 20;
  for (i = 0; i < 15; i++)
    if (nova_value(&map->button[i], p)) mask |= buttons[i];
  hat = nova_value(&map->hat, p) - map->hat.min;
  if (hat >= 0 && hat < 8) mask |= dpad[hat];
  out[2] = mask & 255;
  out[3] = mask >> 8;
  for (i = 0; i < 2; i++) {
    const NovaField *t = &map->axis[5-i];
    out[4+i] = t->width ? nova_scale(t, p) : nova_value(&map->button[8+i], p) * 255;
  }
  for (i = 0; i < 4; i++) {
    int value = nova_scale(&map->axis[i], p);
    out[7+2*i] = (i & 1 ? 255 - value : value) ^ 128;
  }
  return 1;
}
#endif
