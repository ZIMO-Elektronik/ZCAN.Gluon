/**
 * @file   zcan_train.c
 * @brief  Group 0x05 Train Control: trains (multiple units) of vehicle and
 *         function decoders, their parts and their owner
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_train.h"

/**
 * @brief [0x05.0x01] Build a train part list message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_part_list_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_list const* p) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_LIST, mode, own_nid);
  zcan_put_u16(m, p->train_nid); // DB1-2
  if (mode == Z_REQ) {
    zcan_put_u8(m, p->idx); // DB3
    return;
  }
  zcan_put_u16(m, p->nid);       // DB3-4
  zcan_put_u16(m, p->owner_nid); // DB5-6
  zcan_put_u8(m, p->flags);      // DB7
  zcan_put_u8(m, p->idx);        // DB8
}

/**
 * @brief [0x05.0x01] Parse a train part list message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_part_list_parse(zcan_msg const* m, zcan_train_part_list* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_LIST))
    return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->train_nid = zcan_read_u16(&r);
  p->nid = req ? 0 : zcan_read_u16(&r);
  p->owner_nid = req ? 0 : zcan_read_u16(&r);
  p->flags = req ? 0 : zcan_read_u8(&r);
  p->idx = zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x05.0x02] Build a train part find message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_part_find_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_find const* p) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_FIND, mode, own_nid);
  zcan_put_u16(m, p->nid); // DB1-2
  if (mode == Z_REQ) return;
  zcan_put_u16(m, p->train_nid); // DB3-4
  zcan_put_u16(m, p->owner_nid); // DB5-6
  zcan_put_u8(m, p->owner_num);  // DB7
  zcan_put_u8(m, (uint8_t)(((p->speed & 0x7Fu) << 1) | (p->dir_inv ? 1u : 0u)));
}
/**
 * @brief [0x05.0x02] Parse a train part find message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_part_find_parse(zcan_msg const* m, zcan_train_part_find* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_FIND))
    return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->nid = zcan_read_u16(&r);
  p->train_nid = req ? 0 : zcan_read_u16(&r);
  p->owner_nid = req ? 0 : zcan_read_u16(&r);
  p->owner_num = req ? 0 : zcan_read_u8(&r);
  uint8_t const db8 = req ? 0 : zcan_read_u8(&r);
  p->dir_inv = (db8 & 1u) != 0;
  p->speed = (uint8_t)(db8 >> 1);
  return r.ok;
}

/**
 * @brief [0x05.0x03] Build a train owner set message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_owner_set_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_owner const* p) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_OWNER_SET, mode, own_nid);
  zcan_put_u16(m, p->train_nid); // DB1-2
  zcan_put_u16(m, p->owner_nid); // DB3-4
  zcan_put_u16(m, p->owner_num); // DB5-6
  zcan_put_u16(m, p->flag);      // DB7-8
}

/**
 * @brief [0x05.0x03] Parse a train owner set message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_owner_set_parse(zcan_msg const* m, zcan_train_owner* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_OWNER_SET))
    return false;
  zcan_reader r = zcan_reader_init(m);
  p->train_nid = zcan_read_u16(&r);
  p->owner_nid = zcan_read_u16(&r);
  p->owner_num = zcan_read_u16(&r);
  p->flag = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x05.0x04] Build a train owner delete message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param owner_nid
 */
void zcan_train_owner_del_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                uint16_t owner_nid) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_OWNER_DEL, mode, own_nid);
  zcan_put_u16(m, owner_nid); // DB1-2
}

/**
 * @brief [0x05.0x04] Parse a train owner delete message
 *
 * @param m
 * @param owner_nid
 * @return true
 * @return false
 */
bool zcan_train_owner_del_parse(zcan_msg const* m, uint16_t* owner_nid) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_OWNER_DEL))
    return false;
  zcan_reader r = zcan_reader_init(m);
  *owner_nid = zcan_read_u16(&r);
  return r.ok;
}

