/**
 * @file   zcan_veh.h
 * @brief  Group 0x02 Vehicle (Fahrzeug) Control: drive vehicles (speed,
 *         functions, mode) and settle which controller owns a vehicle
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include "zcan_msg.h"

/** Commands of group ZCAN_GRP_VEHICLE; zcan_msg::cmd once group is known */
typedef enum {
  ZCAN_VEH_STATE = 0x00,
  ZCAN_VEH_MODE = 0x01,
  ZCAN_VEH_SPEED = 0x02,
  ZCAN_VEH_FX_STATES = 0x03,
  ZCAN_VEH_FX = 0x04,
  ZCAN_VEH_SX = 0x05,
  ZCAN_VEH_FX_MODE = 0x08,
  ZCAN_VEH_VENDOR_UID = 0x0C,
  ZCAN_VEH_TAKE = 0x0F, /**< no layout known */
  ZCAN_VEH_ACTIVE = 0x10,
  ZCAN_VEH_RECALL = 0x11,
  ZCAN_VEH_LAST_CTRL = 0x12,
  ZCAN_VEH_DELETE = 0x14,
  ZCAN_VEH_STATE_X = 0x20,
} zcan_veh_cmd;

/** Bits of zcan_veh_speed::speed */
typedef enum {
  ZCAN_VEH_SPEED_MASK = 0x03FF,      /**< speed 0..1008, more is scaled */
  ZCAN_VEH_SPEED_DIR = 0x0400,       /**< commanded direction, 1 = reverse */
  ZCAN_VEH_SPEED_DIR_TRACK = 0x0800, /**< direction on the track, replies */
  ZCAN_VEH_SPEED_ESTOP = 0x8000,     /**< emergency stop */
} zcan_veh_speed_bits;

/** Speed steps, low nibble of zcan_veh_mode::m1 */
typedef enum {
  ZCAN_VEH_STEPS_UNKNOWN = 0,
  ZCAN_VEH_STEPS_14 = 1,
  ZCAN_VEH_STEPS_27 = 2,
  ZCAN_VEH_STEPS_28 = 3,
  ZCAN_VEH_STEPS_128 = 4,
  ZCAN_VEH_STEPS_1024 = 5,
} zcan_veh_steps;

/** Special function numbers of zcan_veh_fx::nr in a ZCAN_VEH_SX frame */
typedef enum {
  ZCAN_VEH_SX_MANUAL = 1,    /**< 0 off, 1 on */
  ZCAN_VEH_SX_SHUNTING = 2,  /**< 0 off, 1 AzBz, 2 half */
  ZCAN_VEH_SX_EAST_WEST = 3, /**< 0 no change, 1 east, 2 west */
} zcan_veh_sx_nr;

/** Modes of zcan_veh_active::mode */
typedef enum {
  ZCAN_VEH_ACTIVE_QUERY = 0x00,
  ZCAN_VEH_ACTIVE_CONTROL = 0x01, /**< resend every 500..1000 ms */
  ZCAN_VEH_ACTIVE_LAN = 0x08,     /**< owner is a LAN client */
  ZCAN_VEH_ACTIVE_TAKE = 0x10,    /**< take over from another controller */
  ZCAN_VEH_ACTIVE_NET_ACK = 0x55,
  ZCAN_VEH_ACTIVE_REFRESH = 0xAA,
  ZCAN_VEH_ACTIVE_PRIO1 = 0xD1, /**< set priority 1 (foreground) */
} zcan_veh_active_mode;

/** Vehicle State [0x02.0x00]. Z_REQ DLC 2, replies DLC 8 */
typedef struct {
  uint16_t nid;      /**< vehicle NId */
  uint8_t train;     /**< train NId & 0xFF */
  uint16_t flags;    /**< DB4-5 raw */
  uint8_t ctrl_sec;  /**< 256 ms units since the last control */
  uint16_t ctrl_nid; /**< device that last controlled it */
} zcan_veh_state;

/**
 * Vehicle Mode [0x02.0x01]. Z_REQ DLC 2, others DLC 8; a DLC 5 form leaves
 * out train_nid.
 */
