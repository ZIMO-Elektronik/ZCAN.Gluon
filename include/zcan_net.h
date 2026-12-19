/**
 * @file   zcan_net.h
 * @brief  Group 0x0A Network: ping, test, interface option, interface error
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_NETWORK; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_NET_PING = 0x00,
  ZCAN_NET_TEST = 0x02,
  ZCAN_NET_OPTION = 0x0A,
  ZCAN_NET_INTERFACE_ERROR = 0x0F,
} zcan_net_cmd;

/** Ping [0x0A.0x00] Z_REQ (parse also takes Z_CMD): ask nid to ping back */
typedef struct {
  uint16_t nid; /**< NId or group NId, e.g. 0xD000 = all new modules */
} zcan_net_ping_req;

/**
 * Ping [0x0A.0x00], DLC 8. Z_EVT periodic, Z_ACK or Z_EVT answers Z_REQ.
 * Parse also takes a DLC 0 frame: all fields 0.
 */
typedef struct {
  uint32_t master_uid; /**< central's UID; a module's own UID */
  uint16_t type;       /**< central's type; a module's device type */
  uint16_t session;    /**< central's session; a module's module number */
} zcan_net_ping_evt;

/** Build a ping request from own_nid, DLC 2 */
void zcan_net_ping_req_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_net_ping_req const* p);

/** Parse a Z_REQ or Z_CMD ping request; false if not one or too short */
bool zcan_net_ping_req_parse(zcan_msg const* m, zcan_net_ping_req* p);

/** Build a ping event (Z_EVT) or ping answer (Z_ACK); parse rejects others */
void zcan_net_ping_evt_build(zcan_msg* m,
                             uint16_t own_nid,
                             zcan_mode mode,
                             zcan_net_ping_evt const* p);

/** Parse a Z_EVT or Z_ACK ping; mode is in m->mode. False if not one/short */
bool zcan_net_ping_evt_parse(zcan_msg const* m, zcan_net_ping_evt* p);

/**
 * Test [0x0A.0x02], DLC 8. Z_CMD asks nid to answer, Z_ACK is the answer.
 * Parse also takes the short answer: [0x0A.0x0F] Z_ACK, DLC 4 (NId, counter),
 * timestamp 0. zcan_net_interface_error_parse() rejects that frame.
 */
typedef struct {
  uint16_t nid;       /**< target NId; in the Z_ACK the NId of the asker */
  uint16_t counter;   /**< echoed in the Z_ACK */
  uint32_t timestamp; /**< sender's time, echoed; measures the round trip */
} zcan_net_test;

/** Build a test frame (Z_CMD or Z_ACK); parse rejects other modes */
void zcan_net_test_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_net_test const* p);

/** Parse a Z_CMD or Z_ACK test frame or the short answer; false if not one */
bool zcan_net_test_parse(zcan_msg const* m, zcan_net_test* p);

/** zcan_net_option::type */
typedef enum {
  ZCAN_NET_OPTION_BASE = 0x0000,     /**< value = zcan_net_option_flag bits */
  ZCAN_NET_OPTION_APP_CODE = 0x0001, /**< value = zcan_net_app_code */
} zcan_net_option_type;

/**
 * Value bits of option type ZCAN_NET_OPTION_BASE.
 * Bits 28-31 hold the Port Open ACK version (not an enum value: above INT_MAX).
 */
typedef enum {
  ZCAN_NET_OPTION_LONG_MSG = 0x00000001,        /**< long datagrams */
  ZCAN_NET_OPTION_PRG_ENABLE = 0x00000002,      /**< programming enabled */
  ZCAN_NET_OPTION_PRG_INFO = 0x00000004,        /**< send programming info */
  ZCAN_NET_OPTION_MULTI_LIST_MASK = 0x000000F8, /**< bits 3-7: object list */
  ZCAN_NET_OPTION_DEL_OBJ_TX = 0x00000100,      /**< list deleted objects too */
  ZCAN_NET_OPTION_FX_INFO_CAN = 0x00200000,     /**< all Fx datagrams 1:1 */
  ZCAN_NET_OPTION_LONG_GUI = 0x00400000,        /**< GUI transfer on save */
  ZCAN_NET_OPTION_LOST_STOP = 0x00800000,       /**< link lost: stop locos */
  ZCAN_NET_OPTION_DEBUG_OUTPUT = 0x01000000,    /**< debug output */
} zcan_net_option_flag;

