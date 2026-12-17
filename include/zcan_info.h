/**
 * @file   zcan_info.h
 * @brief  Group 0x08 Info / Config: track power, track and vehicle
 *         statistics, BiDi feedback, module info, module parameters,
 *         time measurement setup
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_INFO; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_INFO_POWER = 0x00,
  ZCAN_INFO_TSE_STATS = 0x02,
  ZCAN_INFO_LOCO = 0x04,
  ZCAN_INFO_BIDI = 0x05,
  ZCAN_INFO_ZACK = 0x06,
  ZCAN_INFO_MODUL = 0x08,
  ZCAN_INFO_CONFIG = 0x0A,
  ZCAN_INFO_CONFIG_DOCU = 0x0C,
  ZCAN_INFO_TIME_DIFF_CFG = 0x18,
} zcan_info_cmd;

/** Bits of zcan_info_power::status */
typedef enum {
  ZCAN_INFO_POWER_OFF = 0x0001,
  ZCAN_INFO_POWER_MIN_U = 0x0002,     /**< undervoltage */
  ZCAN_INFO_POWER_MAX_I = 0x0004,     /**< overcurrent */
  ZCAN_INFO_POWER_TEMP = 0x0008,      /**< overtemperature */
  ZCAN_INFO_POWER_MODE_MASK = 0x00F0, /**< zcan_info_power_mode << 4 */
  ZCAN_INFO_POWER_RAILCOM = 0x0100,   /**< RailCom cutout active */
} zcan_info_power_bits;

/** Track mode, bits 4-7 of zcan_info_power::status */
typedef enum {
  ZCAN_INFO_POWER_RUN = 0,
  ZCAN_INFO_POWER_SSP0 = 1,    /**< collective stop, speed step 0 */
  ZCAN_INFO_POWER_SSPE = 2,    /**< emergency collective stop */
  ZCAN_INFO_POWER_SERVICE = 4, /**< service mode programming */
  ZCAN_INFO_POWER_UPDATE = 5,  /**< decoder update */
  ZCAN_INFO_POWER_SOUND = 6,   /**< sound load */
  ZCAN_INFO_POWER_ERROR = 8,
  ZCAN_INFO_POWER_ERROR_SERVICE = 9,
} zcan_info_power_mode;

/**
 * Info types of zcan_info_modul::type, with the format of
 * zcan_info_modul::value
 */
