/**
 * @file   zcan_sys.h
 * @brief  Group 0x00 System Control: state, reset, power source, errors
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_SYSTEM; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_SYS_STATE = 0x00,
  ZCAN_SYS_RESET = 0x02,
  ZCAN_SYS_POWER_SOURCE = 0x04,
  ZCAN_SYS_ERROR = 0x10,
  ZCAN_SYS_TSE_ERROR = 0x11,
} zcan_sys_cmd;

/** Power modes of zcan_sys_state::mode */
typedef enum {
  ZCAN_SYS_POWER_PENDING = 0, /**< ACK only: change still settling */
  ZCAN_SYS_POWER_ON = 1,      /**< normal operation */
  ZCAN_SYS_POWER_SSP0 = 2,    /**< collective stop, speed step 0 */
  ZCAN_SYS_POWER_SSPE = 3,    /**< emergency collective stop */
  ZCAN_SYS_POWER_OFF_LAN = 4, /**< off on LAN; also the answer to a Z_REQ */
  ZCAN_SYS_POWER_SERVICE = 5, /**< service mode */
  ZCAN_SYS_POWER_OVERCURRENT = 10, /**< overcurrent */
  ZCAN_SYS_POWER_OFF = 13          /**< off */
} zcan_sys_power;

/** Reset codes of zcan_sys_reset::code */
typedef enum {
  ZCAN_SYS_RESET_MASTER = 0x0100, /**< master did a reset, resynchronise */
  ZCAN_SYS_RESET_STEIN = 0x0900,  /**< StEin module did a reset */
} zcan_sys_reset_code;

/** Power source modes of zcan_sys_power_source::mode */
typedef enum {
  ZCAN_SYS_SOURCE_MAINS = 0x00,       /**< mains supply, normal */
  ZCAN_SYS_SOURCE_POWER_DOWN = 0x01,  /**< supply off, communication stops */
  ZCAN_SYS_SOURCE_AUX_OFF = 0x02,     /**< 12V/32V off: overheat/overcurrent */
  ZCAN_SYS_SOURCE_BUS_OFF = 0x02,     /**< CAN bus off: update mode */
  ZCAN_SYS_SOURCE_RAILCOM_OFF = 0x10, /**< RailCom switched off */
  ZCAN_SYS_SOURCE_RAILCOM_ON = 0x11,  /**< RailCom switched on */
  ZCAN_SYS_SOURCE_LOW_BATTERY = 0x31, /**< low battery */
} zcan_sys_source;

/**
 * System State [0x00.0x00]. Z_REQ asks for the power state (DLC 3, no mode),
 * Z_CMD sets it, Z_EVT and Z_ACK report it (DLC 4). The modes are listed in
 * zcan_sys_power.
 */
typedef struct {
  uint16_t nid; /**< object NId */
  uint8_t pin;  /**< bit n = rail n+1, 0x80 booster / rail 8, 0xFF all */
  uint8_t mode; /**< zcan_sys_power; bus may carry unnamed values */
} zcan_sys_state;

/** System RESET [0x00.0x02], Z_CMD, Z_EVT or Z_ACK, DLC 4 */
typedef struct {
  uint16_t nid;  /**< system NId */
  uint16_t code; /**< zcan_sys_reset_code */
} zcan_sys_reset;

/**
 * System Power Source [0x00.0x04]. Z_EVT and Z_ACK report (DLC 3; may carry
 * more bytes, which parse ignores). Z_CMD asks (DLC 2, no mode), but on CAN
 * no device answers it.
 */
typedef struct {
  uint16_t nid; /**< system NId */
  uint8_t mode; /**< zcan_sys_source */
} zcan_sys_power_source;

/**
 * System Error [0x00.0x10], DLC 6. The spec lists Z_EVT only, StEin sends
 * Z_ACK. Pin and code meanings depend on the device.
 */
typedef struct {
  uint16_t nid; /**< system NId */
  uint16_t pin;
  uint16_t code;
} zcan_sys_error;

/** TSE Error [0x00.0x11], Z_EVT, DLC 4. Codes not yet defined by the spec */
typedef struct {
  uint16_t nid; /**< system NId */
  uint8_t code;
  uint8_t pin;
} zcan_sys_tse_error;

/** Build a system state from own_nid; mode Z_REQ leaves out p->mode */
void zcan_sys_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_state const* p);

/** Parse a system state; p->mode = 0 for Z_REQ. False if not one or short */
bool zcan_sys_state_parse(zcan_msg const* m, zcan_sys_state* p);

/** Build a system reset from own_nid */
void zcan_sys_reset_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_reset const* p);

/** Parse a system reset; false if not one or too short */
bool zcan_sys_reset_parse(zcan_msg const* m, zcan_sys_reset* p);

/** Build a power source from own_nid; Z_REQ and Z_CMD leave out p->mode */
void zcan_sys_power_source_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_sys_power_source const* p);

/** Parse a power source; p->mode = 0 for Z_REQ/Z_CMD. False if not one */
bool zcan_sys_power_source_parse(zcan_msg const* m, zcan_sys_power_source* p);

/** Build a system error from own_nid */
void zcan_sys_error_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_sys_error const* p);

/** Parse a system error; false if not one or too short */
bool zcan_sys_error_parse(zcan_msg const* m, zcan_sys_error* p);

/** Build a TSE error from own_nid */
void zcan_sys_tse_error_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_sys_tse_error const* p);

/** Parse a TSE error; false if not one or too short */
bool zcan_sys_tse_error_parse(zcan_msg const* m, zcan_sys_tse_error* p);
