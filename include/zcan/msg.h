/**
 * @file   zcan/msg.h
 * @brief  ZCAN message type, 29-bit ID packing, little-endian field access
 * @author Endre Sinka
 * @date   3.12.2026
 */

#pragma once

#include <stdint.h>

/** Write v little-endian to p[0..1], independent of host byte order */
void zcan_set_u16(uint8_t* p, uint16_t v);

/** Write v little-endian to p[0..3], independent of host byte order */
void zcan_set_u32(uint8_t* p, uint32_t v);

/** Read little-endian p[0..1] */
uint16_t zcan_get_u16(uint8_t const* p);

/** Read little-endian p[0..3] */
uint32_t zcan_get_u32(uint8_t const* p);