typedef enum {
  ZCAN_INFO_HW_VERSION = 1, /**< major << 24 | minor << 16 | build */
  ZCAN_INFO_SW_VERSION = 2, /**< major << 24 | minor << 16 | build */
  ZCAN_INFO_BUILD_DATE = 3, /**< year << 16 | month << 8 | day */
  ZCAN_INFO_BUILD_TIME = 4, /**< hour << 24 | minute << 16 | second << 8 */
  ZCAN_INFO_CLOCK_DATE = 5, /**< as ZCAN_INFO_BUILD_DATE; writable */
  ZCAN_INFO_CLOCK_TIME = 6, /**< as ZCAN_INFO_BUILD_TIME; writable */
  ZCAN_INFO_RADIO_HW_VERSION = 8, /**< radio module, as ZCAN_INFO_HW_VERSION */
  ZCAN_INFO_RADIO_SW_VERSION = 9, /**< radio module, as ZCAN_INFO_SW_VERSION */
  ZCAN_INFO_RADIO_CHANNEL = 10,   /**< radio channel of the central */
  ZCAN_INFO_RADIO_RX_COUNT = 12,  /**< radio frames received, bits 0-15 */
  ZCAN_INFO_RADIO_TX_COUNT = 13,  /**< radio frames sent, bits 0-15 */
  ZCAN_INFO_CENTRAL_RADIO_HW_VERSION = 18, /**< as ZCAN_INFO_HW_VERSION */
  ZCAN_INFO_CENTRAL_RADIO_SW_VERSION = 19, /**< as ZCAN_INFO_SW_VERSION */
  ZCAN_INFO_MODUL_NUMBER = 20,             /**< logical module number */
  ZCAN_INFO_DEVICE_TYPE = 100,             /**< zcan_info_device */
  ZCAN_INFO_MODUL_MODE = 101,              /**< raw */
  ZCAN_INFO_IP_ADDRESS = 128,              /**< IPv4 address, raw */
  ZCAN_INFO_RUN_TIME = 200,                /**< seconds since power on */
  ZCAN_INFO_OPTIONS = 800,                 /**< module options, raw */
  ZCAN_INFO_OPTIONS_OUT1 = 801,    /**< outputs: count of LED, switch, servo,
                                      motor in bytes 0..3 */
  ZCAN_INFO_OPTIONS_OUT2 = 802,    /**< track outputs, raw */
  ZCAN_INFO_OPTIONS_INP1 = 811,    /**< inputs: count of inputs, ADC, keys in
                                      bytes 0..2 */
  ZCAN_INFO_CFG_SECTIONS = 0x0201, /**< active config: track sections */
  ZCAN_INFO_CFG_POINTS = 0x0202,   /**< active config: turnouts */
  ZCAN_INFO_CFG_SIGNALS = 0x0203,  /**< active config: signals */
  ZCAN_INFO_ADDON1 = 0x0210,       /**< add-ons at connector 1: type << 16 |
                                      current << 8 | count */
  ZCAN_INFO_ADDON2 = 0x0220, /**< add-ons at connector 2, as ZCAN_INFO_ADDON1 */
  ZCAN_INFO_ADDON1_HW_VERSION = 0x2000, /**< as ZCAN_INFO_HW_VERSION */
  ZCAN_INFO_ADDON1_SW_VERSION = 0x2010, /**< as ZCAN_INFO_SW_VERSION */
  ZCAN_INFO_ADDON2_HW_VERSION = 0x2800, /**< as ZCAN_INFO_HW_VERSION */
  ZCAN_INFO_ADDON2_SW_VERSION = 0x2810, /**< as ZCAN_INFO_SW_VERSION */
} zcan_info_type;

/** Values of ZCAN_INFO_DEVICE_TYPE and of the add-on type */
typedef enum {
  ZCAN_INFO_DEVICE_STEIN = 0x9003,
  ZCAN_INFO_DEVICE_STEIN_LIGHT = 0x9013,
  ZCAN_INFO_DEVICE_SERVO_ADDON = 0x9100,
} zcan_info_device;

/** Types of zcan_info_tse_stats::type */
typedef enum {
  ZCAN_INFO_TSE_DCC_BIDI = 0x0000, /**< DCC packets sent, BiDi received */
} zcan_info_tse_type;

/** Types of zcan_info_bidi::type, with the format of zcan_info_bidi::data */
typedef enum {
  ZCAN_INFO_BIDI_SPEED = 0x0100,      /**< km/h */
  ZCAN_INFO_BIDI_TILT_CURVE = 0x0101, /**< packed, raw */
  ZCAN_INFO_BIDI_CV = 0x0200,
  ZCAN_INFO_BIDI_QOS = 0x0300,       /**< quality of service */
  ZCAN_INFO_BIDI_LEVEL = 0x0400,     /**< fill level %, + container 0..4 */
  ZCAN_INFO_BIDI_DIRECTION = 0x0800, /**< direction byte, raw */
  ZCAN_INFO_BIDI_TRACK_U = 0x1000,   /**< track voltage, 100 mV */
  ZCAN_INFO_BIDI_ALARM = 0x1100,     /**< zcan_info_bidi_alarm_bits */
} zcan_info_bidi_type;

/** Bits of zcan_info_bidi::data for ZCAN_INFO_BIDI_ALARM */
typedef enum {
  ZCAN_INFO_BIDI_ALARM_MOTOR = 0x01,
  ZCAN_INFO_BIDI_ALARM_OUTPUTS = 0x02,
  ZCAN_INFO_BIDI_ALARM_TEMP = 0x04,
} zcan_info_bidi_alarm_bits;

/** zcan_info_bidi::data in a reply that has no value */
#define ZCAN_INFO_BIDI_FAILED 0xFFFFFFFFu

/** Types of zcan_info_zack::type */
typedef enum {
  ZCAN_INFO_ZACK_SCAN = 0x0100,
  ZCAN_INFO_ZACK_LOCO = 0x0200,
} zcan_info_zack_type;

