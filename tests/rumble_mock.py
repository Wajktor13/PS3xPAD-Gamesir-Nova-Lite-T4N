"""Generate a host test for the Nova motor queue using the production helpers."""
from pathlib import Path

source = (Path(__file__).resolve().parents[1] / "src/ps3/main.c").read_text()

def section(start, end):
    begin = source.index(start)
    print(source[begin:source.index(end, begin)])

print(r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "xbox_series.h"
#define CELL_OK 0
#define MAX_UNIT_NUM 4
#define block(mutex) ((void)0)
#define unblock(mutex) ((void)0)
#define xlog(...) ((void)0)
#define xlog_code(...) ((void)0)
typedef struct xpad_unit {
    SeriesState series;
    int nova, pid, o_pipe, closing, out_busy, last_port;
    uint8_t nova_rumble_left, nova_rumble_right, nova_rumble_dirty;
    uint8_t nova_rumble_logs;
    uint64_t nova_rumble_retry_at, nova_rumble_stop_at;
    int32_t (*set_rumble)(struct xpad_unit *, uint8_t, uint8_t);
} XPAD_UNIT_t;
static struct { XPAD_UNIT_t *units[MAX_UNIT_NUM]; } XPAD;
static uint64_t now;
static uint64_t time_now_usec(void) { return now; }
static int calls, fail;
static uint8_t last_left, last_right;
static int32_t send(XPAD_UNIT_t *unit, uint8_t left, uint8_t right) {
    calls++;
    last_left = left;
    last_right = right;
    return fail ? -1 : CELL_OK;
}
""")
section("static void nova_request_rumble(", "static void route_rumble(int32_t port, uint8_t lval, uint8_t rval) {")
print(r"""
int main(void) {
    XPAD_UNIT_t pad = {.nova=1, .pid=0x1040, .o_pipe=1, .set_rumble=send};
    XPAD.units[0] = &pad;
    nova_request_rumble(&pad, 80, 255);
    nova_poll_rumble(&pad, now);
    assert(calls == 1 && last_left == 80 && last_right == 255);
    assert(!pad.nova_rumble_dirty);
    pad.out_busy = 1;
    nova_request_rumble(&pad, 99, 255);
    nova_stop_all_rumble();
    nova_poll_rumble(&pad, now);
    assert(calls == 1 && pad.nova_rumble_dirty);
    pad.out_busy = 0;
    fail = 1;
    nova_poll_rumble(&pad, now);
    assert(calls == 2 && !last_left && !last_right && pad.nova_rumble_dirty);
    fail = 0;
    nova_poll_rumble(&pad, now);
    assert(calls == 2);
    now += 50000;
    nova_poll_rumble(&pad, now);
    assert(calls == 3 && !pad.nova_rumble_dirty);
    nova_request_rumble(&pad, 100, 0);
    nova_poll_rumble(&pad, now);
    assert(calls == 4 && last_left == 100);
    now += 10000000;
    nova_poll_rumble(&pad, now);
    assert(calls == 5 && !last_left && !last_right);
    pad.pid = 0x2106;
    nova_request_rumble(&pad, 100, 0);
    nova_poll_rumble(&pad, now);
    assert(calls == 5);
    puts("Nova rumble queue tests passed");
    return 0;
}
""")
