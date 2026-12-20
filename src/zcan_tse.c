/**
 * @file   zcan_tse.c
 * @brief  Group 0x06 Track Signal Engine: track mode, decoder programming
 *         (CV read / write), loco find, RailCom logon, decoder GUI, RailCom
 *         raw data
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_tse.h"

/**
 * @brief [0x06.0x00] Build a track mode message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_mode const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_MODE, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->pin);  // DB3
  if (mode == Z_REQ) return;
  zcan_put_u8(m, p->mode);     // DB4
  zcan_put_u16(m, p->voltage); // DB5-6
  zcan_put_u16(m, p->current); // DB7-8
}

/**
 * @brief [0x06.0x00] Parse a track mode message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_mode_parse(zcan_msg const* m, zcan_tse_mode* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_MODE)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  bool const short_form = req || m->len < 8;
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  p->mode = req ? 0 : zcan_read_u8(&r);
  p->voltage = short_form ? 0 : zcan_read_u16(&r);
  p->current = short_form ? 0 : zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x02] Build a TSE info message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_info_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_info const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_INFO, mode, own_nid);
  zcan_put_u16(m, p->nid);     // DB1-2
  zcan_put_u24(m, p->cfg_num); // DB3-5
  zcan_put_u16(m, p->code);    // DB6-7
  zcan_put_u8(m, 0);           // DB8
}

/**
 * @brief [0x06.0x02] Parse a TSE info message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_info_parse(zcan_msg const* m, zcan_tse_info* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_INFO)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->cfg_num = zcan_read_u24(&r);
  p->code = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x04] Build a prog clear message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_clear_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_clear const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_CLEAR, mode, own_nid);
  zcan_put_u16(m, p->obj_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u16(m, p->options); // DB5-6
}

/**
 * @brief [0x06.0x04] Parse a prog clear message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_clear_parse(zcan_msg const* m, zcan_tse_clear* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_CLEAR)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->options = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x06] Build a write bit message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_write_bit_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_tse_write_bit const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_WRITE_BIT, mode, own_nid);
  zcan_put_u16(m, p->obj_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u24(m, p->cfg_num); // DB5-7
  zcan_put_u8(m, (uint8_t)((p->value & 0x0Fu) << 4 | (p->bit & 0x0Fu)));
}

/**
 * @brief [0x06.0x06] Parse a write bit message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_write_bit_parse(zcan_msg const* m, zcan_tse_write_bit* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_WRITE_BIT)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->cfg_num = zcan_read_u24(&r);
  uint8_t const db8 = zcan_read_u8(&r);
  p->bit = db8 & 0x0Fu;
  p->value = db8 >> 4;
  return r.ok;
}

/**
 * @brief [0x06.0x08] [0x06.0x09] [0x06.0x0E] Build a CV message. read, write
 * and buffer_read share the layout
 *
 * @param m
 * @param cmd
 * @param own_nid
 * @param mode
 * @param p
 */
static void cv_build(zcan_msg* m,
                     zcan_tse_cmd cmd,
                     uint16_t own_nid,
                     zcan_mode mode,
                     zcan_tse_cv const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, cmd, mode, own_nid);
  zcan_put_u16(m, p->obj_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u24(m, p->cfg_num); // DB5-7
  if (cmd == ZCAN_TSE_BUFFER_READ && mode == Z_CMD) return;
  zcan_put_u8(m, p->value); // DB8
}

/**
 * @brief [0x06.0x08] [0x06.0x09] [0x06.0x0E] Parse a CV message; DLC 7 gives
 * value 0
 *
 * @param m
 * @param cmd
 * @param p
 * @return true
 * @return false
 */
static bool cv_parse(zcan_msg const* m, zcan_tse_cmd cmd, zcan_tse_cv* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, cmd)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->cfg_num = zcan_read_u24(&r);
  p->value = m->len < 8 ? 0 : zcan_read_u8(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x08] Build a CV read message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_read_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_cv const* p) {
  cv_build(m, ZCAN_TSE_READ, own_nid, mode, p);
}