/** Values of zcan_info_config_docu::cmd */
typedef enum {
  ZCAN_INFO_DOCU_NEXT =
    0x0001, /**< tag that follows zcan_info_config_docu::tag */
} zcan_info_docu_cmd;

/** Bits of zcan_info_time_diff_cfg::mode */
typedef enum {
  ZCAN_INFO_TD_SECTION = 0x01,        /**< one section, occupied until free */
  ZCAN_INFO_TD_SECTION3_MID = 0x02,   /**< 3 sections, the middle one */
  ZCAN_INFO_TD_SECTION3_OUTER = 0x03, /**< 3 sections, 1st free .. 3rd busy */
  ZCAN_INFO_TD_SECTION3_FRONT = 0x04, /**< 3 sections, 2nd busy .. 3rd busy */
  ZCAN_INFO_TD_BALISE = 0x08,         /**< 2 inputs; pin3 optional section */
  ZCAN_INFO_TD_METHOD_MASK = 0x3F,
  ZCAN_INFO_TD_NO_ADDRESS = 0x40, /**< no loco address detection */
  ZCAN_INFO_TD_ONE_SHOT = 0x80,   /**< deleted after one measurement */
  ZCAN_INFO_TD_NONE = 0xFF,       /**< mode and all pins: clear / empty slot */
} zcan_info_td_mode;

/** Power Info [0x08.0x00] Z_REQ, DLC 3 */
typedef struct {
  uint16_t nid; /**< device asked */
  uint8_t pin;  /**< output */
} zcan_info_power_req;

/** Power Info [0x08.0x00] reply, DLC 8 */
typedef struct {
  uint8_t pin;      /**< output; 1 = track 1, 2 = track 2 */
  uint16_t status;  /**< zcan_info_power_bits */
  uint16_t voltage; /**< track voltage, raw */
  uint16_t current; /**< track current, raw */
} zcan_info_power;

/** Track Signal Statistics [0x08.0x02], DLC 8, counts per second */
typedef struct {
  uint16_t nid;      /**< sender */
  uint16_t type;     /**< zcan_info_tse_type */
  uint16_t tx_count; /**< packets sent on the track */
  uint16_t rx_count; /**< feedback messages received */
} zcan_info_tse_stats;

/**
 * Loco Info [0x08.0x04]. Z_REQ DLC 2, others DLC 8; a DLC 6 form leaves out
 * DB7-8. Totals, 16 bit wrap-around.
 */
typedef struct {
  uint16_t nid;      /**< vehicle NId */
  uint16_t tx_count; /**< track commands sent */
  uint16_t rx_count; /**< feedback messages received */
} zcan_info_loco;

/** BiDi Info [0x08.0x05] Z_REQ, DLC 6 */
typedef struct {
  uint16_t src_nid; /**< device that answers */
  uint16_t nid;     /**< vehicle or accessory NId */
  uint16_t type;    /**< zcan_info_bidi_type */
} zcan_info_bidi_req;

/** BiDi Info [0x08.0x05] reply, DLC 8 */
typedef struct {
  uint16_t nid;  /**< vehicle or accessory NId */
  uint16_t type; /**< zcan_info_bidi_type */
  uint32_t data; /**< format per type; ZCAN_INFO_BIDI_FAILED */
} zcan_info_bidi;

/**
 * Module Info [0x08.0x08]. Z_REQ DLC 4, others DLC 8; a DLC 6 form carries
 * type and value only, the module is the sender.
 */
typedef struct {
  uint16_t nid;   /**< module */
  uint16_t type;  /**< zcan_info_type */
  uint32_t value; /**< format per zcan_info_type */
} zcan_info_modul;

/** Module Config [0x08.0x0A]. Z_REQ DLC 6, others DLC 8 */
typedef struct {
  uint16_t nid; /**< module */
  uint32_t tag; /**< parameter key, per module */
  uint16_t value;
} zcan_info_config;

/** ZACK Info [0x08.0x06], DLC 6 */
typedef struct {
  uint16_t nid;  /**< vehicle NId */
  uint16_t type; /**< zcan_info_zack_type */
  uint16_t value;
} zcan_info_zack;

