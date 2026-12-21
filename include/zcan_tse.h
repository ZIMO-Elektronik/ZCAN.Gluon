/**
 * @file   zcan_tse.h
 * @brief  Group 0x06 Track Signal Engine: track mode, decoder programming
 *         (CV read / write), loco find, RailCom logon, decoder GUI, RailCom
 *         raw data
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_info.h"
#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_TSE; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_TSE_MODE = 0x00,
  ZCAN_TSE_INFO = 0x02,
  ZCAN_TSE_CLEAR = 0x04,
  ZCAN_TSE_WRITE_BIT = 0x06,
  ZCAN_TSE_READ = 0x08,
  ZCAN_TSE_WRITE = 0x09,
  ZCAN_TSE_WRITE16 = 0x0D,
  ZCAN_TSE_BUFFER_READ = 0x0E,
  ZCAN_TSE_FIND = 0x10,
  ZCAN_TSE_LOGON_CTRL = 0x11,
  ZCAN_TSE_LOGON_RESULT = 0x12,
  ZCAN_TSE_LOGON_ASSIGN = 0x13,
  ZCAN_TSE_GUI = 0x14,
  ZCAN_TSE_GUI_PROGRESS = 0x15,
  ZCAN_TSE_GUI_LOG = 0x16,
  ZCAN_TSE_BIDI_BROADCAST = 0x1D,
  ZCAN_TSE_BIDI_DATA = 0x1E,
} zcan_tse_cmd;

/**
 * Track Mode [0x06.0x00]. Z_REQ DLC 3 (nid, pin), other modes DLC 8; parse
 * also takes DLC 4 (voltage, current 0). Z_REQ / Z_CMD: nid = central. Reply:
 * nid = owner of service mode (0 = none). Reply mode ZCAN_INFO_POWER_RUN or
 * ZCAN_INFO_POWER_SSP0 = service mode left, ZCAN_INFO_POWER_ERROR_SERVICE =
 * service mode refused (voltage and current 0xFFFF).
 */
typedef struct {
  uint16_t nid;
  uint8_t pin;      /**< track output */
  uint8_t mode;     /**< zcan_info_power_mode; Z_CMD: 0 = leave, else enter */
  uint16_t voltage; /**< mV */
  uint16_t current; /**< mA */
} zcan_tse_mode;

/**
 * Values of zcan_tse_info::code. Codes marked "|" carry a value in the low
 * bits: compare 0xFF00 on both sides (RESET: 0xF023). ZCAN_TSE_INFO_MASK keeps
 * the low nibble and does not strip the value.
 */
