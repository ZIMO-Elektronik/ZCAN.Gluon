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
  ((x) ? (void)0                                                               \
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

int main(void) {
  test_pack_mixed_widths();
  return fails != 0;
}
