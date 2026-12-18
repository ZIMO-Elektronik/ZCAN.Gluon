/**
 * @file   zcan_info.c
 * @brief  Group 0x08 Info / Config: track power, track and vehicle
 *         statistics, BiDi feedback, module info, module parameters,
 *         time measurement setup
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_info.h"

/**
 * @brief [0x08.0x00] Build a power info request message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_info_power_req_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_info_power_req const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_POWER, Z_REQ, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u8(m, p->pin);  // DB3
}
/**
 * @brief [0x08.0x00] Parse a power info request message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_power_req_parse(zcan_msg const* m, zcan_info_power_req* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_POWER) || m->mode != Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->pin = zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x00] Build a power info reply message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_power_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_info_power const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_POWER, mode, own_nid);
  zcan_put_u8(m, p->pin);      // DB1
  zcan_put_u8(m, 0);           // DB2
  zcan_put_u16(m, p->status);  // DB3-4
  zcan_put_u16(m, p->voltage); // DB5-6
  zcan_put_u16(m, p->current); // DB7-8
}
/**
 * @brief [0x08.0x00] Parse a power info reply message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_power_parse(zcan_msg const* m, zcan_info_power* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_POWER) || m->mode == Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->pin = zcan_read_u8(&r);
  (void)zcan_read_u8(&r); // DB2
  p->status = zcan_read_u16(&r);
  p->voltage = zcan_read_u16(&r);
  p->current = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x02] Build a track signal statistics message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_tse_stats_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_info_tse_stats const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_TSE_STATS, mode, own_nid);
  zcan_put_u16(m, p->nid);      // DB1-2
  zcan_put_u16(m, p->type);     // DB3-4
  zcan_put_u16(m, p->tx_count); // DB5-6
  zcan_put_u16(m, p->rx_count); // DB7-8
}
/**
 * @brief [0x08.0x02] Parse a track signal statistics message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_tse_stats_parse(zcan_msg const* m, zcan_info_tse_stats* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_TSE_STATS) || m->mode == Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->tx_count = zcan_read_u16(&r);
  p->rx_count = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x04] Build a loco info message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_loco_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_loco const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_LOCO, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->tx_count); // DB3-4
  zcan_put_u16(m, p->rx_count); // DB5-6
  zcan_put_u16(m, 0);           // DB7-8
}
/**
 * @brief [0x08.0x04] Parse a loco info message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_loco_parse(zcan_msg const* m, zcan_info_loco* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_LOCO)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->tx_count = req ? 0 : zcan_read_u16(&r);
  p->rx_count = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x05] Build a BiDi info request message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_info_bidi_req_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_info_bidi_req const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_BIDI, Z_REQ, own_nid);
  zcan_put_u16(m, p->src_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u16(m, p->type);    // DB5-6
}
/**
 * @brief [0x08.0x05] Parse a BiDi info request message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_bidi_req_parse(zcan_msg const* m, zcan_info_bidi_req* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_BIDI) || m->mode != Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->src_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x05] Build a BiDi info reply message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_bidi_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_bidi const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_BIDI, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->type); // DB3-4
  zcan_put_u32(m, p->data); // DB5-8
}
/**
 * @brief [0x08.0x05] Parse a BiDi info reply message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_bidi_parse(zcan_msg const* m, zcan_info_bidi* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_BIDI) || m->mode == Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->data = zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x08] Build a module info message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_modul_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_info_modul const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_MODUL, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->type); // DB3-4
  if (mode == Z_REQ) return;
  zcan_put_u32(m, p->value); // DB5-8
}
/**
 * @brief [0x08.0x08] Parse the DLC 6 form of a module info: type and value, no
 * NId
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
static bool parse_modul_dlc6(zcan_msg const* m, zcan_info_modul* p) {
  zcan_reader r = zcan_reader_init(m);
  p->nid = m->nid;
  p->type = zcan_read_u16(&r);
  p->value = zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x08] Parse a module info message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_modul_parse(zcan_msg const* m, zcan_info_modul* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_MODUL)) return false;
  bool const req = m->mode == Z_REQ;
  if (!req && m->len == 6) return parse_modul_dlc6(m, p);
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->value = req ? 0 : zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x0A] Build a module config message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_config_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_info_config const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_CONFIG, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u32(m, p->tag); // DB3-6
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->value); // DB7-8
}
/**
 * @brief [0x08.0x0A] Parse a module config message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_config_parse(zcan_msg const* m, zcan_info_config* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_CONFIG)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->tag = zcan_read_u32(&r);
  p->value = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x06] Build a ZACK info message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_zack_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_zack const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_ZACK, mode, own_nid);
  zcan_put_u16(m, p->nid);   // DB1-2
  zcan_put_u16(m, p->type);  // DB3-4
  zcan_put_u16(m, p->value); // DB5-6
}
/**
 * @brief [0x08.0x06] Parse a ZACK info message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_zack_parse(zcan_msg const* m, zcan_info_zack* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_ZACK)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->value = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x0C] Build a config docu message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_config_docu_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_info_config_docu const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_CONFIG_DOCU, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  zcan_put_u16(m, p->cmd); // DB3-4
  zcan_put_u32(m, p->tag); // DB5-8
}
/**
 * @brief [0x08.0x0C] Parse a config docu message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_config_docu_parse(zcan_msg const* m, zcan_info_config_docu* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_CONFIG_DOCU)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->cmd = zcan_read_u16(&r);
  p->tag = zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x08.0x18] Build a time diff config message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_info_time_diff_cfg_build(zcan_msg* m,
                                   uint16_t own_nid,
                                   zcan_mode mode,
                                   zcan_info_time_diff_cfg const* p) {
  zcan_msg_init(m, ZCAN_GRP_INFO, ZCAN_INFO_TIME_DIFF_CFG, mode, own_nid);
  zcan_put_u16(m, p->nid);           // DB1-2
  zcan_put_u16(m, p->time_diff_nid); // DB3-4
  if (mode == Z_REQ) return;
  zcan_put_u8(m, p->mode);   // DB5
  zcan_put_u8(m, p->pin[0]); // DB6
  zcan_put_u8(m, p->pin[1]); // DB7
  zcan_put_u8(m, p->pin[2]); // DB8
}
/**
 * @brief [0x08.0x18] Parse a time diff config message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_info_time_diff_cfg_parse(zcan_msg const* m,
                                   zcan_info_time_diff_cfg* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_INFO, ZCAN_INFO_TIME_DIFF_CFG)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->time_diff_nid = zcan_read_u16(&r);
  p->mode = req ? 0 : zcan_read_u8(&r);
  for (int i = 0; i < 3; i++) p->pin[i] = req ? 0 : zcan_read_u8(&r);
  return r.ok;
}