typedef enum {
  ZCAN_TSE_INFO_NONE = 0x0000,
  ZCAN_TSE_INFO_INIT_READ = 0x1001,
  ZCAN_TSE_INFO_INIT_WRITE_BIT = 0x1002,
  ZCAN_TSE_INFO_INIT_WRITE = 0x1003,
  ZCAN_TSE_INFO_INIT_WRITE16 = 0x1004, /**< Write16 accepted */
  ZCAN_TSE_INFO_INIT_READ_X = 0x1005,
  ZCAN_TSE_INFO_INIT_WRITE_X = 0x1006,
  ZCAN_TSE_INFO_INIT_SERVICE = 0x1010, /**< service mode starts */
  ZCAN_TSE_INFO_POWER = 0x1020,
  ZCAN_TSE_INFO_POWER_OK = 0x1021,
  ZCAN_TSE_INFO_IDLE = 0x1022,
  ZCAN_TSE_INFO_RESET = 0x1023, /**< | reference byte, compare 0xF023 */
  ZCAN_TSE_INFO_STEP0 = 0x2000, /**< | retry */
  ZCAN_TSE_INFO_STEP1 = 0x2100,
  ZCAN_TSE_INFO_STEP2 = 0x2200,
  ZCAN_TSE_INFO_BYTE = 0x3000, /**< | bit count, service mode read */
  ZCAN_TSE_INFO_BYTE1 = 0x3100,
  ZCAN_TSE_INFO_BYTE2 = 0x3200,
  ZCAN_TSE_INFO_SENT_READ = 0x4000,      /**< | n, DCC packet sent */
  ZCAN_TSE_INFO_SENT_WRITE_BIT = 0x4100, /**< | n */
  ZCAN_TSE_INFO_SENT_WRITE = 0x4200,     /**< | n */
  ZCAN_TSE_INFO_SENT_WRITE16 = 0x4300,   /**< | n */
  ZCAN_TSE_INFO_BIDI = 0x5000,           /**< | value, first RailCom value */
  ZCAN_TSE_INFO_REPEAT = 0x8100,
  ZCAN_TSE_INFO_BUSY0 = 0x8200, /**< busy, send again later */
  ZCAN_TSE_INFO_BUSY1 = 0x8300,
  ZCAN_TSE_INFO_BUSY2 = 0x8400,
  ZCAN_TSE_INFO_POWER_SET = 0x9000,
  ZCAN_TSE_INFO_ERROR = 0xF000,
  ZCAN_TSE_INFO_ERR_OBJ = 0xF001,     /**< wrong central NId */
  ZCAN_TSE_INFO_ERR_LOCO = 0xF002,    /**< unknown vehicle */
  ZCAN_TSE_INFO_ERR_NUM = 0xF003,     /**< invalid CV number */
  ZCAN_TSE_INFO_ERR_DONE = 0xF010,    /**< all retries sent, no RailCom */
  ZCAN_TSE_INFO_ERR_BOOSTER = 0xF080, /**< booster mode */
  ZCAN_TSE_INFO_ERR_TIMEOUT = 0xF090,
  ZCAN_TSE_INFO_ERR_SERVICE_READ1 = 0xF110,
  ZCAN_TSE_INFO_ERR_SERVICE_WRITE1 = 0xF180,
  ZCAN_TSE_INFO_ERR_SERVICE_SYS = 0xF201,
  ZCAN_TSE_INFO_ERR_SERVICE_CMD = 0xF202, /**< refused in service mode */
  ZCAN_TSE_INFO_ERR_SERVICE_READ2 = 0xF210,
  ZCAN_TSE_INFO_ERR_SERVICE_WRITE2 = 0xF280,
  ZCAN_TSE_INFO_MASK = 0xF00F,
} zcan_tse_info_code;

/** Info / Error [0x06.0x02], DLC 8 in every mode, DB8 = 0 */
typedef struct {
  uint16_t nid;     /**< vehicle NId, 0 in service mode */
  uint32_t cfg_num; /**< 24 bit, CV number of the running job */
  uint16_t code;    /**< zcan_tse_info_code */
} zcan_tse_info;

/** Values of zcan_tse_clear::options */
typedef enum { ZCAN_TSE_CLEAR_ALL = 0x1000 } zcan_tse_clear_option;

/** Prog Clear [0x06.0x04], DLC 6: drop the CV values the central stored */
typedef struct {
  uint16_t obj_nid; /**< central */
  uint16_t nid;     /**< vehicle NId */
  uint16_t options; /**< zcan_tse_clear_option */
} zcan_tse_clear;

/** Write Bit [0x06.0x06], DLC 8. DB8: bit low nibble, value high nibble */
typedef struct {
  uint16_t obj_nid; /**< central */
  uint16_t nid;     /**< vehicle NId */
  uint32_t cfg_num; /**< 24 bit, CV number */
  uint8_t bit;      /**< 0..7 */
  uint8_t value;    /**< 0 / 1 */
} zcan_tse_write_bit;

/**
 * Read [0x06.0x08], Write [0x06.0x09], Buffer Read [0x06.0x0E]. DLC 8; a
 * Buffer Read Z_CMD has DLC 7 (no value). Read and Buffer Read parse take
 * DLC 7 (value 0); Write needs DLC 8. Reply: obj_nid = central, nid 0 in
 * service mode. A Buffer Read is answered with a Read.
 */
