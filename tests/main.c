/**
 * @file   main.c
 * @brief  Host test runner
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include <stdio.h>
#include <string.h>
#include "zcan/zcan.h"

static int fails;

// Not assert(): must still fail in builds with NDEBUG
#define CHECK(x)                                                               \
  ((x)                                                                         \
     ? (void)0                                                                 \
     : (void)(fails++, printf("%s:%d: CHECK(%s)\n", __FILE__, __LINE__, #x)))

// Compare against literal wire bytes, not a pack/unpack roundtrip: a
// symmetric endianness mistake survives a roundtrip. All bytes distinct so
// any swap shows; the u32 at offset 2 is unaligned on purpose.
static void test_pack_mixed_widths(void) {
  uint8_t data[8] = {0};
  zcan_set_u16(data + 0, 0x1122u);
  zcan_set_u32(data + 2, 0x33445566u);
  data[6] = 0x77u;
  data[7] = 0x88u;

  uint8_t const wire[8] = {0x22, 0x11, 0x66, 0x55, 0x44, 0x33, 0x77, 0x88};
  CHECK(memcmp(data, wire, sizeof wire) == 0);

  CHECK(zcan_get_u16(wire + 0) == 0x1122u);
  CHECK(zcan_get_u32(wire + 2) == 0x33445566u);
}

// Expected IDs worked out by hand from the spec bit layout
static void test_id_pack(void) {
  zcan_msg m = {ZCAN_GRP_NETWORK, 0x06u, Z_CMD, 0xC0C2u, 0, {0}};
  CHECK(zcan_id_pack(&m) == 0x1A19C0C2u);

  // All fields at max: catches a wrong shift or width at every boundary
  zcan_msg max = {ZCAN_GRP_FILE_TRANSFER, 0x3Fu, Z_ACK, 0xFFFFu, 0, {0}};
  CHECK(zcan_id_pack(&max) == 0x1FFFFFFFu);

  // Oversized cmd must not spill into group (0x7F << 18 would set bit 24)
  zcan_msg big = {ZCAN_GRP_NETWORK, 0x7Fu, Z_REQ, 0, 0, {0}};
  CHECK(zcan_id_pack(&big) == 0x1AFC0000u);
}

static void test_id_unpack(void) {
  zcan_msg m = {ZCAN_GRP_SYSTEM, 0, Z_REQ, 0, 0, {0}};
  zcan_id_unpack(&m, 0x1A19C0C2u);
  CHECK(m.group == ZCAN_GRP_NETWORK);
  CHECK(m.cmd == 0x06u);
  CHECK(m.mode == Z_CMD);
  CHECK(m.nid == 0xC0C2u);

  zcan_id_unpack(&m, 0x1FFFFFFFu);
  CHECK(m.group == ZCAN_GRP_FILE_TRANSFER);
  CHECK(m.cmd == 0x3Fu);
  CHECK(m.mode == Z_ACK);
  CHECK(m.nid == 0xFFFFu);
}

// Same wire bytes as test_pack_mixed_widths, but built by appending: len
// must come out as the number of bytes written
static void test_put(void) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_NETWORK, 0x06u, Z_CMD, 0xC0C2u);
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == 0x06u && m.mode == Z_CMD &&
        m.nid == 0xC0C2u && m.len == 0);

  zcan_put_u16(&m, 0x1122u);
  zcan_put_u32(&m, 0x33445566u);
  zcan_put_u8(&m, 0x77u);
  zcan_put_u8(&m, 0x88u);

  uint8_t const wire[8] = {0x22, 0x11, 0x66, 0x55, 0x44, 0x33, 0x77, 0x88};
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  // Full: further puts change nothing
  zcan_put_u8(&m, 0xEEu);
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  // Re-init clears a reused message
  zcan_msg_init(&m, ZCAN_GRP_SYSTEM, 0, Z_REQ, 0);
  uint8_t const zero[8] = {0};
  CHECK(m.len == 0);
  CHECK(memcmp(m.data, zero, sizeof zero) == 0);
}

// A field that does not fit is dropped whole, never written partially
static void test_put_overflow(void) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_SYSTEM, 0, Z_REQ, 0);
  zcan_put_u32(&m, 0x11111111u);
  zcan_put_u8(&m, 0x22u); // len 5
  zcan_put_u32(&m, 0x33333333u);
  CHECK(m.len == 5);
  CHECK(m.data[5] == 0 && m.data[6] == 0 && m.data[7] == 0);

  zcan_put_u16(&m, 0x4444u); // len 7
  zcan_put_u16(&m, 0x5555u);
  CHECK(m.len == 7);
  CHECK(m.data[7] == 0);
}

int main(void) {
  test_pack_mixed_widths();
  test_id_pack();
  test_id_unpack();
  test_put();
  test_put_overflow();
  return fails != 0;
}
