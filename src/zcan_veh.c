/**
 * @file   zcan_veh.c
 * @brief  Group 0x02 Vehicle (Fahrzeug) Control: drive vehicles (speed,
 *         functions, mode) and settle which controller owns a vehicle
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_veh.h"
/**
 * @brief [0x02.0x00] Build a vehicle state message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_state_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_veh_state const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_STATE, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u8(m, p->train);     // DB3
  zcan_put_u16(m, p->flags);    // DB4-5
  zcan_put_u8(m, p->ctrl_sec);  // DB6
  zcan_put_u16(m, p->ctrl_nid); // DB7-8
}

/**
 * @brief [0x02.0x00] Parse a vehicle state message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_state_parse(zcan_msg const* m, zcan_veh_state* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_STATE)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->train = req ? 0 : zcan_read_u8(&r);
  p->flags = req ? 0 : zcan_read_u16(&r);
  p->ctrl_sec = req ? 0 : zcan_read_u8(&r);
  p->ctrl_nid = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x01] Build a vehicle mode message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_mode_build(zcan_msg* m,
                         uint16_t own_nid,
                         zcan_mode mode,
                         zcan_veh_mode const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_MODE, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u8(m, p->m1);         // DB3
  zcan_put_u8(m, p->m2);         // DB4
  zcan_put_u8(m, p->m3);         // DB5
  zcan_put_u16(m, p->train_nid); // DB6-7
  zcan_put_u8(m, 0);             // DB8
}
/**
 * @brief [0x02.0x01] Parse a vehicle mode message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_mode_parse(zcan_msg const* m, zcan_veh_mode* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_MODE)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->m1 = req ? 0 : zcan_read_u8(&r);
  p->m2 = req ? 0 : zcan_read_u8(&r);
  p->m3 = req ? 0 : zcan_read_u8(&r);
  p->train_nid = req || m->len < 7 ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x02] Build a vehicle speed message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_speed_build(zcan_msg* m,
                          uint16_t own_nid,
                          zcan_mode mode,
                          zcan_veh_speed const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_SPEED, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->speed);      // DB3-4
  zcan_put_u8(m, p->div);         // DB5
  zcan_put_u8(m, 0);              // DB6
  zcan_put_u16(m, p->master_nid); // DB7-8
}
/**
 * @brief [0x02.0x02] Parse a vehicle speed message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_speed_parse(zcan_msg const* m, zcan_veh_speed* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_SPEED)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->speed = req ? 0 : zcan_read_u16(&r);
  p->div = req || m->len < 5 ? 0 : zcan_read_u8(&r);
  p->master_nid = 0;
  if (!req && m->len >= 8) {
    (void)zcan_read_u8(&r); // DB6
    p->master_nid = zcan_read_u16(&r);
  }
  return r.ok;
}
/**
 * @brief [0x02.0x03] Build a vehicle fx states message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_fx_states_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_veh_fx_states const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_FX_STATES, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u32(m, p->fx);         // DB3-6
  zcan_put_u16(m, p->master_nid); // DB7-8
}

/**
 * @brief [0x02.0x03] Parse a vehicle fx states message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_fx_states_parse(zcan_msg const* m, zcan_veh_fx_states* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_FX_STATES)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->fx = req ? 0 : zcan_read_u32(&r);
  p->master_nid = req || m->len < 8 ? 0 : zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x02.0x04] [0x02.0x05] Build a vehicle fx message. fx and sx share
 * the layout
 *
 * @param m
 * @param cmd
 * @param own_nid
 * @param mode
 * @param p
 */
static void fx_build(zcan_msg* m,
                     zcan_veh_cmd cmd,
                     uint16_t own_nid,
                     zcan_mode mode,
                     zcan_veh_fx const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, cmd, mode, own_nid);
  zcan_put_u16(m, p->nid);                      // DB1-2
  zcan_put_u16(m, p->nr);                       // DB3-4
  if (mode != Z_REQ) zcan_put_u16(m, p->value); // DB5-6
}
/**
 * @brief [0x02.0x04] [0x02.0x05] Parse a vehicle fx message
 *
 * @param m
 * @param cmd
 * @param p
 * @return true
 * @return false
 */