typedef struct {
  uint16_t nid; /**< vehicle NId */
  uint8_t m1;   /**< bits 0-3 zcan_veh_steps, 4-7 track format (raw) */
  uint8_t m2;   /**< number of functions */
  uint8_t m3;   /**< bit 0 pulse Fx, 1 analog Fx, 2-3 speed limit */
  uint16_t train_nid;
} zcan_veh_mode;

/**
 * Vehicle Speed [0x02.0x02]. Z_REQ DLC 2, others DLC 8; DLC 6 and 4 forms
 * leave out master_nid, and div too.
 */
typedef struct {
  uint16_t nid;        /**< vehicle NId */
  uint16_t speed;      /**< zcan_veh_speed_bits */
  uint8_t div;         /**< shunting divisor; in replies the shunting mode
                          (ZCAN_VEH_SX_SHUNTING) */
  uint16_t master_nid; /**< who took the vehicle last */
} zcan_veh_speed;

/**
 * Vehicle Fx States [0x02.0x03]: F0..F31 at once. Z_REQ DLC 2, others DLC 8;
 * a DLC 6 form leaves out master_nid.
 */
typedef struct {
  uint16_t nid;        /**< vehicle NId */
  uint32_t fx;         /**< bit n = Fn, F0 = DB3 bit 0 */
  uint16_t master_nid; /**< who took the vehicle last */
} zcan_veh_fx_states;

/**
 * Vehicle Function [0x02.0x04] and Special Function [0x02.0x05]. Z_REQ DLC 4,
 * others DLC 6. Fx nr: 0..31 on/off, 256..511 analog 0..255, 32768.. binary
 * states. Sx nr: zcan_veh_sx_nr; reply value 0xFFFF = unknown nr.
 */
typedef struct {
  uint16_t nid; /**< vehicle NId */
  uint16_t nr;
  uint16_t value; /**< 0 = off */
} zcan_veh_fx;

/**
 * Vehicle Fx Mode [0x02.0x08]: 16 functions per group, 2 bits each,
 * bits 1:0 = F(group * 16 + 15) counting down. Z_REQ DLC 4, others DLC 8.
 */
typedef struct {
  uint16_t nid;   /**< vehicle NId */
  uint16_t group; /**< 0..4 */
  uint32_t modes;
} zcan_veh_fx_mode;

/** Vehicle Vendor UId [0x02.0x0C], DLC 8 in every mode */
typedef struct {
  uint16_t nid;    /**< vehicle NId */
  uint16_t vendor; /**< 0xFFFF unknown */
  uint32_t uid;    /**< decoder UId, 0xFFFFFFFF unknown */
} zcan_veh_vendor_uid;

/** Vehicle Active [0x02.0x10]. Z_REQ DLC 2, others DLC 4 */
typedef struct {
  uint16_t nid;  /**< vehicle NId */
  uint16_t mode; /**< zcan_veh_active_mode */
} zcan_veh_active;

/** Vehicle Recall memory [0x02.0x11], Z_CMD, DLC 8 */
typedef struct {
  uint16_t nid[4]; /**< 0 = empty slot */
} zcan_veh_recall;

/** Vehicle Last Controller [0x02.0x12]. Z_REQ DLC 4, others DLC 8 */
typedef struct {
  uint16_t nid;  /**< vehicle NId */
  uint16_t type; /**< 1 latest, 2 latest system device, 3 latest computer */
  uint16_t ctrl_nid;
  uint16_t seconds;
} zcan_veh_last_ctrl;

/** Vehicle Delete [0x02.0x14]. Z_CMD DLC 8 with a check word, replies DLC 6 */
typedef struct {
  uint16_t obj_nid; /**< command station; 0xC000 = all */
  uint16_t nid;     /**< vehicle NId */
  uint16_t value;   /**< Z_CMD: mode, 0x1010 = delete all. Replies: 0x0001
                       deleted, 0xFFFF failed, 0xFF01 check, 0xFF12 bad NId,
                       0xFF13 unknown vehicle */
} zcan_veh_delete;

/** Build a vehicle state; Z_REQ leaves out all but p->nid */
void zcan_veh_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_veh_state const* p);

/** Parse a vehicle state; Z_REQ zeroes all but p->nid. False if not one */
bool zcan_veh_state_parse(zcan_msg const* m, zcan_veh_state* p);

