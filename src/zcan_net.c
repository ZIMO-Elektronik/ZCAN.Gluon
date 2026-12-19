/**
 * @file   zcan_net.c
 * @brief  Group 0x0A Network: ping, test, interface option, interface error
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_net.h"

/**
 * @brief [0x0A.0x00] Build a ping request message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_net_ping_req_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_req const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING, Z_REQ, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
}
/**
 * @brief [0x0A.0x00] Parse a ping request message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_ping_req_parse(zcan_msg const* m, zcan_net_ping_req* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING) ||
      (m->mode != Z_REQ && m->mode != Z_CMD))
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x00] Build a ping event message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_net_ping_evt_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_mode mode,
                             zcan_net_ping_evt const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING, mode, own_nid);
  zcan_put_u32(m, p->master_uid); // DB1-4
  zcan_put_u16(m, p->type);       // DB5-6
  zcan_put_u16(m, p->session);    // DB7-8
}
/**
 * @brief [0x0A.0x00] Parse a ping event message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_ping_evt_parse(zcan_msg const* m, zcan_net_ping_evt* p) {
  // EVT and ACK share the layout; REQ and CMD do not
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING) ||
      (m->mode != Z_EVT && m->mode != Z_ACK))
    return false;
  bool const empty = m->len == 0; // DLC 0 form: fields 0
  zcan_reader r = zcan_reader_init(m);
  p->master_uid = empty ? 0 : zcan_read_u32(&r);
  p->type = empty ? 0 : zcan_read_u16(&r);
  p->session = empty ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x02] Build a test message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_net_test_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_net_test const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_TEST, mode, own_nid);
  zcan_put_u16(m, p->nid);       // DB1-2
  zcan_put_u16(m, p->counter);   // DB3-4
  zcan_put_u32(m, p->timestamp); // DB5-8
}
/**
 * @brief [0x0A.0x02] Parse a test message, also the short answer on
 * [0x0A.0x0F]
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_test_parse(zcan_msg const* m, zcan_net_test* p) {
  bool const short_answer =
    zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR) &&
    m->mode == Z_ACK && m->len == 4;
  bool const test_frame = zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_TEST) &&
                          (m->mode == Z_CMD || m->mode == Z_ACK);
  if (!short_answer && !test_frame) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->counter = zcan_read_u16(&r);
  p->timestamp = short_answer ? 0 : zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x0A] Build an interface option request message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_net_option_req_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_net_option_req const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_OPTION, Z_REQ, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->type); // DB3-4
}
/**
 * @brief [0x0A.0x0A] Parse an interface option request message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_option_req_parse(zcan_msg const* m, zcan_net_option_req* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_OPTION) || m->mode != Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x0A] Build an interface option message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_net_option_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_net_option const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_OPTION, mode, own_nid);
  zcan_put_u16(m, p->nid);   // DB1-2
  zcan_put_u16(m, p->type);  // DB3-4
  zcan_put_u32(m, p->value); // DB5-8
}
/**
 * @brief [0x0A.0x0A] Parse an interface option message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_option_parse(zcan_msg const* m, zcan_net_option* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_OPTION) ||
      (m->mode != Z_CMD && m->mode != Z_ACK))
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->value = m->len == 6 ? zcan_read_u16(&r) : zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x0F] Build an interface error, DB3/DB4 order per cmd_first
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 * @param cmd_first
 */
static void build_interface_error(zcan_msg* m,
                                  uint16_t own_nid,
                                  zcan_mode mode,
                                  zcan_net_interface_error const* p,
                                  bool cmd_first) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR, mode, own_nid);
  zcan_put_u16(m, p->nid);                       // DB1-2
  zcan_put_u8(m, cmd_first ? p->cmd : p->group); // DB3
  zcan_put_u8(m, cmd_first ? p->group : p->cmd); // DB4
  zcan_put_u32(m, p->value);                     // DB5-8
}
/**
 * @brief [0x0A.0x0F] Parse an interface error, DB3/DB4 order per cmd_first
 *
 * @param m
 * @param p
 * @param cmd_first
 * @return true
 * @return false
 */
static bool parse_interface_error(zcan_msg const* m,
                                  zcan_net_interface_error* p,
                                  bool cmd_first) {
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR) ||
      (m->mode != Z_ACK && m->mode != Z_EVT))
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  uint8_t const db3 = zcan_read_u8(&r);
  uint8_t const db4 = zcan_read_u8(&r);
  p->group = cmd_first ? db4 : db3;
  p->cmd = cmd_first ? db3 : db4;
  p->value = zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x0F] Build an interface error message, DB3 group
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_net_interface_error_build(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_mode mode,
                                    zcan_net_interface_error const* p) {
  build_interface_error(m, own_nid, mode, p, false);
}
/**
 * @brief [0x0A.0x0F] Parse an interface error message, DB3 group
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_interface_error_parse(zcan_msg const* m,
                                    zcan_net_interface_error* p) {
  return parse_interface_error(m, p, false);
}
/**
 * @brief [0x0A.0x0F] Build an interface error message, DB3 cmd
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_net_interface_error_cmd_first_build(
  zcan_msg* m,
  uint16_t own_nid,
  zcan_mode mode,
  zcan_net_interface_error const* p) {
  build_interface_error(m, own_nid, mode, p, true);
}
/**
 * @brief [0x0A.0x0F] Parse an interface error message, DB3 cmd
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_interface_error_cmd_first_parse(zcan_msg const* m,
                                              zcan_net_interface_error* p) {
  return parse_interface_error(m, p, true);
}

// group is cast: it may hold unnamed values from the bus, and IAR warns on
// mixing enum and integer types
/**
 * @brief [0x0A.0x0F] Build an interface error reply message
 *
 * @param m
 * @param own_nid
 * @param rejected
 * @param value
 */
void zcan_net_interface_error_reply(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_msg const* rejected,
                                    uint32_t value) {
  zcan_net_interface_error const e = {
    own_nid, (uint8_t)rejected->group, rejected->cmd, value};
  zcan_net_interface_error_build(m, own_nid, Z_ACK, &e);
}
