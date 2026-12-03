/**
 * @file   zcan_sys.c
 * @brief  Group 0x00 System Control: state, reset, power source, errors
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_sys.h"

// Field order = spec table order DB1..DB8. One layout per command across its
// modes, so parse checks group and cmd and leaves the mode to m->mode

static bool is_sys(zcan_msg const* m, zcan_sys_cmd cmd) {
  return m->group == ZCAN_GRP_SYSTEM && m->cmd == cmd;
}

void zcan_sys_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_state const* p) {
  zcan_msg_init(m, ZCAN_GRP_SYSTEM, ZCAN_SYS_STATE, mode, own_nid);
  zcan_put_u16(m, p->nid);                    // DB1-2
  zcan_put_u8(m, p->pin);                     // DB3
  if (mode != Z_REQ) zcan_put_u8(m, p->mode); // DB4
}

bool zcan_sys_state_parse(zcan_msg const* m, zcan_sys_state* p) {
  if (!is_sys(m, ZCAN_SYS_STATE)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->mode = m->mode == Z_REQ ? 0 : zcan_read_u8(&r);
  return r.ok;
}

void zcan_sys_reset_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_reset const* p) {
  zcan_msg_init(m, ZCAN_GRP_SYSTEM, ZCAN_SYS_RESET, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->code); // DB3-4
}

bool zcan_sys_reset_parse(zcan_msg const* m, zcan_sys_reset* p) {
  if (!is_sys(m, ZCAN_SYS_RESET)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->code = zcan_read_u16(&r);
  return r.ok;
}

void zcan_sys_power_source_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_sys_power_source const* p) {
  zcan_msg_init(m, ZCAN_GRP_SYSTEM, ZCAN_SYS_POWER_SOURCE, mode, own_nid);
  zcan_put_u16(m, p->nid);                    // DB1-2
  if (mode >= Z_EVT) zcan_put_u8(m, p->mode); // DB3
}

bool zcan_sys_power_source_parse(zcan_msg const* m, zcan_sys_power_source* p) {
  if (!is_sys(m, ZCAN_SYS_POWER_SOURCE)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->mode = m->mode >= Z_EVT ? zcan_read_u8(&r) : 0;
  return r.ok;
}

void zcan_sys_error_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_error const* p) {
  zcan_msg_init(m, ZCAN_GRP_SYSTEM, ZCAN_SYS_ERROR, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->pin);  // DB3-4
  zcan_put_u16(m, p->code); // DB5-6
}

bool zcan_sys_error_parse(zcan_msg const* m, zcan_sys_error* p) {
  if (!is_sys(m, ZCAN_SYS_ERROR)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u16(&r);
  p->code = zcan_read_u16(&r);
  return r.ok;
}

void zcan_sys_tse_error_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_sys_tse_error const* p) {
  zcan_msg_init(m, ZCAN_GRP_SYSTEM, ZCAN_SYS_TSE_ERROR, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->code); // DB3
  zcan_put_u8(m, p->pin);  // DB4
}

bool zcan_sys_tse_error_parse(zcan_msg const* m, zcan_sys_tse_error* p) {
  if (!is_sys(m, ZCAN_SYS_TSE_ERROR)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->code = zcan_read_u8(&r);
  p->pin = zcan_read_u8(&r);
  return r.ok;
}