static bool fx_parse(zcan_msg const* m, zcan_veh_cmd cmd, zcan_veh_fx* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, cmd)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->nr = zcan_read_u16(&r);
  p->value = m->mode == Z_REQ ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x04] Build a vehicle fx message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_fx_build(zcan_msg* m,
                       uint16_t own_nid,
                       zcan_mode mode,
                       zcan_veh_fx const* p) {
  fx_build(m, ZCAN_VEH_FX, own_nid, mode, p);
}
/**
 * @brief [0x02.0x04] Parse a vehicle fx message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_fx_parse(zcan_msg const* m, zcan_veh_fx* p) {
  return fx_parse(m, ZCAN_VEH_FX, p);
}

/**
 * @brief [0x02.0x05] Build a vehicle sx message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_sx_build(zcan_msg* m,
                       uint16_t own_nid,
                       zcan_mode mode,
                       zcan_veh_fx const* p) {
  fx_build(m, ZCAN_VEH_SX, own_nid, mode, p);
}
/**
 * @brief [0x02.0x05] Parse a vehicle sx message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_sx_parse(zcan_msg const* m, zcan_veh_fx* p) {
  return fx_parse(m, ZCAN_VEH_SX, p);
}
/**
 * @brief [0x02.0x08] Build a vehicle fx mode message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_fx_mode_build(zcan_msg* m,
                            uint16_t own_nid,
                            zcan_mode mode,
                            zcan_veh_fx_mode const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_FX_MODE, mode, own_nid);
  zcan_put_u16(m, p->nid);                      // DB1-2
  zcan_put_u16(m, p->group);                    // DB3-4
  if (mode != Z_REQ) zcan_put_u32(m, p->modes); // DB5-8
}
/**
 * @brief [0x02.0x08] Parse a vehicle fx mode message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_fx_mode_parse(zcan_msg const* m, zcan_veh_fx_mode* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_FX_MODE)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->group = zcan_read_u16(&r);
  p->modes = m->mode == Z_REQ ? 0 : zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x0C] Build a vehicle vendor UID message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_vendor_uid_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_veh_vendor_uid const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_VENDOR_UID, mode, own_nid);
  zcan_put_u16(m, p->nid);    // DB1-2
  zcan_put_u16(m, p->vendor); // DB3-4
  zcan_put_u32(m, p->uid);    // DB5-8
}
/**
 * @brief [0x02.0x0C] Parse a vehicle vendor UID message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_vendor_uid_parse(zcan_msg const* m, zcan_veh_vendor_uid* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_VENDOR_UID)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->vendor = req ? 0 : zcan_read_u16(&r);
  p->uid = req ? 0 : zcan_read_u32(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x10] Build a vehicle active message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_active_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_active const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_ACTIVE, mode, own_nid);
  zcan_put_u16(m, p->nid);                     // DB1-2
  if (mode != Z_REQ) zcan_put_u16(m, p->mode); // DB3-4
}
/**
 * @brief [0x02.0x10] Parse a vehicle active message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_active_parse(zcan_msg const* m, zcan_veh_active* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_ACTIVE)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->nid = zcan_read_u16(&r);
  p->mode = m->mode == Z_REQ ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x11] Build a vehicle recall message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_recall_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_recall const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_RECALL, mode, own_nid);
  for (int i = 0; i < 4; i++) zcan_put_u16(m, p->nid[i]); // DB1-8
}
/**
 * @brief [0x02.0x11] Parse a vehicle recall message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_recall_parse(zcan_msg const* m, zcan_veh_recall* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_RECALL)) return false;
  zcan_reader r = zcan_reader_init(m);
  for (int i = 0; i < 4; i++) p->nid[i] = zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x12] Build a last control message for a vehicle
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_last_ctrl_build(zcan_msg* m,
                              uint16_t own_nid,
                              zcan_mode mode,
                              zcan_veh_last_ctrl const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_LAST_CTRL, mode, own_nid);
  zcan_put_u16(m, p->nid);  // DB1-2
  zcan_put_u16(m, p->type); // DB3-4
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->ctrl_nid); // DB5-6
  zcan_put_u16(m, p->seconds);  // DB7-8
}

/**
 * @brief [0x02.0x12] Parse a vehicle last control message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_last_ctrl_parse(zcan_msg const* m, zcan_veh_last_ctrl* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_LAST_CTRL)) return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u16(&r);
  p->ctrl_nid = req ? 0 : zcan_read_u16(&r);
  p->seconds = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
/**
 * @brief [0x02.0x14] Compute the vehicle delete check word (DB7-8): obj_nid XOR
 * ~nid
 *
 * @param obj_nid
 * @param nid
 * @return uint16_t
 */
static uint16_t delete_check(uint16_t obj_nid, uint16_t nid) {
  return (uint16_t)(obj_nid ^ (uint16_t)~nid);
}
/**
 * @brief [0x02.0x14] Build a vehicle delete message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_veh_delete_build(zcan_msg* m,
                           uint16_t own_nid,
                           zcan_mode mode,
                           zcan_veh_delete const* p) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_DELETE, mode, own_nid);
  zcan_put_u16(m, p->obj_nid); // DB1-2
  zcan_put_u16(m, p->nid);     // DB3-4
  zcan_put_u16(m, p->value);   // DB5-6
  if (mode == Z_CMD) zcan_put_u16(m, delete_check(p->obj_nid, p->nid));
}
/**
 * @brief [0x02.0x14] Parse a vehicle delete message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_veh_delete_parse(zcan_msg const* m, zcan_veh_delete* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_DELETE)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->obj_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->value = zcan_read_u16(&r);
  if (m->mode == Z_CMD && zcan_read_u16(&r) != delete_check(p->obj_nid, p->nid))
    return false;
  return r.ok;
}
/**
 * @brief [0x02.0x20] Build a vehicle state X message
 *
 * @param m
 * @param own_nid
 * @param nid
 */
void zcan_veh_state_x_build(zcan_msg* m, uint16_t own_nid, uint16_t nid) {
  zcan_msg_init(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_STATE_X, Z_REQ, own_nid);
  zcan_put_u16(m, nid); // DB1-2
}
/**
 * @brief [0x02.0x20] Parse a vehicle state X message
 *
 * @param m
 * @param nid
 * @return true
 * @return false
 */
bool zcan_veh_state_x_parse(zcan_msg const* m, uint16_t* nid) {
  if (!zcan_msg_is(m, ZCAN_GRP_VEHICLE, ZCAN_VEH_STATE_X) || m->mode != Z_REQ)
    return false;
  zcan_reader r = zcan_reader_init(m);
  *nid = zcan_read_u16(&r);
  return r.ok;
}
