"""Emit a host C test with the real USB callbacks and mocked PS3 APIs.
Compile the output with tests and src/ps3 on the include path.
"""
from pathlib import Path
src = (Path(__file__).resolve().parents[1] / "src/ps3/main.c").read_text(encoding="utf-8")

def section(start, end):
    i = src.index(start)
    print(src[i:src.index(end, i)])

print(r"""
#define main test_decoder
#include "nova_test.c"
#undef main
#include "ControlStruct.h"
#include "xbox_series.h"
#define CELL_OK 0
#define CELL_PAD_OK 0
#define USB_REQUEST_GET_DESCRIPTOR 6
#define XTYPE_XBOX360 1
#define XTYPE_XBOX360W 2
#define PTYPE_PS4 3
#define PTYPE_PS5 4
#define RINGBUF_SIZE 10
#define MAX_XPAD_DATA_LEN 66
#define XPAD_OUT_LEN 16
typedef int sys_mutex_t;
typedef struct { uint8_t bmRequestType,bRequest; uint16_t wValue,wIndex,wLength; } UsbDeviceRequest;
""")
section("typedef struct xpad_unit {", "} XPAD_UNIT_t;")
print(r"""
} XPAD_UNIT_t;
#define block(x)
#define unblock(x)
#define xlog(...)
#define xlog_code(...)
#define xlog_dev(...)
#define cellUsbdSetInterface(...) 0
static int handle[1], registered, delivered, reads, requests;
static uint8_t xpad_led[4], last[20];
static UsbDeviceRequest control[5];
static void data_transfer(XPAD_UNIT_t *unit);
static uint64_t now_us=2000000;
static uint64_t time_now_usec(void) { return now_us; }
#define cellUsbdInterruptTransfer(...) (reads++,0)
#define cellUsbdControlTransfer(pipe, request, ...) (control[requests++] = *(request),0)
static int register_ldd_controller(XPAD_UNIT_t *u) { u->number=0; registered++; return 0; }
#define unregister_ldd_controller(x)
#define notify_pad_connected(x)
static int xpad_read_report(int id, uint8_t *p) { delivered++; memcpy(last,p,20); return 0; }
""")
section("static char *append_str(char *dst, const char *src) {", "static char *append_hex32(char *dst, uint32_t v) {")
section("static int32_t unit_submit_begin(XPAD_UNIT_t *unit) {", "static void unit_free(XPAD_UNIT_t *unit) {")
section("static int32_t xpad_read_input(XPAD_UNIT_t *unit, void *data) {", "static int32_t xpad_set_led(XPAD_UNIT_t *unit, uint8_t led) {")
print(r"""
static XPAD_UNIT_t *start(int pid,int n) {
  static union { XPAD_UNIT_t u; uint8_t storage[sizeof(XPAD_UNIT_t)+64]; } mem;
  XPAD_UNIT_t *u=&mem.u;
  memset(&mem,0,sizeof(mem));
  u->nova=1; u->vid=0x3537; u->pid=pid; u->xtype=XTYPE_XBOX360;
  u->pending=1; u->number=-1; u->hid_count=n;
  u->hid_length[0]=86; u->hid_length[1]=29;
  registered=delivered=reads=requests=0;
  set_config_done(0,0,u);
  return u;
}
int main(void) {
  uint8_t buf[66];
  XPAD_UNIT_t *u=start(0x2106,1);
  assert(requests==1 && control[0].wValue==0x2200);
  nova_control_done(0,29,u);
  xpad_read_input(u,buf);
  assert(!reads && !registered && !delivered && !u->pending);
  u=start(0x1040,2);
  assert(reads==1 && requests==1 && u->pending==2);
  nova_control_done(0,86,u);
  nova_control_done(0,29,u);
  assert(requests==3 && control[2].bmRequestType==0xc1 && control[2].wLength==20);
  nova_control_done(0,20,u);
  data_transfer_done(0,3,u);
  xpad_read_input(u,buf);
  assert(!registered && !delivered);
  u->data[1]=20; u->data[3]=16;
  data_transfer_done(0,20,u);
  u->data[3]=0;
  data_transfer_done(0,20,u);
  xpad_read_input(u,buf);
  assert(registered==1 && delivered==1 && last[3]==16);
  data_transfer_done(0,20,u);
  xpad_read_input(u,buf);
  assert(registered==1 && delivered==2 && !last[3]);
  now_us+=10000;
  xpad_read_input(u,buf);
  assert(delivered==2); /* No GameSir refresh. */
  /* First three GameSir Y taps from the two-player Sub-Zero test.
     Replay their measured millisecond offsets with two USB samples
     per worker tick. Both sample phases must preserve all six edges. */
  for (int phase=0; phase<2; ++phase) {
    const int edges[]={0,101,159,249,299,407};
    int sent=0, observed=0, previous=0;
    for (int ms=0; ms<420; ++ms) {
      if (sent<6 && ms==edges[sent]) ++sent;
      u->data[3]=(sent & 1) ? 0x80 : 0;
      data_transfer_done(0,20,u);
      if (ms%2 != phase) continue;
      xpad_read_input(u,buf);
      assert(last[3]==u->data[3]);
      if (previous!=last[3]) {
        assert(observed<6 && ms>=edges[observed] && ms<=edges[observed]+1);
        ++observed;
        previous=last[3];
      }
    }
    assert(observed==6 && !previous);
  }
  u->closing=1;
  data_transfer_done(5,0,u);
  assert(!u->pending);
  u=start(0x1041,1);
  assert(!reads && requests==1);
  memcpy(u->ctrl,descriptor,sizeof(descriptor));
  nova_control_done(0,sizeof(descriptor),u);
  assert(reads==1 && u->pending==1);
  u->data[0]=3; u->data[1]=1;
  data_transfer_done(0,10,u);
  xpad_read_input(u,buf);
  assert(registered==1 && delivered==1 && last[3]==16);
  puts("Nova USB mock tests passed");
  /* Start a Series pad using the same real completion callbacks. */
  memset(u,0,sizeof(*u)+64);
  u->series.enabled=1; u->vid=0x045e; u->pid=0x0b12;
  u->xtype=XTYPE_XBOX360; u->number=-1; u->pending=1;
  reads=registered=delivered=requests=0;
  set_config_done(0,0,u);
  assert(u->series.configured && reads==1 && !registered && !requests);
  u->data[0]=2; u->data[3]=16;
  data_transfer_done(0,20,u);
  xpad_read_input(u,buf);
  assert(!registered && !delivered);
  uint8_t sample[18]={32,0,1,14,0x14,0x41,0xff,3,0,2,1,2,3,4,5,6,7,8};
  memcpy(u->data,sample,18);
  data_transfer_done(0,17,u);
  xpad_read_input(u,buf);
  assert(!registered && !delivered);
  data_transfer_done(0,18,u);
  xpad_read_input(u,buf);
  assert(registered==1 && delivered==1 && last[2]==0x51 && last[3]==0x10);
  assert(last[4]==255 && last[5]==128 && memcmp(last+6,sample+10,8)==0);
  uint8_t guide[6]={7,0x30,9,2,1,0x5b};
  memcpy(u->data,guide,6);
  data_transfer_done(0,6,u);
  xpad_read_input(u,buf);
  assert(registered==1 && last[3]==0x14 && last[2]==0x51 && u->series.ack_seq==9);
  u->data[4]=0;
  data_transfer_done(0,6,u);
  xpad_read_input(u,buf);
  assert(last[3]==0x10);
  int before=delivered;
  now_us+=7999;
  xpad_read_input(u,buf);
  assert(delivered==before);
  now_us++;
  xpad_read_input(u,buf);
  assert(delivered==before+1 && last[3]==0x10);
  /* A real release wins even when a refresh is due. */
  now_us+=8000;
  sample[4]=sample[5]=sample[6]=sample[7]=0;
  memcpy(u->data,sample,18);
  data_transfer_done(0,18,u);
  xpad_read_input(u,buf);
  assert(delivered==before+2 && !last[3] && !last[4]);
  u->data[4]=0x10; u->data[7]=3;
  data_transfer_done(0,18,u);
  u->data[4]=0; u->data[7]=0;
  data_transfer_done(0,18,u);
  xpad_read_input(u,buf);
  assert(last[3]==0x10 && last[4]);
  now_us+=8000;
  xpad_read_input(u,buf);
  assert(!last[3] && !last[4] && delivered==before+4);
  now_us+=242000;
  xpad_read_input(u,buf);
  assert(delivered==before+4);
  data_transfer_done(0,18,u);
  xpad_read_input(u,buf);
  data_transfer_done(0x50,0,u);
  now_us+=9000;
  xpad_read_input(u,buf);
  assert(delivered==before+5);
  data_transfer_done(0,18,u);
  xpad_read_input(u,buf);
  u->closing=1;
  now_us+=9000;
  xpad_read_input(u,buf);
  assert(delivered==before+6);
  puts("Xbox refresh, edge release, expiry, failure and closing checks passed");
  data_transfer_done(5,0,u);
  assert(!u->pending);
  puts("Series USB config, reporting, Guide, truncated input and detach passed");
  return 0;
}
""")
