/**
 * @file   zcan_acc.h
 * @brief  Group 0x01 Accessory Command
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_ACCESSORY; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_ACC_STATE = 0x00,
  ZCAN_ACC_MODE = 0x01,
  ZCAN_ACC_PORT = 0x02,
  ZCAN_ACC_PIN4 = 0x04,
  ZCAN_ACC_DATA = 0x05,
  ZCAN_ACC_PIN6 = 0x06,
  ZCAN_ACC_TRACK_LIMIT = 0x07,
  ZCAN_ACC_PIN8 = 0x08,
  ZCAN_ACC_MULTI_LIMIT = 0x09,
  ZCAN_ACC_SIGNAL = 0x0A,
  ZCAN_ACC_TIME_DIFF = 0x18,
} zcan_acc_cmd;

/** Codes of zcan_acc_state::state; anything but OK is an error */
typedef enum {
  ZCAN_ACC_STATE_OK = 0x0000,
  ZCAN_ACC_STATE_NO_TRACK_VOLTAGE = 0x0002,
  ZCAN_ACC_STATE_NO_ACC_SUPPLY = 0x0003, /**< no accessory supply */
  ZCAN_ACC_STATE_NO_DCC = 0x0004,
  ZCAN_ACC_STATE_NO_CAN_VOLTAGE = 0x0005,
  ZCAN_ACC_STATE_NO_20V = 0x0006,
  ZCAN_ACC_STATE_NO_5V = 0x0007,
} zcan_acc_state_code;

/**
 * Accessory State [0x01.0x00]. Z_REQ asks (DLC 2), Z_EVT and Z_ACK report
 * (DLC 8).
 */
typedef struct {
  uint16_t nid;       /**< accessory NId */
  uint16_t state;     /**< zcan_acc_state_code */
  uint16_t ctrl_nid;  /**< device that last controlled it */
  uint16_t ctrl_tick; /**< ms since then; 0xFFFF = controller inactive */
} zcan_acc_state;

/**
 * Accessory Mode [0x01.0x01], short form for track decoders (DCC/MMx) and
 * MX8/MX9: Z_REQ DLC 2, replies DLC 4.
 */
typedef struct {
  uint16_t nid;  /**< accessory NId */
  uint16_t mode; /**< meaning per device, e.g. DCC 1 = pair, 2 = single */
} zcan_acc_mode;

/**
 * Accessory Mode [0x01.0x01], long form for complex modules (MX10, StEin).
 * Z_REQ DLC 3 (no pin) or 4, replies DLC 6 (no mode2) or 8.
 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t type;
  uint8_t pin; /**< pin or port */
  uint16_t mode1;
  uint16_t mode2;
} zcan_acc_mode_long;

/**
 * Accessory Port [0x01.0x02]: up to 32 I/O states at once. Request only:
 * Z_REQ (DLC 4), answered by Z_ACK (DLC 8); a Z_CMD is rejected. StEin key
 * states: unsolicited Z_EVT (DLC 8), type = 2.
 */
typedef struct {
  uint16_t nid;    /**< accessory NId */
  uint16_t type;   /**< port range, meaning per device */
  uint32_t states; /**< one bit (or bit pair) per I/O */
} zcan_acc_port;

/** Accessory Pin4 [0x01.0x04]. Z_REQ DLC 3, all others DLC 4 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t pin;  /**< 0..127; bit 7 set = value valid, clear = stored only */
  uint8_t value;
} zcan_acc_pin4;

/**
 * Accessory Data [0x01.0x05]. Z_REQ DLC 4, all others DLC 8, vehicle counts
 * (StEin 0x0E module, 0x0F section) DLC 6. Vehicle addresses come in pairs:
 * first in data bits 0..15, second in 16..31.
 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t pin;
  uint8_t type;
  uint32_t data; /**< DB5-8, vehicle counts DB5-6 */
} zcan_acc_data;

/** Accessory Pin6 [0x01.0x06]. Z_REQ DLC 4, all others DLC 6 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t pin;
  uint8_t type;
  uint16_t value;
} zcan_acc_pin6;

/**
 * Accessory Track Limit [0x01.0x07], spec 4.44 "Auto Speed" (4.15 defined
 * it, 4.19 removed it, 4.41-4.43 had LocoReq here). Follows StEin where the
 * spec differs: DB8 is HLU index * 2, spec 4.44 says bit 7 active,
 * bits 4-5 direction, bits 0-3 HLU. Z_CMD sets a section's base HLU (type 0x10) or contact n
 * (0x10 + n, n = 1..4, in order, after a 0x10); Z_REQ reads; both answered
 * by Z_ACK. Z_EVT: a contact fired, input_nid = 0. RAM only in StEin.
 */
typedef struct {
  uint16_t nid;       /**< accessory NId; Z_EVT: sender's own NId */
  uint8_t track;      /**< 0..7 */
  uint8_t type;       /**< 0x10 section base, 0x11..0x14 contact 1..4 */
  uint16_t input_nid; /**< StEin owning the input; 0 = this one */
  uint8_t port;       /**< input pin 0..15 */
  uint8_t hlu;        /**< HLU index * 2, even 0..14; no direction */
} zcan_acc_track_limit;

/** Accessory Pin8 [0x01.0x08]. Z_REQ DLC 4, all others DLC 8 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t pin;
  uint8_t type; /**< e.g. 0x10 4-byte RF tag, 0x11/0x12 7-byte RF tag */
  uint32_t data;
} zcan_acc_pin8;

