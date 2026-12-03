/**
 * @file   msg.c
 * @brief  ZCAN message type, 29-bit ID packing, little-endian field access
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include "zcan/msg.h"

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