typedef struct {
  uint16_t obj_nid; /**< central */
  uint16_t nid;     /**< vehicle NId, 0 = service mode */
  uint32_t cfg_num; /**< 24 bit, CV number */
  uint8_t value;    /**< 0 in a read request */
} zcan_tse_cv;

/** Values of zcan_tse_write16::cfg_num */
typedef enum {
  ZCAN_TSE_CV17_18 = 1718, /**< long address */
  ZCAN_TSE_CV31_32 = 3132, /**< index page */
} zcan_tse_cv_pair;

/**
 * Write16 [0x06.0x0D], DLC 8. The central answers with Info
 * ZCAN_TSE_INFO_INIT_WRITE16 and reports the result as a Write Z_EVT.
 */
typedef struct {
  uint16_t obj_nid; /**< central */
  uint16_t nid;     /**< vehicle NId */
  uint16_t cfg_num; /**< zcan_tse_cv_pair; the central also takes 17 and 31 */
  uint16_t value;
} zcan_tse_write16;

/** Values of zcan_tse_find::sub and zcan_tse_stock::sub */
typedef enum {
  ZCAN_TSE_FIND_START_OLD = 0x0010,
  ZCAN_TSE_FIND_START = 0x1000,
  ZCAN_TSE_FIND_PROGRESS = 0x1001, /**< value = tx count, time = ms left */
  ZCAN_TSE_FIND_FOUND = 0x1100,    /**< value = address, time = 250 ms units */
  ZCAN_TSE_FIND_END = 0x1FFF,
  ZCAN_TSE_STOCK_START = 0x0100,
  ZCAN_TSE_STOCK_RESULT = 0x0101, /**< zcan_tse_stock: uid */
  ZCAN_TSE_STOCK_ADDR = 0x0102,
  ZCAN_TSE_STOCK_END = 0x010F,
  ZCAN_TSE_ZACK_SCAN = 0x0180,  /**< value = address */
  ZCAN_TSE_ZACK_FOUND = 0x0181, /**< value = address */
} zcan_tse_find_sub;

/**
 * Find [0x06.0x10], DLC 8 in any mode; parse takes DLC 4 (value, time 0).
 * sys_nid: in a request the asker; in a found report the central's own NId
 * or, from a track module, DB1-2 of its start frame.
 */
typedef struct {
  uint16_t sys_nid;
  uint16_t sub;   /**< zcan_tse_find_sub */
  uint16_t value; /**< DB5-6, meaning per sub */
  uint16_t time;  /**< DB7-8, meaning per sub */
} zcan_tse_find;

/** Find [0x06.0x10] with sub ZCAN_TSE_STOCK_RESULT, DLC 8 */
typedef struct {
  uint16_t sys_nid;
  uint16_t sub; /**< ZCAN_TSE_STOCK_RESULT */
  uint32_t uid; /**< decoder UID */
} zcan_tse_stock;

/** Values of zcan_tse_logon_ctrl::ctrl */
typedef enum {
  ZCAN_TSE_LOGON_STOP = 0x0000,
  ZCAN_TSE_LOGON_FULL = 0x0001,        /**< send until count runs out */
  ZCAN_TSE_LOGON_ONCE = 0x0002,        /**< stop at the first answer */
  ZCAN_TSE_LOGON_NEW_SESSION = 0x0200, /**< | FULL or ONCE: session + 5 */
  ZCAN_TSE_LOGON_ASSIGN_ACCEPTED = 0x0010,
  ZCAN_TSE_LOGON_ACTIVE = 0x0800, /**< one per DCC logon enable sent */
  ZCAN_TSE_LOGON_ASSIGNED = 0x1000,
  ZCAN_TSE_LOGON_ERROR = 0x8FFF, /**< damaged logon answer */
} zcan_tse_logon_ctrl_value;

