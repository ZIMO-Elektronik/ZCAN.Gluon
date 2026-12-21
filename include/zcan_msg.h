/**
 * @file   zcan_msg.h
 * @brief  ZCAN message type, 29-bit ID packing, little-endian field access
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

/**
 * Group, ID bits 27..24, per ZIMO CAN protocol 4.41. Names follow the section
 * headings; 0xD is undocumented. The UDP-only groups 0x1n do not fit 4 bits
 * and are not CAN groups.
 */
typedef enum {
  ZCAN_GRP_SYSTEM = 0x0,        /**< System Control */
  ZCAN_GRP_ACCESSORY = 0x1,     /**< Accessory Command */
  ZCAN_GRP_VEHICLE = 0x2,       /**< Fahrzeug Control */
  ZCAN_GRP_FREE = 0x3,          /**< Free Group, currently unused */
  ZCAN_GRP_GBS = 0x4,           /**< Gleisbildstellpult, overview table only */
  ZCAN_GRP_TRAIN_CONTROL = 0x5, /**< overview table: Config */
  ZCAN_GRP_TSE = 0x6,           /**< Track Signal Engine; table: TrackCfg */
  ZCAN_GRP_DATA = 0x7,          /**< Data */
  ZCAN_GRP_INFO = 0x8,          /**< Info / Config */
  ZCAN_GRP_THIRD_PARTY = 0x9,   /**< free for third-party systems */
  ZCAN_GRP_NETWORK = 0xA,       /**< Network */
  ZCAN_GRP_RCS_EXECUTE = 0xB,   /**< Railway Control System, Execute */
  ZCAN_GRP_RCS_PANEL = 0xC,     /**< Panel (Railway Control System), Def. */
  ZCAN_GRP_FILE_CONTROL = 0xE,  /**< File Control: open, close, ... */
  ZCAN_GRP_FILE_TRANSFER = 0xF, /**< File Transfer; ID has counter + file ID */
} zcan_group;

/** Mode, ID bits 17..16 */
typedef enum { Z_REQ = 0, Z_CMD = 1, Z_EVT = 2, Z_ACK = 3 } zcan_mode;

/**
 * ZCAN message with the 29-bit ID kept decoded.
 *
 * In-memory only: enum size differs between compilers (GCC int, IAR smallest
 * fitting type), so never memcpy this struct to flash or across a link.
 */
typedef struct {
  zcan_group group; /**< 4 bit; may hold unnamed values from the bus */
  uint8_t cmd;      /**< 6 bit, meaning per group: zcan_<group>_cmd */
  zcan_mode mode;
  uint16_t nid;    /**< network ID of the sender */
  uint8_t len;     /**< 0..8 */
  uint8_t data[8]; /**< little-endian fields, see zcan_set_u16() etc. */
} zcan_msg;

/**
 * 29-bit extended ID from m: flag(1) group(4) cmd(6) mode(2) nid(16).
 * Fields are masked to their width, an oversized cmd cannot spill into group.
 */
uint32_t zcan_id_pack(zcan_msg const* m);

/**
 * Split a 29-bit ID into m's group, cmd, mode and nid; len and data untouched.
 * Group 0xF (file transfer): cmd and mode hold the 8-bit counter, nid the
 * file ID.
 */
void zcan_id_unpack(zcan_msg* m, uint32_t id);

/**
 * True if m is command cmd of group; the first check of every parse.
 * Always false for ZCAN_GRP_FILE_TRANSFER: its ID holds a counter, not a cmd,
 * so check m->group alone there.
 */
bool zcan_msg_is(zcan_msg const* m, zcan_group group, uint8_t cmd);

/** Write v little-endian to p[0..1], independent of host byte order */
void zcan_set_u16(uint8_t* p, uint16_t v);

/** Write v little-endian to p[0..3], independent of host byte order */
void zcan_set_u32(uint8_t* p, uint32_t v);

/** Read little-endian p[0..1] */
uint16_t zcan_get_u16(uint8_t const* p);

/** Read little-endian p[0..3] */
uint32_t zcan_get_u32(uint8_t const* p);

/**
 * Start building m: set the ID fields, len = 0, data zeroed. Then append the
 * payload with zcan_put_u8() etc. in spec order DB1..DB8; len counts along, so
 * the DLC always matches what was written.
 */
void zcan_msg_init(
  zcan_msg* m, zcan_group group, uint8_t cmd, zcan_mode mode, uint16_t nid);

/** Append v at data[len], len += 1. Writes nothing if it does not fit */
void zcan_put_u8(zcan_msg* m, uint8_t v);

/** Append v little-endian at data[len], len += 2. Nothing if it does not fit */
void zcan_put_u16(zcan_msg* m, uint16_t v);

/** Append v little-endian at data[len], len += 4. Nothing if it does not fit */
void zcan_put_u32(zcan_msg* m, uint32_t v);

/** Append the low 3 bytes of v little-endian, len += 3. Nothing if no fit */
void zcan_put_u24(zcan_msg* m, uint32_t v);

/**
 * Sequential payload reader for parsing; the counterpart of zcan_put_u8() etc.
 * A read past len sets ok = false and returns 0; once ok is false every
 * further read fails too, so one check of ok at the end covers all fields.
 */
typedef struct {
  zcan_msg const* m;
  uint8_t pos; /**< next byte to read */
  bool ok;     /**< false once any read did not fit into len */
} zcan_reader;

/** Reader at data[0] of m, ok = true */
zcan_reader zcan_reader_init(zcan_msg const* m);

/** Read data[pos], pos += 1 */
uint8_t zcan_read_u8(zcan_reader* r);

/** Read little-endian data[pos..pos+1], pos += 2 */
uint16_t zcan_read_u16(zcan_reader* r);

/** Read little-endian data[pos..pos+3], pos += 4 */
uint32_t zcan_read_u32(zcan_reader* r);

/** Read little-endian data[pos..pos+2] as a 24-bit value, pos += 3 */
uint32_t zcan_read_u24(zcan_reader* r);
