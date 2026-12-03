/**
 * @file   zcan_net.c
 * @brief  Group 0x0A Network: ping, interface error
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_net.h"

// Field order = spec table order DB1..DB8. Parse checks the ID itself, so a
// caller that skipped dispatch still cannot read a foreign layout

static bool is_ping(zcan_msg const* m, zcan_mode mode) {
  return m->group == ZCAN_GRP_NETWORK && m->cmd == ZCAN_NET_PING &&
         m->mode == mode;
}

void zcan_net_ping_req_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_req const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING, Z_REQ, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
}

bool zcan_net_ping_req_parse(zcan_msg const* m, zcan_net_ping_req* p) {
  if (!is_ping(m, Z_REQ)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  return r.ok;
}

void zcan_net_ping_evt_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_evt const* p) {
  zcan_msg_init(m, ZCAN_GRP_NETWORK, ZCAN_NET_PING, Z_EVT, own_nid);
  zcan_put_u32(m, p->master_uid); // DB1-4
  zcan_put_u16(m, p->type);       // DB5-6
  zcan_put_u16(m, p->session);    // DB7-8
}

bool zcan_net_ping_evt_parse(zcan_msg const* m, zcan_net_ping_evt* p) {
  if (!is_ping(m, Z_EVT)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->master_uid = zcan_read_u32(&r);
  p->type = zcan_read_u16(&r);
  p->session = zcan_read_u16(&r);
  return r.ok;
}