/**
 * Logon Control [0x06.0x11], DLC 6. Parse also takes DLC 8 with obj_nid in
 * front; obj_nid = 0 for DLC 6.
 */
typedef struct {
  uint16_t obj_nid; /**< central, DLC 8 form only */
  uint16_t ctrl;    /**< zcan_tse_logon_ctrl_value */
  uint16_t count;   /**< logon enables to send; reply: left */
  uint16_t ticks;   /**< interval */
} zcan_tse_logon_ctrl;

/** Values of zcan_tse_logon_result::ctrl */
typedef enum {
  ZCAN_TSE_LOGON_RESULT_LOGON = 1, /**< logon answer, nid 0 */
  ZCAN_TSE_LOGON_RESULT_INFO = 2,  /**< short info, nid = wanted address */
} zcan_tse_logon_result_ctrl;

/** Logon Result [0x06.0x12], DLC 8. DB1-2: ctrl bits 0-3, vendor 4-15 */
typedef struct {
  uint8_t ctrl;    /**< zcan_tse_logon_result_ctrl, 4 bit */
  uint16_t vendor; /**< 12 bit */
  uint32_t uid;    /**< decoder UID */
  uint16_t nid;
} zcan_tse_logon_result;

/** Logon Assign [0x06.0x13], DLC 8 in every mode */
typedef struct {
  uint16_t nid; /**< address to assign */
  uint16_t vendor;
  uint32_t uid; /**< decoder UID */
} zcan_tse_logon_assign;

/** Values of zcan_tse_gui::action: request, then status in the replies */
typedef enum {
  ZCAN_TSE_GUI_ZIMO = 0x1000,        /**< read the ZIMO GUI */
  ZCAN_TSE_GUI_RCN218_A = 0x4001,    /**< read RCN-218 data block a */
  ZCAN_TSE_GUI_WAIT_DATA = 0x8001,   /**< Z_EVT; request: RCN-218 block a */
  ZCAN_TSE_GUI_RETRY = 0x8002,       /**< Z_EVT */
  ZCAN_TSE_GUI_DONE = 0x8FFF,        /**< Z_EVT */
  ZCAN_TSE_GUI_ERR_BUSY = 0xF000,    /**< decoder read task active */
  ZCAN_TSE_GUI_ERR_LOCO = 0xF001,    /**< unknown loco; or header timeout */
  ZCAN_TSE_GUI_ERR_BIDI = 0xF002,    /**< no RailCom; or data timeout */
  ZCAN_TSE_GUI_ERR_TIMEOUT = 0xF008, /**< total timeout */
  ZCAN_TSE_GUI_ERR_HEADER = 0xF103,
  ZCAN_TSE_GUI_ERR_VERSION = 0xF104,
} zcan_tse_gui_action;

/** Decoder GUI [0x06.0x14], DLC 8; parse takes DLC 4 (data 0) */
typedef struct {
  uint16_t nid;    /**< vehicle NId */
  uint16_t action; /**< zcan_tse_gui_action */
  uint32_t data;   /**< 0 on CAN */
} zcan_tse_gui;

/** Values of zcan_tse_gui_progress::type */
typedef enum {
  ZCAN_TSE_GUI_INFO_HEADER = 0x01,
  ZCAN_TSE_GUI_INFO_BUILD = 0x02,
  ZCAN_TSE_GUI_INFO_SIZE = 0x03,
  ZCAN_TSE_GUI_INFO_DATE = 0x04,
  ZCAN_TSE_GUI_INFO_TIME = 0x05,
  ZCAN_TSE_GUI_INFO_ADDR = 0x06,
  ZCAN_TSE_GUI_INFO_FX_MAX = 0x07,
  ZCAN_TSE_GUI_INFO_IMAGE = 0x08,
  ZCAN_TSE_GUI_INFO_GAUGE = 0x09,
  ZCAN_TSE_GUI_INFO_CHUNK_LIST = 0x0A,
  ZCAN_TSE_GUI_INFO_BLOCK = 0x10,
  ZCAN_TSE_GUI_INFO_BLOCK_STATE = 0x11,
  ZCAN_TSE_GUI_INFO_QUAD_LOG = 0x20,
} zcan_tse_gui_info_type;

