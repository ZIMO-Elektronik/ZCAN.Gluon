/**
 * @file   zcan_net.h
 * @brief  Group 0x0A Network: ping, interface error
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_NETWORK; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_NET_PING = 0x00,
} zcan_net_cmd;

/** Ping [0x0A.0x00] Z_REQ: ask a device or a group NId to ping back */
typedef struct {
  uint16_t nid; /**< NId or group NId, e.g. 0xD000 = all new modules */
} zcan_net_ping_req;

/** Ping [0x0A.0x00] Z_EVT: periodic presence message of every device */
typedef struct {
  uint32_t master_uid;
  uint16_t type;
  uint16_t session;
} zcan_net_ping_evt;

/** Build a ping request from own_nid, DLC 2 */
void zcan_net_ping_req_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_req const* p);

/** Parse a ping request; false if not one or too short */
bool zcan_net_ping_req_parse(zcan_msg const* m, zcan_net_ping_req* p);

/** Build a ping event from own_nid, DLC 8 */
void zcan_net_ping_evt_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_evt const* p);

/** Parse a ping event; false if not one or too short */
bool zcan_net_ping_evt_parse(zcan_msg const* m, zcan_net_ping_evt* p);
