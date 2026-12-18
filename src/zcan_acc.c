/**
 * @file   zcan_acc.c
 * @brief  Group 0x01 Accessory Command
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_acc.h"

// Field order = spec 4.43 table order DB1..DB8. Most commands drop their
// value fields in Z_REQ, so parse checks group and cmd and reads the rest by
// m->mode
/**
 * @brief [0x01.0x00] Build an accessory state message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_acc_state const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_STATE, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->state);     // DB3-4
  zcan_put_u16(m, p->ctrl_nid);  // DB5-6
  zcan_put_u16(m, p->ctrl_tick); // DB7-8
}
/**
 * @brief [0x01.0x00] Parse an accessory state message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_state_parse(zcan_msg const* m, zcan_acc_state* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_STATE)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->state = req ? 0 : zcan_read_u16(&r);
  p->ctrl_nid = req ? 0 : zcan_read_u16(&r);
  p->ctrl_tick = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x01.0x01] Build an accessory mode message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_mode const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE, mode, own_nid);
  zcan_put_u16(m, p->nid);                     // DB1-2
  if (mode != Z_REQ) zcan_put_u16(m, p->mode); // DB3-4
}

/**
 * @brief [0x01.0x01] Parse an accessory mode message. Short and long form share
 * the cmd; only the DLC tells them apart, so the short form must match
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_mode_parse(zcan_msg const* m, zcan_acc_mode* p) {
  bool const req = m->mode == Z_REQ;
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE) ||
      m->len != (req ? 2 : 4))
    return false;
  p->nid = zcan_get_u16(m->data);
  p->mode = req ? 0 : zcan_get_u16(m->data + 2);
  return true;
}
/**
 * @brief [0x01.0x01] Build an accessory mode long message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_mode_long_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_acc_mode_long const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->type); // DB3
  zcan_put_u8(m, p->pin);  // DB4
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->mode1); // DB5-6
  zcan_put_u16(m, p->mode2); // DB7-8
}

/**
 * @brief [0x01.0x01] Parse an accessory mode long message. short form frame is
 * too short and fails the reader
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_mode_long_parse(zcan_msg const* m, zcan_acc_mode_long* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u8(&r);
  p->pin = req && m->len < 4 ? 0 : zcan_read_u8(&r);
  p->mode1 = req ? 0 : zcan_read_u16(&r);
  p->mode2 = req || m->len < 8 ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x01.0x02] Build an accessory port message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_port_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_port const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PORT, mode, own_nid);
  zcan_put_u16(m, p->nid);                       // DB1-2
  zcan_put_u16(m, p->type);                      // DB3-4
  if (mode != Z_REQ) zcan_put_u32(m, p->states); // DB5-8
}
/**
 * @brief [0x01.0x02] Parse an accessory port message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_port_parse(zcan_msg const* m, zcan_acc_port* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PORT)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->states = m->mode == Z_REQ ? 0 : zcan_read_u32(&r);
  return r.ok;
}

/**
 * @brief [0x01.0x04] Build an accessory pin4 message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_pin4_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin4 const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN4, mode, own_nid);
  zcan_put_u16(m, p->nid);                     // DB1-2
  zcan_put_u8(m, p->pin);                      // DB3
  if (mode != Z_REQ) zcan_put_u8(m, p->value); // DB4
}

/**
 * @brief [0x01.0x04] Parse an accessory pin4 message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_pin4_parse(zcan_msg const* m, zcan_acc_pin4* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN4)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->value = m->mode == Z_REQ ? 0 : zcan_read_u8(&r);
  return r.ok;
}

// StEin vehicle counts (0x0E module, 0x0F section): DLC 6
// (stmF4canl_accessory.c CANL_Acc5Cmd)
/**
 * @brief [0x01.0x05] Build an accessory data message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_data_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_data const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_DATA, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->pin);  // DB3
  zcan_put_u8(m, p->type); // DB4
  if (mode == Z_REQ) return;
  if (p->type == 0x0E || p->type == 0x0F) zcan_put_u16(m, (uint16_t)p->data);
  else zcan_put_u32(m, p->data); // DB5-8
}

/**
 * @brief [0x01.0x05] Parse an accessory data message. db7-8 optional, see
 * zcan_acc_data_build
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_data_parse(zcan_msg const* m, zcan_acc_data* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_DATA)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->type = zcan_read_u8(&r);
  p->data = 0;
  if (m->mode != Z_REQ) {
    p->data = zcan_read_u16(&r);                                   // DB5-6
    if (m->len >= 8) p->data |= (uint32_t)zcan_read_u16(&r) << 16; // DB7-8
  }
  return r.ok;
}
/**
 * @brief [0x01.0x06] Build an accessory pin6 message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_pin6_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin6 const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN6, mode, own_nid);
  zcan_put_u16(m, p->nid);                      // DB1-2
  zcan_put_u8(m, p->pin);                       // DB3
  zcan_put_u8(m, p->type);                      // DB4
  if (mode != Z_REQ) zcan_put_u16(m, p->value); // DB5-6
}
/**
 * @brief [0x01.0x06] Parse an accessory pin6 message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_pin6_parse(zcan_msg const* m, zcan_acc_pin6* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN6)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->type = zcan_read_u8(&r);
  p->value = m->mode == Z_REQ ? 0 : zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x01.0x07] Build an accessory track limit message. see discrepancy
 * note about this cmd
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_track_limit_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_acc_track_limit const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_TRACK_LIMIT, mode, own_nid);
  zcan_put_u16(m, p->nid);                   // DB1-2
  zcan_put_u8(m, p->track);                  // DB3
  zcan_put_u8(m, p->type);                   // DB4
  zcan_put_u16(m, p->input_nid);             // DB5-6
  zcan_put_u8(m, p->port);                   // DB7
  if (mode != Z_REQ) zcan_put_u8(m, p->hlu); // DB8
}
/**
 * @brief [0x01.0x07] Parse an accessory track limit message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_track_limit_parse(zcan_msg const* m, zcan_acc_track_limit* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_TRACK_LIMIT)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->track = zcan_read_u8(&r);
  p->type = zcan_read_u8(&r);
  p->input_nid = zcan_read_u16(&r);
  p->port = zcan_read_u8(&r);
  p->hlu = m->mode == Z_REQ ? 0 : zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x01.0x08] Build an accessory pin8 message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_pin8_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin8 const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN8, mode, own_nid);
  zcan_put_u16(m, p->nid);                     // DB1-2
  zcan_put_u8(m, p->pin);                      // DB3
  zcan_put_u8(m, p->type);                     // DB4
  if (mode != Z_REQ) zcan_put_u32(m, p->data); // DB5-8
}
/**
 * @brief [0x01.0x08] Parse an accessory pin8 message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_pin8_parse(zcan_msg const* m, zcan_acc_pin8* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_PIN8)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->type = zcan_read_u8(&r);
  p->data = m->mode == Z_REQ ? 0 : zcan_read_u32(&r);
  return r.ok;
}

/**
 * @brief [0x01.0x09] Build an accessory multi limit message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_multi_limit_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_acc_multi_limit const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MULTI_LIMIT, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u8(m, p->track); // DB3
  zcan_put_u8(m, p->hlu);   // DB4
  zcan_put_u8(m, p->ow);    // DB5
}

/**
 * @brief [0x01.0x09] Parse an accessory multi limit message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_multi_limit_parse(zcan_msg const* m, zcan_acc_multi_limit* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MULTI_LIMIT)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->track = zcan_read_u8(&r);
  p->hlu = req && m->len < 4 ? 0 : zcan_read_u8(&r);
  p->ow = req && m->len < 5 ? 0 : zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x01.0x0A] Build an accessory signal message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_acc_signal_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_acc_signal const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_SIGNAL, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u8(m, p->i2c);   // DB3
  zcan_put_u8(m, p->point); // DB4
  if (mode == Z_REQ) return;
  for (int i = 0; i < 4; i++) zcan_put_u8(m, p->code[i]); // DB5-8
}
/**
 * @brief [0x01.0x0A] Parse an accessory signal message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_signal_parse(zcan_msg const* m, zcan_acc_signal* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_SIGNAL)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->i2c = zcan_read_u8(&r);
  p->point = zcan_read_u8(&r);
  for (int i = 0; i < 4; i++) p->code[i] = req ? 0 : zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x01.0x18] Build an accessory time diff message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_acc_time_diff_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_acc_time_diff const* p) {
  zcan_msg_init(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_TIME_DIFF, Z_EVT, own_nid);
  zcan_put_u16(m, p->nid);      // DB1-2
  zcan_put_u16(m, p->loco_nid); // DB3-4
  zcan_put_u32(m, p->time_ms);  // DB5-8
}
/**
 * @brief [0x01.0x18] Parse an accessory time diff message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_acc_time_diff_parse(zcan_msg const* m, zcan_acc_time_diff* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_TIME_DIFF) ||
      m->mode != Z_EVT)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->loco_nid = zcan_read_u16(&r);
  p->time_ms = zcan_read_u32(&r);
  return r.ok;
}