/**
 * @brief [0x06.0x08] Parse a CV read message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_read_parse(zcan_msg const* m, zcan_tse_cv* p) {
  return cv_parse(m, ZCAN_TSE_READ, p);
}

/**
 * @brief [0x06.0x09] Build a CV write message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_write_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_cv const* p) {
  cv_build(m, ZCAN_TSE_WRITE, own_nid, mode, p);
}

/**
 * @brief [0x06.0x09] Parse a CV write message; the value is required
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_write_parse(zcan_msg const* m, zcan_tse_cv* p) {
  return m->len >= 8 && cv_parse(m, ZCAN_TSE_WRITE, p);
}

/**
 * @brief [0x06.0x0E] Build a buffer read message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_buffer_read_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_tse_cv const* p) {
  cv_build(m, ZCAN_TSE_BUFFER_READ, own_nid, mode, p);
}

/**
 * @brief [0x06.0x0E] Parse a buffer read message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_buffer_read_parse(zcan_msg const* m, zcan_tse_cv* p) {
  return cv_parse(m, ZCAN_TSE_BUFFER_READ, p);
}

/**
 * @brief [0x06.0x0D] Build a write16 message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_write16_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_tse_write16 const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_WRITE16, mode, own_nid);
  zcan_put_u16(m, p->obj_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u16(m, p->cfg_num); // DB5-6
  zcan_put_u16(m, p->value);   // DB7-8
}

/**
 * @brief [0x06.0x0D] Parse a write16 message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_write16_parse(zcan_msg const* m, zcan_tse_write16* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_WRITE16)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->cfg_num = zcan_read_u16(&r);
  p->value = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x10] Build a find message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_find_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_find const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_FIND, mode, own_nid);
  zcan_put_u16(m, p->sys_nid); // DB1-2
  zcan_put_u16(m, p->sub);     // DB3-4
  zcan_put_u16(m, p->value);   // DB5-6
  zcan_put_u16(m, p->time);    // DB7-8
}

/**
 * @brief [0x06.0x10] Parse a find message; DLC 4 gives value and time 0
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_find_parse(zcan_msg const* m, zcan_tse_find* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_FIND)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const short_form = m->len < 8;
  p->sys_nid = zcan_read_u16(&r);
  p->sub = zcan_read_u16(&r);
  p->value = short_form ? 0 : zcan_read_u16(&r);
  p->time = short_form ? 0 : zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x10] Build a stock search result message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_stock_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_stock const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_FIND, mode, own_nid);
  zcan_put_u16(m, p->sys_nid); // DB1-2
  zcan_put_u16(m, p->sub);     // DB3-4
  zcan_put_u32(m, p->uid);     // DB5-8
}

/**
 * @brief [0x06.0x10] Parse a stock search result message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_stock_parse(zcan_msg const* m, zcan_tse_stock* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_FIND)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->sys_nid = zcan_read_u16(&r);
  p->sub = zcan_read_u16(&r);
  p->uid = zcan_read_u32(&r);
  return r.ok && p->sub == ZCAN_TSE_STOCK_RESULT;
}

/**
 * @brief [0x06.0x11] Build a logon control message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_logon_ctrl_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_tse_logon_ctrl const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_CTRL, mode, own_nid);
  zcan_put_u16(m, p->ctrl);  // DB1-2
  zcan_put_u16(m, p->count); // DB3-4
  zcan_put_u16(m, p->ticks); // DB5-6
}

/**
 * @brief [0x06.0x11] Parse a logon control message, DLC 6 or 8
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_logon_ctrl_parse(zcan_msg const* m, zcan_tse_logon_ctrl* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_CTRL)) return false;
  if (m->len != 6 && m->len != 8) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = m->len == 8 ? zcan_read_u16(&r) : 0;
  p->ctrl = zcan_read_u16(&r);
  p->count = zcan_read_u16(&r);
  p->ticks = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x12] Build a logon result message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_logon_result_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_logon_result const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_RESULT, mode, own_nid);
  zcan_put_u16(m, (uint16_t)((p->vendor & 0x0FFFu) << 4 | (p->ctrl & 0x0Fu)));
  zcan_put_u32(m, p->uid); // DB3-6
  zcan_put_u16(m, p->nid); // DB7-8
}

/**
 * @brief [0x06.0x12] Parse a logon result message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_logon_result_parse(zcan_msg const* m, zcan_tse_logon_result* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_RESULT)) return false;
  zcan_reader r = zcan_reader_init(m);
  uint16_t const db1 = zcan_read_u16(&r);
  p->ctrl = db1 & 0x0Fu;
  p->vendor = db1 >> 4;
  p->uid = zcan_read_u32(&r);
  p->nid = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x13] Build a logon assign message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_logon_assign_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_logon_assign const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_ASSIGN, mode, own_nid);
  zcan_put_u16(m, p->nid);    // DB1-2
  zcan_put_u16(m, p->vendor); // DB3-4
  zcan_put_u32(m, p->uid);    // DB5-8
}

/**
 * @brief [0x06.0x13] Parse a logon assign message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_logon_assign_parse(zcan_msg const* m, zcan_tse_logon_assign* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_LOGON_ASSIGN)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->vendor = zcan_read_u16(&r);
  p->uid = zcan_read_u32(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x14] Build a decoder GUI message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_gui_build(zcan_msg* m,
                        uint16_t own_nid,
                        zcan_mode mode,
                        zcan_tse_gui const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI, mode, own_nid);
  zcan_put_u16(m, p->nid);    // DB1-2
  zcan_put_u16(m, p->action); // DB3-4
  zcan_put_u32(m, p->data);   // DB5-8
}

/**
 * @brief [0x06.0x14] Parse a decoder GUI message; DLC 4 gives data 0
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_gui_parse(zcan_msg const* m, zcan_tse_gui* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->action = zcan_read_u16(&r);
  p->data = m->len < 8 ? 0 : zcan_read_u32(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x15] Build a GUI progress message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_gui_progress_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_gui_progress const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI_PROGRESS, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->type); // DB3
  uint32_t const tx = p->tx_count & 0x0FFFu;
  uint32_t const rx = p->rx_count & 0x0FFFu;
  zcan_put_u24(m, rx << 12 | tx); // DB4-6
  zcan_put_u8(m, p->bidi_crc);    // DB7
  zcan_put_u8(m, p->calc_crc);    // DB8
}

/**
 * @brief [0x06.0x15] Parse a GUI progress message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_gui_progress_parse(zcan_msg const* m, zcan_tse_gui_progress* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI_PROGRESS)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u8(&r);
  uint32_t const counts = zcan_read_u24(&r);
  p->tx_count = (uint16_t)(counts & 0x0FFFu);
  p->rx_count = (uint16_t)(counts >> 12);
  p->bidi_crc = zcan_read_u8(&r);
  p->calc_crc = zcan_read_u8(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x16] Build a GUI log message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_tse_gui_log_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_tse_gui_log const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI_LOG, mode, own_nid);
  zcan_put_u16(m, p->nid);   // DB1-2
  zcan_put_u8(m, p->num);    // DB3
  zcan_put_u8(m, p->state);  // DB4
  zcan_put_u16(m, p->data1); // DB5-6
  zcan_put_u16(m, p->data2); // DB7-8
}

/**
 * @brief [0x06.0x16] Parse a GUI log message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_gui_log_parse(zcan_msg const* m, zcan_tse_gui_log* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_GUI_LOG)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->num = zcan_read_u8(&r);
  p->state = zcan_read_u8(&r);
  p->data1 = zcan_read_u16(&r);
  p->data2 = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x06.0x1D] Build a BiDi broadcast message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_tse_bidi_broadcast_build(zcan_msg* m,
                                   uint16_t own_nid,
                                   zcan_tse_bidi_broadcast const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_BIDI_BROADCAST, Z_EVT, own_nid);
  zcan_put_u16(m, p->nid);                 // DB1-2
  zcan_put_u8(m, p->pin);                  // DB3
  zcan_put_u8(m, (uint8_t)(p->data >> 8)); // DB4, big-endian
  zcan_put_u8(m, (uint8_t)p->data);        // DB5
}

/**
 * @brief [0x06.0x1D] Parse a BiDi broadcast message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_bidi_broadcast_parse(zcan_msg const* m,
                                   zcan_tse_bidi_broadcast* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_BIDI_BROADCAST)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  uint16_t const high = zcan_read_u8(&r);
  uint16_t const low = zcan_read_u8(&r);
  p->data = (uint16_t)(high << 8 | low);
  return r.ok;
}

/**
 * @brief [0x06.0x1E] Build a BiDi data channel message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_tse_bidi_data_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_tse_bidi_data const* p) {
  zcan_msg_init(m, ZCAN_GRP_TSE, ZCAN_TSE_BIDI_DATA, Z_EVT, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->pin);  // DB3
  zcan_put_u8(m, (uint8_t)((p->len & 0x0Fu) << 4 | (p->id & 0x0Fu)));
  zcan_put_u8(m, (uint8_t)(p->data >> 24)); // DB5, big-endian
  zcan_put_u8(m, (uint8_t)(p->data >> 16)); // DB6
  zcan_put_u8(m, (uint8_t)(p->data >> 8));  // DB7
  zcan_put_u8(m, (uint8_t)p->data);         // DB8
}

/**
 * @brief [0x06.0x1E] Parse a BiDi data channel message; DLC 4..8, missing
 * data bytes 0
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_tse_bidi_data_parse(zcan_msg const* m, zcan_tse_bidi_data* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TSE, ZCAN_TSE_BIDI_DATA)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  uint8_t const db4 = zcan_read_u8(&r);
  p->len = db4 >> 4;
  p->id = db4 & 0x0Fu;
  p->data = 0;
  for (uint8_t i = 4; i < 8; i++) // DB5-8, missing bytes 0
    p->data = p->data << 8 | (i < m->len ? zcan_read_u8(&r) : 0u);
  return r.ok;
}