/** GUI Progress [0x06.0x15], DLC 8. DB4-6: tx_count bits 0-11, rx 12-23 */
typedef struct {
  uint16_t nid;      /**< vehicle NId */
  uint8_t type;      /**< zcan_tse_gui_info_type */
  uint16_t tx_count; /**< 12 bit */
  uint16_t rx_count; /**< 12 bit */
  uint8_t bidi_crc;  /**< CRC received */
  uint8_t calc_crc;  /**< CRC calculated */
} zcan_tse_gui_progress;

/** GUI Log [0x06.0x16], DLC 8: one 32-bit GUI datagram in two halves */
typedef struct {
  uint16_t nid;   /**< vehicle NId */
  uint8_t num;    /**< datagram number */
  uint8_t state;  /**< 0 = ok */
  uint16_t data1; /**< upper half */
  uint16_t data2; /**< lower half */
} zcan_tse_gui_log;

/** Offsets of the BiDi frames' nid for accessory decoders */
typedef enum {
  ZCAN_TSE_BIDI_ACC = 0x3000,     /**< + 9-bit accessory address */
  ZCAN_TSE_BIDI_EXT_ACC = 0x3200, /**< + 11-bit extended accessory address */
} zcan_tse_bidi_nid;

/** BiDi Raw Broadcast [0x06.0x1D], DLC 5. data big-endian (DB4 high byte) */
typedef struct {
  uint16_t nid; /**< vehicle or accessory, zcan_tse_bidi_nid */
  uint8_t pin;  /**< receiving pin or section */
  uint16_t data;
} zcan_tse_bidi_broadcast;

/**
 * BiDi Raw Data Channel [0x06.0x1E], DLC 8; parse takes DLC 4..8 (missing
 * data bytes 0). DB4: len high nibble, id low nibble. data big-endian (DB5
 * high byte), left-aligned, unused bits 0.
 */
typedef struct {
  uint16_t nid; /**< vehicle or accessory, zcan_tse_bidi_nid */
  uint8_t pin;  /**< receiving pin or section */
  uint8_t len;  /**< length code, 4 bit */
  uint8_t id;   /**< first raw nibble = RailCom ID, 4 bit */
  uint32_t data;
} zcan_tse_bidi_data;

/** Build a track mode; Z_REQ carries only nid and pin */
void zcan_tse_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_mode const* p);

/** Parse a track mode; Z_REQ zeroes mode, voltage, current. False if not one */
bool zcan_tse_mode_parse(zcan_msg const* m, zcan_tse_mode* p);

/** Build an info, DLC 8 */
void zcan_tse_info_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_info const* p);

/** Parse an info; false if not one or short */
bool zcan_tse_info_parse(zcan_msg const* m, zcan_tse_info* p);

/** Build a prog clear, DLC 6 */
void zcan_tse_clear_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_clear const* p);

/** Parse a prog clear; false if not one or short */
bool zcan_tse_clear_parse(zcan_msg const* m, zcan_tse_clear* p);

/** Build a write bit, DLC 8 */
void zcan_tse_write_bit_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_tse_write_bit const* p);

/** Parse a write bit; false if not one or short */
bool zcan_tse_write_bit_parse(zcan_msg const* m, zcan_tse_write_bit* p);

/** Build a CV read, DLC 8 */
void zcan_tse_read_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_cv const* p);

/** Parse a CV read; DLC 7 gives value 0. False if not one or short */
bool zcan_tse_read_parse(zcan_msg const* m, zcan_tse_cv* p);

/** Build a CV write, DLC 8 */
void zcan_tse_write_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_cv const* p);