/**
 * Module Config Docu [0x08.0x0C], DLC 8 in every mode: walks the tag list of
 * a module. Start with tag 0; each reply carries the next tag. Tag 0,
 * 0xFFFFFFFF or a repeated tag ends the list.
 */
typedef struct {
  uint16_t nid; /**< module */
  uint16_t cmd; /**< zcan_info_docu_cmd */
  uint32_t tag; /**< request: previous tag; reply: next tag */
} zcan_info_config_docu;

/** Time Diff Config [0x08.0x18]. Z_REQ DLC 4, others DLC 8 */
typedef struct {
  uint16_t nid;           /**< module that measures */
  uint16_t time_diff_nid; /**< 0x5F00..0x5FFF */
  uint8_t mode;           /**< zcan_info_td_mode */
  uint8_t pin[3];         /**< section or input; 0xFF = none */
} zcan_info_time_diff_cfg;

/** Build a power info request, Z_REQ */
void zcan_info_power_req_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_info_power_req const* p);

/** Parse a power info request; false if not one or short */
bool zcan_info_power_req_parse(zcan_msg const* m, zcan_info_power_req* p);

/** Build a power info reply, Z_EVT or Z_ACK */
void zcan_info_power_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_info_power const* p);

/** Parse a power info reply (any mode but Z_REQ); false if not one or short */
bool zcan_info_power_parse(zcan_msg const* m, zcan_info_power* p);

/** Build track signal statistics, Z_EVT or Z_ACK */
void zcan_info_tse_stats_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_info_tse_stats const* p);

/** Parse track signal statistics (any mode but Z_REQ); false if not one */
bool zcan_info_tse_stats_parse(zcan_msg const* m, zcan_info_tse_stats* p);

/** Build a loco info; Z_REQ leaves out the counts */
void zcan_info_loco_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_loco const* p);

/** Parse a loco info; Z_REQ zeroes the counts. False if not one or short */
bool zcan_info_loco_parse(zcan_msg const* m, zcan_info_loco* p);

/** Build a BiDi info request, Z_REQ */
void zcan_info_bidi_req_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_info_bidi_req const* p);

/** Parse a BiDi info request; false if not one or short */
bool zcan_info_bidi_req_parse(zcan_msg const* m, zcan_info_bidi_req* p);

/** Build a BiDi info reply, Z_EVT or Z_ACK */
void zcan_info_bidi_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_bidi const* p);

/** Parse a BiDi info reply (any mode but Z_REQ); false if not one or short */
bool zcan_info_bidi_parse(zcan_msg const* m, zcan_info_bidi* p);

/** Build a module info; Z_REQ leaves out p->value */
void zcan_info_modul_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_info_modul const* p);

/**
 * Parse a module info; p->value = 0 for Z_REQ. A DLC 6 form sets p->nid to
 * the sender. False if not one or short
 */
bool zcan_info_modul_parse(zcan_msg const* m, zcan_info_modul* p);

/** Build a module config; Z_REQ leaves out p->value */
void zcan_info_config_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_info_config const* p);

/** Parse a module config; p->value = 0 for Z_REQ. False if not one or short */
bool zcan_info_config_parse(zcan_msg const* m, zcan_info_config* p);

/** Build a ZACK info, DLC 6 */
void zcan_info_zack_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_info_zack const* p);

/** Parse a ZACK info; false if not one or short */
bool zcan_info_zack_parse(zcan_msg const* m, zcan_info_zack* p);

/** Build a config docu, DLC 8 */
void zcan_info_config_docu_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_info_config_docu const* p);

/** Parse a config docu; false if not one or short */
bool zcan_info_config_docu_parse(zcan_msg const* m, zcan_info_config_docu* p);

/** Build a time diff config; Z_REQ leaves out p->mode and p->pin */
void zcan_info_time_diff_cfg_build(zcan_msg* m,
                                   uint16_t own_nid,
                                   zcan_mode mode,
                                   zcan_info_time_diff_cfg const* p);

/**
 * Parse a time diff config; Z_REQ zeroes p->mode and p->pin. False if not one
 * or short
 */
bool zcan_info_time_diff_cfg_parse(zcan_msg const* m,
                                   zcan_info_time_diff_cfg* p);
