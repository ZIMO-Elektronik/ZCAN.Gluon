/**
 * @file   zcan_net.c
 * @brief  Group 0x0A Network: ping, interface error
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
  if (!zcan_msg_is(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING) || m->mode != Z_REQ)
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
  zcan_reader r = zcan_reader_init(m);
  p->master_uid = zcan_read_u32(&r);
  p->type = zcan_read_u16(&r);
  p->session = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x0A.0x0F] Build an interface error message
 *
 * @param m
 * @param own_nid
 * @param p
 */
void zcan_net_interface_error_build(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_net_interface_error const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR, Z_ACK, own_nid);
  zcan_put_u16(m, p->nid);   // DB1-2
  zcan_put_u8(m, p->group);  // DB3
  zcan_put_u8(m, p->cmd);    // DB4
  zcan_put_u32(m, p->value); // DB5-8
}
/**
 * @brief [0x0A.0x0F] Parse an interface error message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_net_interface_error_parse(zcan_msg const* m,
                                    zcan_net_interface_error* p) {
  if (m->group != ZCAN_GRP_NETWORK || m->cmd != ZCAN_NET_INTERFACE_ERROR ||
      m->mode != Z_ACK)
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->group = zcan_read_u8(&r);
  p->cmd = zcan_read_u8(&r);
  p->value = zcan_read_u32(&r);
  return r.ok;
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
  zcan_net_interface_error_build(m, own_nid, &e);
}
