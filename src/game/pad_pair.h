#ifndef XPAD_PAD_PAIR_H
#define XPAD_PAD_PAIR_H

#include <stdint.h>
#include <string.h>
#include <cell/pad/pad_codes.h>

/* Manual two-player layout for Mortal Kombat, Controllers 1 and 3. */
typedef struct {
  uint8_t active;
  uint8_t valid[2];
  uint16_t last[2][8];
} PadPair;

static void pair_reset(PadPair *pair) {
  pair->active = pair->valid[0] = pair->valid[1] = 0;
}

static int pair_info(PadPair *pair, CellPadInfo2 *info) {
  if (!info || info->max_connect != 14 || info->now_connect != 2 ||
      (info->system_info & CELL_PAD_INFO_INTERCEPTED) ||
      !(info->port_status[0] & CELL_PAD_STATUS_CONNECTED) ||
      (info->port_status[1] & CELL_PAD_STATUS_CONNECTED) ||
      !(info->port_status[2] & CELL_PAD_STATUS_CONNECTED) ||
      info->device_type[0] != CELL_PAD_DEV_TYPE_STANDARD ||
      info->device_type[2] != CELL_PAD_DEV_TYPE_LDD) {
    pair_reset(pair);
    return 0;
  }

  if ((info->port_status[0] | info->port_status[2]) & CELL_PAD_STATUS_ASSIGN_CHANGES)
    pair->valid[0] = pair->valid[1] = 0;
  info->max_connect = 2;
  info->port_status[1] = info->port_status[2];
  if (!pair->active) info->port_status[1] |= CELL_PAD_STATUS_ASSIGN_CHANGES;
  info->port_setting[1] = info->port_setting[2];
  info->device_capability[1] = info->device_capability[2];
  info->device_type[1] = CELL_PAD_DEV_TYPE_STANDARD;
  info->port_status[2] = info->port_setting[2] = 0;
  info->device_type[2] = info->device_capability[2] = 0;
  pair->active = 1;
  return 1;
}

static uint32_t pair_source(const PadPair *pair, uint32_t port) {
  if (pair->active && (port == 1 || port == 2)) return 3 - port;
  return port;
}

/* A successful zero-length read means unchanged. Keep one basic report
 * per player. A release replaces the cached press just like any other
 * change. Never replay a report across an error or a change of format. */
static void pair_data(PadPair *pair, uint32_t port, int32_t result, CellPadData *data) {
  if (!pair->active || port >= 2) return;
  if (result != 0 || !data || (data->len != 0 && data->len != 8)) {
    pair->valid[port] = 0;
    return;
  }
  if (data->len == 8) {
    data->button[0] = 0;
    data->button[1] = 0x74;
    memcpy(pair->last[port], data->button, sizeof(pair->last[port]));
    pair->valid[port] = 1;
  } else if (pair->valid[port]) {
    memcpy(data->button, pair->last[port], sizeof(pair->last[port]));
    data->len = 8;
  }
}
#endif
