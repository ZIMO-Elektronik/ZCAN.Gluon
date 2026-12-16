/**
 * @file   zcan_train.h
 * @brief  Group 0x05 Train Control: trains (multiple units) of vehicle and
 *         function decoders, their parts and their owner
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_TRAIN_CONTROL; zcan_msg::cmd once group is known
 */
typedef enum {
  ZCAN_TRAIN_PART_LIST = 0x01,
  ZCAN_TRAIN_PART_FIND = 0x02,
  ZCAN_TRAIN_OWNER_SET = 0x03,
  ZCAN_TRAIN_OWNER_DEL = 0x04,
  ZCAN_TRAIN_PART_SET = 0x08,
  ZCAN_TRAIN_PART_DATA = 0x09,
  ZCAN_TRAIN_PART_DEL = 0x0F,
} zcan_train_cmd;

/** Values of zcan_train_owner::flag */
typedef enum {
  ZCAN_TRAIN_OWNER_INIT = 0x0001, /**< owner change starts */
  ZCAN_TRAIN_OWNER_DONE = 0x0002, /**< owner change is complete */
} zcan_train_owner_flag;

/** Values of zcan_train_part_data::type */
typedef enum {
  ZCAN_TRAIN_DATA_OWNER = 0x02,   /**< value owner NId, owner_num in DB6 */
  ZCAN_TRAIN_DATA_CODE = 0x04,    /**< train code (short number) */
  ZCAN_TRAIN_DATA_DIR_INV = 0x10, /**< value bit 0: part runs reversed */
  ZCAN_TRAIN_DATA_SPEED = 0x11,   /**< relative speed in %, 100 = no change */
} zcan_train_data_type;

/** Bits of zcan_train_part_list::flags and of a Part Set Z_CMD state */
typedef enum {
  ZCAN_TRAIN_FLAG_DIR_INV = 0x80, /**< part runs reversed */
} zcan_train_flag_bits;

/** Reply value of an NId or value field: no train, not found, or failed */
typedef enum { ZCAN_TRAIN_NONE = 0xFFFF } zcan_train_none;

/**
 * Train Part List [0x05.0x01]: part idx of a train. Z_REQ DLC 3 (train_nid,
 * idx), reply DLC 8. Failed reply: nid and owner_nid 0xFFFF, flags and idx
 * 0xFF.
 */
typedef struct {
  uint16_t train_nid;
  uint8_t idx;
  uint16_t nid; /**< decoder NId of the part */
  uint16_t owner_nid;
  uint8_t flags; /**< ZCAN_TRAIN_FLAG_DIR_INV */
} zcan_train_part_list;

/**
 * Train Part Find [0x05.0x02]: the train of a decoder. Z_REQ DLC 2 (nid),
 * reply DLC 8. Decoder in no train: train_nid, owner_nid and DB7-8 0xFFFF.
 */
typedef struct {
  uint16_t nid; /**< decoder NId */
  uint16_t train_nid;
  uint16_t owner_nid;
  uint8_t owner_num; /**< train number of the owner */
  bool dir_inv;      /**< DB8 bit 0: part runs reversed */
  uint8_t speed;     /**< DB8 bits 1-7: relative speed in % */
} zcan_train_part_find;

/** Train Owner Set [0x05.0x03], DLC 8 in every mode */
typedef struct {
  uint16_t train_nid;
  uint16_t owner_nid; /**< new owner */
  uint16_t owner_num; /**< new train number of the owner */
  uint16_t flag;      /**< zcan_train_owner_flag */
} zcan_train_owner;

/**
 * Train Part Set [0x05.0x08] and Part Delete [0x05.0x0F], DLC 8 in every mode.
 * Part Set Z_CMD: train_nid 0 = new train; state may hold
 * ZCAN_TRAIN_FLAG_DIR_INV. Part Set reply: train_nid = the train,
 * 0xFFFF = rejected. Replies: state 0 = done, 0xFF = failed.
 */
typedef struct {
  uint16_t train_nid;
  uint16_t nid; /**< decoder NId */
  uint16_t owner_nid;
  uint8_t owner_num; /**< train number of the owner */
  uint8_t state;
} zcan_train_part;

/**
 * Train Part Data [0x05.0x09]: one property of a part. Z_REQ DLC 6 (no
 * value), others DLC 8. Reply value 0xFFFF = failed.
 */
typedef struct {
  uint16_t train_nid;
  uint16_t nid;      /**< decoder NId */
  uint8_t type;      /**< zcan_train_data_type */
  uint8_t owner_num; /**< DB6, ZCAN_TRAIN_DATA_OWNER only; 0 in a Z_REQ */
  uint16_t value;
} zcan_train_part_data;

/** Build a part list; Z_REQ carries only train_nid and idx */
void zcan_train_part_list_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_list const* p);

/** Parse a part list; Z_REQ zeroes nid, owner_nid, flags. False if not one */
bool zcan_train_part_list_parse(zcan_msg const* m, zcan_train_part_list* p);

/** Build a part find; Z_REQ carries only nid */
void zcan_train_part_find_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_find const* p);

/** Parse a part find; Z_REQ zeroes all but nid. False if not one */
bool zcan_train_part_find_parse(zcan_msg const* m, zcan_train_part_find* p);

/** Build an owner set, DLC 8 */
void zcan_train_owner_set_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_owner const* p);

/** Parse an owner set; false if not one or short */
bool zcan_train_owner_set_parse(zcan_msg const* m, zcan_train_owner* p);

/** Build an owner delete: delete all trains of owner_nid, DLC 2 */
void zcan_train_owner_del_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                uint16_t owner_nid);

/** Parse an owner delete into *owner_nid; false if not one or short */
bool zcan_train_owner_del_parse(zcan_msg const* m, uint16_t* owner_nid);

/** Build a part set, DLC 8 */
void zcan_train_part_set_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_train_part const* p);

/** Parse a part set; false if not one or short */
bool zcan_train_part_set_parse(zcan_msg const* m, zcan_train_part* p);

/** Build a part data; Z_REQ leaves out value and sends DB6 = 0 */
void zcan_train_part_data_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_data const* p);

/** Parse a part data; Z_REQ zeroes owner_num and value. False if not one */
bool zcan_train_part_data_parse(zcan_msg const* m, zcan_train_part_data* p);

/** Build a part delete, DLC 8 */
void zcan_train_part_del_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_train_part const* p);

/** Parse a part delete; false if not one or short */
bool zcan_train_part_del_parse(zcan_msg const* m, zcan_train_part* p);