/** Parse a CV write; false if not one or not DLC 8 */
bool zcan_tse_write_parse(zcan_msg const* m, zcan_tse_cv* p);

/** Build a buffer read; Z_CMD DLC 7 (no value), other modes DLC 8 */
void zcan_tse_buffer_read_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_tse_cv const* p);

/** Parse a buffer read; DLC 7 gives value 0. False if not one or short */
bool zcan_tse_buffer_read_parse(zcan_msg const* m, zcan_tse_cv* p);

/** Build a write16, DLC 8 */
void zcan_tse_write16_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_tse_write16 const* p);

/** Parse a write16; false if not one or short */
bool zcan_tse_write16_parse(zcan_msg const* m, zcan_tse_write16* p);

/** Build a find, DLC 8 */
void zcan_tse_find_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_tse_find const* p);

/** Parse a find; DLC 4 gives value and time 0. False if not one or short */
bool zcan_tse_find_parse(zcan_msg const* m, zcan_tse_find* p);

/** Build a stock search result, DLC 8 */
void zcan_tse_stock_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_tse_stock const* p);

/** Parse a find with sub ZCAN_TSE_STOCK_RESULT; false otherwise or short */
bool zcan_tse_stock_parse(zcan_msg const* m, zcan_tse_stock* p);

/** Build a logon control, DLC 6 (obj_nid not sent) */
void zcan_tse_logon_ctrl_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_tse_logon_ctrl const* p);

/** Parse a logon control, DLC 6 or 8; false if not one or other DLC */
bool zcan_tse_logon_ctrl_parse(zcan_msg const* m, zcan_tse_logon_ctrl* p);

/** Build a logon result, DLC 8 */
void zcan_tse_logon_result_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_logon_result const* p);

/** Parse a logon result; false if not one or short */
bool zcan_tse_logon_result_parse(zcan_msg const* m, zcan_tse_logon_result* p);

/** Build a logon assign, DLC 8 */
void zcan_tse_logon_assign_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_logon_assign const* p);

/** Parse a logon assign; false if not one or short */
bool zcan_tse_logon_assign_parse(zcan_msg const* m, zcan_tse_logon_assign* p);

/** Build a decoder GUI, DLC 8 */
void zcan_tse_gui_build(zcan_msg* m,
                        uint16_t own_nid,
                        zcan_mode mode,
                        zcan_tse_gui const* p);

/** Parse a decoder GUI; DLC 4 gives data 0. False if not one or short */
bool zcan_tse_gui_parse(zcan_msg const* m, zcan_tse_gui* p);

/** Build a GUI progress, DLC 8 */
void zcan_tse_gui_progress_build(zcan_msg* m,
                                 uint16_t own_nid,
                                 zcan_mode mode,
                                 zcan_tse_gui_progress const* p);

/** Parse a GUI progress; false if not one or short */
bool zcan_tse_gui_progress_parse(zcan_msg const* m, zcan_tse_gui_progress* p);

/** Build a GUI log, DLC 8 */
void zcan_tse_gui_log_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_tse_gui_log const* p);

/** Parse a GUI log; false if not one or short */
bool zcan_tse_gui_log_parse(zcan_msg const* m, zcan_tse_gui_log* p);

/** Build a BiDi broadcast, Z_EVT, DLC 5 */
void zcan_tse_bidi_broadcast_build(zcan_msg* m,
                                   uint16_t own_nid,
                                   zcan_tse_bidi_broadcast const* p);

/** Parse a BiDi broadcast; false if not one or short */
bool zcan_tse_bidi_broadcast_parse(zcan_msg const* m,
                                   zcan_tse_bidi_broadcast* p);

/** Build a BiDi data channel frame, Z_EVT, DLC 8 */
void zcan_tse_bidi_data_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_tse_bidi_data const* p);

/** Parse a BiDi data channel frame, DLC 4..8; false if not one or short */
bool zcan_tse_bidi_data_parse(zcan_msg const* m, zcan_tse_bidi_data* p);
