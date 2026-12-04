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
  ZCAN_NET_INTERFACE_ERROR = 0x0F,
} zcan_net_cmd;

/** Ping [0x0A.0x00] Z_REQ: ask a device or a group NId to ping back */
typedef struct {
  uint16_t nid; /**< NId or group NId, e.g. 0xD000 = all new modules */
} zcan_net_ping_req;

/** Ping [0x0A.0x00], DLC 8. Z_EVT periodic, Z_ACK answers Z_REQ (StEin) */
typedef struct {
  uint32_t master_uid; /**< central's UID; a module's own UID */
  uint16_t type;       /**< central's type; a module's device type */
  uint16_t session;    /**< central's session; a module's module number */
} zcan_net_ping_evt;

/** Build a ping request from own_nid, DLC 2 */
void zcan_net_ping_req_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_req const* p);

/** Parse a ping request; false if not one or too short */
bool zcan_net_ping_req_parse(zcan_msg const* m, zcan_net_ping_req* p);

/** Build a ping event (Z_EVT) or ping answer (Z_ACK) from own_nid */
void zcan_net_ping_evt_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_mode mode,
                             zcan_net_ping_evt const* p);

/** Parse a Z_EVT or Z_ACK ping; mode is in m->mode. False if not one/short */
bool zcan_net_ping_evt_parse(zcan_msg const* m, zcan_net_ping_evt* p);

/** Interface Error [0x0A.0x0F] Z_ACK: answer to a frame the device rejected */
typedef struct {
  uint16_t nid;   /**< NId of the rejecting device */
  uint8_t group;  /**< group of the rejected frame */
  uint8_t cmd;    /**< cmd of the rejected frame */
  uint32_t value; /**< meaning per device, see zcan_net_error */
} zcan_net_interface_error;

/**
 * Error codes carried in zcan_net_interface_error::value, as 16-bit negative
 * numbers. StEin's names in brackets.
 */
typedef enum {
  ZCAN_NET_ERR_NOT_IMPLEMENTED = 0xFFFF, /**< -1 [NOTIMPLEM] */
  ZCAN_NET_ERR_BAD_PARAM = 0xFFFE,       /**< -2 [BAD_PARAM] */
  ZCAN_NET_ERR_READ_ONLY = 0xFFFD,       /**< -3 [READONLY] */
  ZCAN_NET_ERR_ALL_BUSY = 0xFFFC,        /**< -4 [ALLBUSY] all entries busy */
  ZCAN_NET_ERR_OBJ_BUSY = 0xFFFB,        /**< -5 [OBJBUSY] object busy */
  ZCAN_NET_ERR_OBJ_NOT_ACTIVE = 0xFFFA,  /**< -6 [OBJNACT] */
  ZCAN_NET_ERR_OBJ_ACTIVE = 0xFFF9,      /**< -7 [OBJAACT] already active */
  ZCAN_NET_ERR_NOT_LOADED = 0xFFF8,      /**< -8 [NOLOADED] table not loaded */
  ZCAN_NET_ERR_NO_EOF = 0xFFF7,          /**< -9 [NOEOF] no EOF signal */
  ZCAN_NET_ERR_ERASE = 0xFFF6,           /**< -10 [ERASERR] erase error */
  ZCAN_NET_ERR_CRC = 0xFFF5,             /**< -11 [CRCERR] CRC error */
} zcan_net_error;

/** Build an interface error from own_nid, Z_ACK, DLC 8 */
void zcan_net_interface_error_build(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_net_interface_error const* p);

/** Parse an interface error; false if not one or too short */
bool zcan_net_interface_error_parse(zcan_msg const* m,
                                    zcan_net_interface_error* p);

/**
 * Build the interface error answering `rejected`: its group and cmd go into
 * DB3/DB4, own_nid into DB1-2, value is passed through unchanged.
 * m and rejected must not be the same object: m is cleared before rejected is
 * read, so an RX message cannot be reused as the answer in place.
 */
void zcan_net_interface_error_reply(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_msg const* rejected,
                                    uint32_t value);
