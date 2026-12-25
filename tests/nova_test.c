#include <stdint.h>
#include <string.h>
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "../src/ps3/nova_hid.h"

/* Synthetic gamepad with report ID, 15 buttons, hat, sticks and pedals. */
static const uint8_t descriptor[] = {
  5,1, 9,5, 0xa1,1, 0x85,3,
  5,9, 0x19,1, 0x29,15, 0x15,0, 0x25,1, 0x75,1, 0x95,15, 0x81,2,
  0x95,1, 0x81,3,
  5,1, 9,0x39, 0x15,1, 0x25,8, 0x75,4, 0x81,0x42, 0x81,3,
  9,48, 9,49, 9,50, 9,53, 0x15,0, 0x26,255,0, 0x75,8, 0x95,4, 0x81,2,
  5,2, 9,0xc5, 9,0xc4, 0x95,2, 0x81,2, 0xc0
};

int main(void) {
  NovaMap map;
  uint8_t p[] = {3,1,0x10,2,128,127,255,0,64,200}, out[20];
  for (int i = 0; i < (int)sizeof(descriptor); i++)
    assert(!nova_parse(&map, descriptor, i));
  assert(nova_parse(&map, descriptor, sizeof(descriptor)));
  assert(map.id == 3 && map.bits == 80);
  assert(!nova_decode(&map,p,9,out));
  assert(nova_decode(&map,p,10,out));
  assert(out[0] == 0 && out[1] == 20 && out[2] == 9 && out[3] == 0x14);
  assert(out[4] == 64 && out[5] == 200);
  assert(!out[7] && !out[9] && out[11] == 127 && out[13] == 127);
  p[0] = 4;
  assert(!nova_decode(&map,p,10,out));
  p[0] = 3;
  p[3] = 0;
  p[1] = p[2] = 255;
  assert(nova_decode(&map,p,10,out));
  assert(out[2] == 0xf0 && out[3] == 0xf7);
  uint8_t d[sizeof(descriptor)-2];
  memcpy(d,descriptor,6);
  memcpy(d+6,descriptor+8,sizeof(d)-6);
  assert(nova_parse(&map,d,sizeof(d)));
  assert(nova_decode(&map,p+1,9,out) && out[3] == 0xf7);
  /* A vendor-defined HID interface must not be a controller. */
  d[1] = 0xff;
  assert(!nova_parse(&map,d,sizeof(d)));
  puts("Nova HID decoder tests passed");
  return 0;
}
