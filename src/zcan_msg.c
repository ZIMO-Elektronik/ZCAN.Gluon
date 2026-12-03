/**
 * @file   zcan_msg.c
 * @brief  ZCAN message type, 29-bit ID packing, little-endian field access
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan_msg.h"

// Shifts, never casts or memcpy: correct on any host endianness and alignment

void zcan_set_u16(uint8_t* p, uint16_t v) {
  p[0] = (uint8_t)v;
  p[1] = (uint8_t)(v >> 8);
}

void zcan_set_u32(uint8_t* p, uint32_t v) {
  p[0] = (uint8_t)v;
  p[1] = (uint8_t)(v >> 8);
  p[2] = (uint8_t)(v >> 16);
  p[3] = (uint8_t)(v >> 24);
}

uint16_t zcan_get_u16(uint8_t const* p) { return (uint16_t)(p[0] | p[1] << 8); }

uint32_t zcan_get_u32(uint8_t const* p) {
  return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 |
         (uint32_t)p[3] << 24;
}

uint32_t zcan_id_pack(zcan_msg const* m) {
  return 1uL << 28 |                         // flag
         ((uint32_t)m->group & 0xFu) << 24 | // group
         ((uint32_t)m->cmd & 0x3Fu) << 18 |  // cmd
         ((uint32_t)m->mode & 0x3u) << 16 |  // mode
         m->nid;                             // nid
}

void zcan_id_unpack(zcan_msg* m, uint32_t id) {
  m->group = (zcan_group)(id >> 24 & 0xFu);
  m->cmd = (uint8_t)(id >> 18 & 0x3Fu);
  m->mode = (zcan_mode)(id >> 16 & 0x3u);
  m->nid = (uint16_t)id;
}

void zcan_msg_init(
  zcan_msg* m, zcan_group group, uint8_t cmd, zcan_mode mode, uint16_t nid) {
  zcan_msg const fresh = {group, cmd, mode, nid, 0, {0}};
  *m = fresh;
}

// An overflowing put is a bug in the build function: write nothing rather
// than a partial field, the per-command test then sees len and bytes differ

void zcan_put_u8(zcan_msg* m, uint8_t v) {
  if (m->len + sizeof v > sizeof m->data) return;
  m->data[m->len] = v;
  m->len += sizeof v;
}

void zcan_put_u16(zcan_msg* m, uint16_t v) {
  if (m->len + sizeof v > sizeof m->data) return;
  zcan_set_u16(m->data + m->len, v);
  m->len += sizeof v;
}

void zcan_put_u32(zcan_msg* m, uint32_t v) {
  if (m->len + sizeof v > sizeof m->data) return;
  zcan_set_u32(m->data + m->len, v);
  m->len += sizeof v;
}

zcan_reader zcan_reader_init(zcan_msg const* m) {
  zcan_reader const r = {m, 0, true};
  return r;
}

// Width via sizeof of the result type, like the puts

uint8_t zcan_read_u8(zcan_reader* r) {
  uint8_t v = 0;
  if (!r->ok || r->pos + sizeof v > r->m->len) {
    r->ok = false;
    return 0;
  }
  v = r->m->data[r->pos];
  r->pos += sizeof v;
  return v;
}

uint16_t zcan_read_u16(zcan_reader* r) {
  uint16_t v = 0;
  if (!r->ok || r->pos + sizeof v > r->m->len) {
    r->ok = false;
    return 0;
  }
  v = zcan_get_u16(r->m->data + r->pos);
  r->pos += sizeof v;
  return v;
}

uint32_t zcan_read_u32(zcan_reader* r) {
  uint32_t v = 0;
  if (!r->ok || r->pos + sizeof v > r->m->len) {
    r->ok = false;
    return 0;
  }
  v = zcan_get_u32(r->m->data + r->pos);
  r->pos += sizeof v;
  return v;
}