/**
 * Value of option type ZCAN_NET_OPTION_APP_CODE: the client program.
 * ZCS uses 0x52320467 (not an enum value: above INT_MAX).
 */
typedef enum {
  ZCAN_NET_APP_ZIMO_INTERNAL = 0x0000,
  ZCAN_NET_APP_ESTWGJ = 0x0010,
  ZCAN_NET_APP_ROCRAIL = 0x0018,
  ZCAN_NET_APP_STP = 0x0020,
  ZCAN_NET_APP_PFUSCH = 0x0021,
  ZCAN_NET_APP_TRAIN_CONTROLLER = 0x0030,
  ZCAN_NET_APP_TRAIN_PROGRAMMER = 0x0031,
  ZCAN_NET_APP_RAIL_MANAGER = 0x0040,
  ZCAN_NET_APP_WIN_DIGIPET = 0x0050,
  ZCAN_NET_APP_ITRAIN = 0x0070,
  ZCAN_NET_APP_ZIMO_APP = 0x0101, /**< also MoBa Tool */
} zcan_net_app_code;

/** Interface Option [0x0A.0x0A] Z_REQ, DLC 4: ask for one option of nid */
typedef struct {
  uint16_t nid;  /**< NId of the device that holds the option */
  uint16_t type; /**< zcan_net_option_type */
} zcan_net_option_req;

/**
 * Interface Option [0x0A.0x0A] Z_CMD sets, Z_ACK reports; DLC 8.
 * Parse also takes the DLC 6 form: value u16 in DB5-6.
 */
typedef struct {
  uint16_t nid;   /**< NId of the device that holds the option */
  uint16_t type;  /**< zcan_net_option_type */
  uint32_t value; /**< zcan_net_option_flag bits or zcan_net_app_code */
} zcan_net_option;

/** Build an option request from own_nid, Z_REQ, DLC 4 */
void zcan_net_option_req_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_net_option_req const* p);

/** Parse an option request; false if not one or too short */
bool zcan_net_option_req_parse(zcan_msg const* m, zcan_net_option_req* p);

/** Build an option frame (Z_CMD or Z_ACK), DLC 8; parse rejects others */
void zcan_net_option_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_net_option const* p);

/** Parse a Z_CMD or Z_ACK option frame, DLC 8 or 6; false if not one */
bool zcan_net_option_parse(zcan_msg const* m, zcan_net_option* p);

/**
 * Interface Error [0x0A.0x0F] Z_ACK or Z_EVT, DLC 8: answer to a rejected
 * frame. Default order DB3 group, DB4 cmd. Some senders use DB3 cmd, DB4
 * group: the frame cannot tell, so the caller picks the _cmd_first functions
 * for those senders.
 */
typedef struct {
  uint16_t nid;   /**< NId of the rejecting device */
  uint8_t group;  /**< group of the rejected frame */
  uint8_t cmd;    /**< cmd of the rejected frame */
  uint32_t value; /**< meaning per device, see zcan_net_error */
} zcan_net_interface_error;

/**
 * Error codes carried in zcan_net_interface_error::value, as 16-bit negative
 * numbers. Short names in brackets. Some senders swap the codes of
 * NOT_IMPLEMENTED and BAD_PARAM.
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

/** Build an interface error (Z_ACK or Z_EVT) from own_nid, DB3 group */
void zcan_net_interface_error_build(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_mode mode,
                                    zcan_net_interface_error const* p);

/** Parse a Z_ACK or Z_EVT interface error, DB3 group; false if not one */
bool zcan_net_interface_error_parse(zcan_msg const* m,
                                    zcan_net_interface_error* p);

/** Build an interface error (Z_ACK or Z_EVT) from own_nid, DB3 cmd */
void zcan_net_interface_error_cmd_first_build(
  zcan_msg* m,
  uint16_t own_nid,
  zcan_mode mode,
  zcan_net_interface_error const* p);

/** Parse a Z_ACK or Z_EVT interface error, DB3 cmd; false if not one */
bool zcan_net_interface_error_cmd_first_parse(zcan_msg const* m,
                                              zcan_net_interface_error* p);

/**
 * Build the Z_ACK interface error answering `rejected`: its group and cmd go
 * into DB3/DB4, own_nid into DB1-2, value is passed through unchanged.
 * m and rejected may be the same object.
 */
void zcan_net_interface_error_reply(zcan_msg* m,
                                    uint16_t own_nid,
                                    zcan_msg const* rejected,
                                    uint32_t value);
