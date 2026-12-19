#ifndef XPAD_PAD_SOLO_H
#define XPAD_PAD_SOLO_H

#include "pad_pair.h"

/* In MK only, map a lone virtual PS3 Controller 3 to game Controller 1.
 * Keep Controller 2 empty. Physical Controllers 1 and 3 are exchanged so
 * that polling a hidden port cannot consume the same report twice. */
static int solo_info(PadPair *solo, CellPadInfo2 *info) {
  unsigned i;
  if (!info || info->max_connect < 3 || info->now_connect != 1 ||
      (info->system_info & CELL_PAD_INFO_INTERCEPTED) ||
      !(info->port_status[2] & CELL_PAD_STATUS_CONNECTED) ||
      info->device_type[2] != CELL_PAD_DEV_TYPE_LDD) {
    pair_reset(solo);
    return 0;
  }
  for (i = 0; i < CELL_PAD_MAX_PORT_NUM; i++) {
    if (i != 2 && (info->port_status[i] & CELL_PAD_STATUS_CONNECTED)) {
      pair_reset(solo);
      return 0;
    }
  }
  if (!solo->active || (info->port_status[2] & CELL_PAD_STATUS_ASSIGN_CHANGES))
    solo->valid[0] = 0;
  info->max_connect = 2;
  info->device_type[0] = CELL_PAD_DEV_TYPE_STANDARD;
  info->port_status[0] = info->port_status[2] &
                         (CELL_PAD_STATUS_CONNECTED | CELL_PAD_STATUS_ASSIGN_CHANGES);
  if (!solo->active) info->port_status[0] |= CELL_PAD_STATUS_ASSIGN_CHANGES;
  info->device_capability[0] = info->device_capability[2];
  info->port_setting[0] = info->port_setting[2];
  info->port_setting[2] = info->port_status[2] = 0;
  info->device_type[2] = info->device_capability[2] = 0;
  solo->active = 1;
  return 1;
}

static uint32_t solo_source(const PadPair *solo, uint32_t port) {
  if (solo->active && (port == 0 || port == 2)) return 2 - port;
  return port;
}

static void solo_data(PadPair *solo, uint32_t port, int32_t result, CellPadData *data) {
  if (!solo->active || port != 0) return;
  if (result == 0 && data && (data->len == 20 || data->len == 24)) {
    memset(data->button + 8, 0, (data->len - 8) * sizeof(data->button[0]));
    data->len = 8;
  }
  pair_data(solo, port, result, data);
}
#endif