/**
 * Accessory Track MultiLimit [0x01.0x09]: HLU and east/west code of a track
 * section. Built with DLC 5 in every mode.
 */
typedef struct {
  uint16_t nid; /**< accessory NId */
  uint8_t track;
  uint8_t hlu; /**< HLU code */
  uint8_t ow;  /**< east/west code */
} zcan_acc_multi_limit;

/**
 * Accessory Signal Control [0x01.0x0A]: set a StEin ICA signal by aspect
 * code. Z_REQ DLC 4, all others DLC 8.
 */
typedef struct {
  uint16_t nid;    /**< accessory NId */
  uint8_t i2c;     /**< I2C address of the chip with the first lamp */
  uint8_t point;   /**< connection point of the first red lamp */
  uint8_t code[4]; /**< aspect code, ASCII, e.g. "Hp0"; StEin: DB8 ' ' = 0,
                      case-insensitive; unknown aspect "    "; bytes reversed
                      for peer NId 0xC3xx (MX3x) */
} zcan_acc_signal;

/** Accessory Time Diff [0x01.0x18], Z_EVT only, DLC 8 */
typedef struct {
  uint16_t nid; /**< TimeDiff NId */
  uint16_t loco_nid;
  uint32_t time_ms;
} zcan_acc_time_diff;

/** Build an accessory state from own_nid; Z_REQ leaves out all but p->nid */
void zcan_acc_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_acc_state const* p);

/** Parse an accessory state; Z_REQ zeroes all but p->nid. False if not one */
bool zcan_acc_state_parse(zcan_msg const* m, zcan_acc_state* p);

/** Build a short form accessory mode; Z_REQ leaves out p->mode */
void zcan_acc_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_mode const* p);

/**
 * Parse a short form accessory mode; p->mode = 0 for Z_REQ. False if not one,
 * including a long form frame: the DLC tells them apart.
 */
bool zcan_acc_mode_parse(zcan_msg const* m, zcan_acc_mode* p);

/**
 * Build a long form accessory mode: Z_REQ with type and pin (DLC 4), all
 * others DLC 8.
 */
void zcan_acc_mode_long_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_acc_mode_long const* p);

/**
 * Parse a long form accessory mode; fields the DLC leaves out (pin of a DLC 3
 * Z_REQ, mode2 of a DLC 6 reply, modes of a Z_REQ) are 0. False if not one,
 * including a short form frame.
 */
bool zcan_acc_mode_long_parse(zcan_msg const* m, zcan_acc_mode_long* p);

/** Build an accessory port; Z_REQ leaves out p->states */
void zcan_acc_port_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_port const* p);

/** Parse an accessory port; p->states = 0 for Z_REQ. False if not one */
bool zcan_acc_port_parse(zcan_msg const* m, zcan_acc_port* p);

/** Build an accessory pin4; Z_REQ leaves out p->value */
void zcan_acc_pin4_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin4 const* p);

/** Parse an accessory pin4; p->value = 0 for Z_REQ. False if not one */
bool zcan_acc_pin4_parse(zcan_msg const* m, zcan_acc_pin4* p);

/**
 * Build an accessory data; Z_REQ leaves out p->data; vehicle counts (types
 * 0x0E/0x0F) DLC 6
 */
void zcan_acc_data_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_data const* p);

/**
 * Parse an accessory data; p->data = 0 for Z_REQ. A DLC 6 reply (StEin
 * vehicle counts, types 0x0E/0x0F) fills data bits 0..15 only.
 */
bool zcan_acc_data_parse(zcan_msg const* m, zcan_acc_data* p);

/** Build an accessory pin6; Z_REQ leaves out p->value */
void zcan_acc_pin6_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin6 const* p);

/** Parse an accessory pin6; p->value = 0 for Z_REQ. False if not one */
bool zcan_acc_pin6_parse(zcan_msg const* m, zcan_acc_pin6* p);

/** Build a track limit; Z_REQ DLC 7 leaves out p->hlu, all others DLC 8 */
void zcan_acc_track_limit_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_acc_track_limit const* p);

/** Parse a track limit; p->hlu = 0 for Z_REQ. False if not one */
bool zcan_acc_track_limit_parse(zcan_msg const* m, zcan_acc_track_limit* p);

/** Build an accessory pin8; Z_REQ leaves out p->data */
void zcan_acc_pin8_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_acc_pin8 const* p);

/** Parse an accessory pin8; p->data = 0 for Z_REQ. False if not one */
bool zcan_acc_pin8_parse(zcan_msg const* m, zcan_acc_pin8* p);

/** Build a track multi limit, DLC 5 in every mode */
void zcan_acc_multi_limit_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_acc_multi_limit const* p);

/**
 * Parse a track multi limit; Z_REQ: DLC 3, 4 or 5, fields the DLC leaves out
 * are 0; others need DLC 5. False if not one.
 */
bool zcan_acc_multi_limit_parse(zcan_msg const* m, zcan_acc_multi_limit* p);

/** Build a signal control; Z_REQ leaves out p->code */
void zcan_acc_signal_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_acc_signal const* p);

/** Parse a signal control; p->code zeroed for Z_REQ. False if not one */
bool zcan_acc_signal_parse(zcan_msg const* m, zcan_acc_signal* p);

/** Build a time diff from own_nid, Z_EVT, DLC 8 */
void zcan_acc_time_diff_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_acc_time_diff const* p);

/** Parse a time diff; false if not one or too short */
bool zcan_acc_time_diff_parse(zcan_msg const* m, zcan_acc_time_diff* p);