/** Build a vehicle mode; Z_REQ leaves out all but p->nid */
void zcan_veh_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_veh_mode const* p);

/** Parse a vehicle mode; train_nid = 0 from a DLC 5 frame. False if not one */
bool zcan_veh_mode_parse(zcan_msg const* m, zcan_veh_mode* p);

/** Build a vehicle speed; Z_REQ leaves out all but p->nid */
void zcan_veh_speed_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_veh_speed const* p);

/**
 * Parse a vehicle speed; div needs DLC 5, master_nid DLC 8, else 0. False if
 * not one
 */
bool zcan_veh_speed_parse(zcan_msg const* m, zcan_veh_speed* p);

/** Build vehicle fx states; Z_REQ leaves out all but p->nid */
void zcan_veh_fx_states_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_veh_fx_states const* p);

/** Parse vehicle fx states; master_nid needs DLC 8, else 0 */
bool zcan_veh_fx_states_parse(zcan_msg const* m, zcan_veh_fx_states* p);

/** Build a vehicle function; Z_REQ leaves out p->value */
void zcan_veh_fx_build(zcan_msg* m,
                       uint16_t own_nid,
                       zcan_mode mode,
                       zcan_veh_fx const* p);

/** Parse a vehicle function; p->value = 0 for Z_REQ. False if not one */
bool zcan_veh_fx_parse(zcan_msg const* m, zcan_veh_fx* p);

/** Build a vehicle special function; Z_REQ leaves out p->value */
void zcan_veh_sx_build(zcan_msg* m,
                       uint16_t own_nid,
                       zcan_mode mode,
                       zcan_veh_fx const* p);

/** Parse a vehicle special function; p->value = 0 for Z_REQ */
bool zcan_veh_sx_parse(zcan_msg const* m, zcan_veh_fx* p);

/** Build a vehicle fx mode; Z_REQ leaves out p->modes */
void zcan_veh_fx_mode_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_veh_fx_mode const* p);

/** Parse a vehicle fx mode; p->modes = 0 for Z_REQ. False if not one */
bool zcan_veh_fx_mode_parse(zcan_msg const* m, zcan_veh_fx_mode* p);

/** Build a vendor UId, DLC 8 in every mode */
void zcan_veh_vendor_uid_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_veh_vendor_uid const* p);

/** Parse a vendor UId; a Z_REQ may be DLC 2. False if not one */
bool zcan_veh_vendor_uid_parse(zcan_msg const* m, zcan_veh_vendor_uid* p);

/** Build a vehicle active; Z_REQ leaves out p->mode */
void zcan_veh_active_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_active const* p);

/** Parse a vehicle active; p->mode = 0 for Z_REQ. False if not one */
bool zcan_veh_active_parse(zcan_msg const* m, zcan_veh_active* p);

/** Build a recall memory, DLC 8 */
void zcan_veh_recall_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_recall const* p);

/** Parse a recall memory; false if not one or short */
bool zcan_veh_recall_parse(zcan_msg const* m, zcan_veh_recall* p);

/** Build a last controller; Z_REQ leaves out ctrl_nid and seconds */
void zcan_veh_last_ctrl_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_veh_last_ctrl const* p);

/** Parse a last controller; Z_REQ zeroes ctrl_nid and seconds */
bool zcan_veh_last_ctrl_parse(zcan_msg const* m, zcan_veh_last_ctrl* p);

/**
 * Build a vehicle delete; Z_CMD appends the check obj_nid ^ ~nid (DLC 8),
 * other modes DLC 6
 */
void zcan_veh_delete_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_delete const* p);

/** Parse a vehicle delete; false if not one, short, or a Z_CMD check fails */
bool zcan_veh_delete_parse(zcan_msg const* m, zcan_veh_delete* p);

/**
 * Build a state X request [0x02.0x20], Z_REQ DLC 2. Answered with state,
 * mode, speed, fx states and Sx replies, not with a 0x20 frame.
 */
void zcan_veh_state_x_build(zcan_msg* m, uint16_t own_nid, uint16_t nid);

/** Parse a state X request into *nid; false if not one */
bool zcan_veh_state_x_parse(zcan_msg const* m, uint16_t* nid);