/**
 * @brief [0x05.0x08] [0x05.0x0F] Build a train part message. part_set and
 * part_del share the layout
 *
 * @param m
 * @param cmd
 * @param own_nid
 * @param mode
 * @param p
 */
static void part_build(zcan_msg* m,
                       zcan_train_cmd cmd,
                       uint16_t own_nid,
                       zcan_mode mode,
                       zcan_train_part const* p) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, cmd, mode, own_nid);
  zcan_put_u16(m, p->train_nid); // DB1-2
  zcan_put_u16(m, p->nid);       // DB3-4
  zcan_put_u16(m, p->owner_nid); // DB5-6
  zcan_put_u8(m, p->owner_num);  // DB7
  zcan_put_u8(m, p->state);      // DB8
}

/**
 * @brief [0x05.0x08] [0x05.0x0F] Parse a train part message
 *
 * @param m
 * @param cmd
 * @param p
 * @return true
 * @return false
 */
static bool
part_parse(zcan_msg const* m, zcan_train_cmd cmd, zcan_train_part* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, cmd)) return false;
  zcan_reader r = zcan_reader_init(m);
  p->train_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->owner_nid = zcan_read_u16(&r);
  p->owner_num = zcan_read_u8(&r);
  p->state = zcan_read_u8(&r);
  return r.ok;
}
/**
 * @brief [0x05.0x08] Build a train part set message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_part_set_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_train_part const* p) {
  part_build(m, ZCAN_TRAIN_PART_SET, own_nid, mode, p);
}
/**
 * @brief [0x05.0x08] Parse a train part set message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_part_set_parse(zcan_msg const* m, zcan_train_part* p) {
  return part_parse(m, ZCAN_TRAIN_PART_SET, p);
}
/**
 * @brief [0x05.0x0F] Build a train part delete message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_part_del_build(zcan_msg* m,
                               uint16_t own_nid,
                               zcan_mode mode,
                               zcan_train_part const* p) {
  part_build(m, ZCAN_TRAIN_PART_DEL, own_nid, mode, p);
}
/**
 * @brief [0x05.0x0F] Parse a train part delete message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_part_del_parse(zcan_msg const* m, zcan_train_part* p) {
  return part_parse(m, ZCAN_TRAIN_PART_DEL, p);
}
/**
 * @brief [0x05.0x09] Build a train part data message
 *
 * @param m
 * @param own_nid
 * @param mode
 * @param p
 */
void zcan_train_part_data_build(zcan_msg* m,
                                uint16_t own_nid,
                                zcan_mode mode,
                                zcan_train_part_data const* p) {
  zcan_msg_init(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_DATA, mode, own_nid);
  zcan_put_u16(m, p->train_nid); // DB1-2
  zcan_put_u16(m, p->nid);       // DB3-4
  zcan_put_u8(m, p->type);       // DB5
  if (mode == Z_REQ) {
    zcan_put_u8(m, 0); // DB6, 0 in a request
    return;
  }
  zcan_put_u8(m, p->owner_num); // DB6
  zcan_put_u16(m, p->value);    // DB7-8
}

/**
 * @brief [0x05.0x09] Parse a train part data message
 *
 * @param m
 * @param p
 * @return true
 * @return false
 */
bool zcan_train_part_data_parse(zcan_msg const* m, zcan_train_part_data* p) {
  if (!zcan_msg_is(m, ZCAN_GRP_TRAIN_CONTROL, ZCAN_TRAIN_PART_DATA))
    return false;
  zcan_reader r = zcan_reader_init(m);
  bool const req = m->mode == Z_REQ;
  p->train_nid = zcan_read_u16(&r);
  p->nid = zcan_read_u16(&r);
  p->type = zcan_read_u8(&r);
  uint8_t const db6 = zcan_read_u8(&r);
  p->owner_num = req ? 0 : db6;
  p->value = req ? 0 : zcan_read_u16(&r);
  return r.ok;
}
