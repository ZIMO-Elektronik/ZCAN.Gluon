/**
 * @file   main.c
 * @brief  Host test runner
 * @author Endre Sinka
 * @date   3.12.2026
 */

#include <stdio.h>
#include <string.h>
#include "zcan.h"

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

// Reader traces: full frame reads all fields, a short frame fails at the first
// field that does not fit and every read after it fails too
static void test_reader(void) {
  zcan_msg m = {ZCAN_GRP_NETWORK,
                0,
                Z_EVT,
                0,
                8,
                {0x78, 0x56, 0x34, 0x12, 0x00, 0x02, 0x03, 0x00}};
  zcan_reader r = zcan_reader_init(&m);
  CHECK(zcan_read_u32(&r) == 0x12345678u);
  CHECK(zcan_read_u16(&r) == 0x0200u);
  CHECK(zcan_read_u8(&r) == 0x03u);
  CHECK(zcan_read_u8(&r) == 0x00u);
  CHECK(r.ok && r.pos == 8);

  // Same bytes, len 5: data[5..7] are stale and must never be returned
  m.len = 5;
  r = zcan_reader_init(&m);
  CHECK(zcan_read_u32(&r) == 0x12345678u);
  CHECK(zcan_read_u16(&r) == 0);
  CHECK(!r.ok && r.pos == 4);
  CHECK(zcan_read_u8(&r) == 0); // would fit, but ok is already false
  CHECK(!r.ok && r.pos == 4);
}

// Ping [0x0A.0x00] against bytes worked out by hand from spec 4.41
static void test_net_ping(void) {
  zcan_msg m;
  zcan_net_ping_evt const evt = {0x12345678u, 0x0200u, 0x0003u};
  zcan_net_ping_evt_build(&m, 0xD123u, Z_EVT, &evt);
  uint8_t const wire[8] = {0x78, 0x56, 0x34, 0x12, 0x00, 0x02, 0x03, 0x00};
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == ZCAN_NET_PING &&
        m.mode == Z_EVT && m.nid == 0xD123u);
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  zcan_net_ping_evt e = {0, 0, 0};
  CHECK(zcan_net_ping_evt_parse(&m, &e));
  CHECK(e.master_uid == 0x12345678u && e.type == 0x0200u &&
        e.session == 0x0003u);

  m.len = 7; // one byte short
  CHECK(!zcan_net_ping_evt_parse(&m, &e));
  m.len = 8;
  m.mode = Z_REQ; // REQ has a different layout
  CHECK(!zcan_net_ping_evt_parse(&m, &e));
  m.mode = Z_CMD; // CMD does not exist for ping
  CHECK(!zcan_net_ping_evt_parse(&m, &e));

  // Ping answer as StEin sends it (stmF4canl.c CANL_Network): own UID,
  // device type, module number, mode ACK
  zcan_net_ping_evt const ack = {0xCAFE0102u, 0x0011u, 0x0005u};
  zcan_net_ping_evt_build(&m, 0xD005u, Z_ACK, &ack);
  uint8_t const ack_wire[8] = {0x02, 0x01, 0xFE, 0xCA, 0x11, 0x00, 0x05, 0x00};
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == ZCAN_NET_PING &&
        m.mode == Z_ACK && m.nid == 0xD005u);
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, ack_wire, sizeof ack_wire) == 0);
  e = (zcan_net_ping_evt){0, 0, 0};
  CHECK(zcan_net_ping_evt_parse(&m, &e));
  CHECK(e.master_uid == 0xCAFE0102u && e.type == 0x0011u &&
        e.session == 0x0005u);

  zcan_net_ping_req const req = {0xC0C2u};
  zcan_net_ping_req_build(&m, 0xD123u, &req);
  CHECK(m.mode == Z_REQ && m.nid == 0xD123u && m.len == 2 &&
        m.data[0] == 0xC2 && m.data[1] == 0xC0);
  zcan_net_ping_req q = {0};
  CHECK(zcan_net_ping_req_parse(&m, &q) && q.nid == 0xC0C2u);
  CHECK(!zcan_net_ping_evt_parse(&m, &e)); // REQ is not an EVT
}

// Reply puts the rejected frame's group into DB3 and cmd into DB4
static void test_net_interface_error_reply(void) {
  zcan_msg rejected;
  zcan_msg_init(&rejected, ZCAN_GRP_ACCESSORY, 0x06u, Z_CMD, 0xC0C2u);
  zcan_msg m;
  zcan_net_interface_error_reply(&m, 0xD123u, &rejected, 0x12345678u);
  uint8_t const wire[8] = {0x23, 0xD1, 0x01, 0x06, 0x78, 0x56, 0x34, 0x12};
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == ZCAN_NET_INTERFACE_ERROR &&
        m.mode == Z_ACK && m.nid == 0xD123u);
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  zcan_net_interface_error e = {0, 0, 0, 0};
  CHECK(zcan_net_interface_error_parse(&m, &e));
  CHECK(e.nid == 0xD123u && e.group == 0x01u && e.cmd == 0x06u &&
        e.value == 0x12345678u);
  m.len = 7;
  CHECK(!zcan_net_interface_error_parse(&m, &e));
}

// System group [0x00] against bytes worked out by hand from spec 4.41
static void test_sys_state(void) {
  zcan_msg m;
  zcan_sys_state const cmd = {0xD123u, 0x81u, ZCAN_SYS_POWER_OFF};
  zcan_sys_state_build(&m, 0xC0C2u, Z_CMD, &cmd);
  uint8_t const wire[4] = {0x23, 0xD1, 0x81, 0x04};
  CHECK(m.group == ZCAN_GRP_SYSTEM && m.cmd == ZCAN_SYS_STATE &&
        m.mode == Z_CMD && m.nid == 0xC0C2u);
  CHECK(m.len == 4 && memcmp(m.data, wire, sizeof wire) == 0);

  zcan_sys_state s = {0, 0, 0};
  CHECK(zcan_sys_state_parse(&m, &s));
  CHECK(s.nid == 0xD123u && s.pin == 0x81u && s.mode == ZCAN_SYS_POWER_OFF);
  m.len = 3; // CMD without mode byte
  CHECK(!zcan_sys_state_parse(&m, &s));

  // REQ has no mode byte: DLC 3, and parse must not read the stale DB4
  zcan_sys_state_build(&m, 0xC0C2u, Z_REQ, &cmd);
  CHECK(m.mode == Z_REQ && m.len == 3 && memcmp(m.data, wire, 3) == 0);
  m.data[3] = 0x04u;
  CHECK(zcan_sys_state_parse(&m, &s) && s.pin == 0x81u && s.mode == 0);

  m.cmd = ZCAN_SYS_RESET;
  CHECK(!zcan_sys_state_parse(&m, &s));
}

static void test_sys_reset(void) {
  zcan_msg m;
  zcan_sys_reset const rst = {0xD123u, ZCAN_SYS_RESET_STEIN};
  zcan_sys_reset_build(&m, 0xD123u, Z_ACK, &rst);
  uint8_t const wire[4] = {0x23, 0xD1, 0x00, 0x09};
  CHECK(m.group == ZCAN_GRP_SYSTEM && m.cmd == ZCAN_SYS_RESET &&
        m.mode == Z_ACK && m.nid == 0xD123u);
  CHECK(m.len == 4 && memcmp(m.data, wire, sizeof wire) == 0);

  zcan_sys_reset r = {0, 0};
  CHECK(zcan_sys_reset_parse(&m, &r));
  CHECK(r.nid == 0xD123u && r.code == ZCAN_SYS_RESET_STEIN);
  m.len = 3;
  CHECK(!zcan_sys_reset_parse(&m, &r));
}

static void test_sys_error(void) {
  zcan_msg m;
  zcan_sys_error const err = {0xD123u, 0x0102u, 0x0304u};
  zcan_sys_error_build(&m, 0xD123u, Z_EVT, &err);
  uint8_t const wire[6] = {0x23, 0xD1, 0x02, 0x01, 0x04, 0x03};
  CHECK(m.group == ZCAN_GRP_SYSTEM && m.cmd == ZCAN_SYS_ERROR &&
        m.mode == Z_EVT && m.nid == 0xD123u);
  CHECK(m.len == 6 && memcmp(m.data, wire, sizeof wire) == 0);

  zcan_sys_error e = {0, 0, 0};
  CHECK(zcan_sys_error_parse(&m, &e));
  CHECK(e.nid == 0xD123u && e.pin == 0x0102u && e.code == 0x0304u);
  m.len = 5;
  CHECK(!zcan_sys_error_parse(&m, &e));
  m.len = 6;
  m.group = ZCAN_GRP_NETWORK;
  CHECK(!zcan_sys_error_parse(&m, &e));
}

// CMD asks with DLC 2, EVT answers with DLC 3, plus extra bytes allowed
static void test_sys_power_source(void) {
  zcan_msg m;
  zcan_sys_power_source const src = {0xC0C2u, ZCAN_SYS_SOURCE_LOW_BATTERY};
  zcan_sys_power_source_build(&m, 0xD123u, Z_CMD, &src);
  CHECK(m.cmd == ZCAN_SYS_POWER_SOURCE && m.mode == Z_CMD &&
        m.nid == 0xD123u && m.len == 2 && m.data[0] == 0xC2 &&
        m.data[1] == 0xC0);
  zcan_sys_power_source p = {0, 0xFFu};
  CHECK(zcan_sys_power_source_parse(&m, &p) && p.nid == 0xC0C2u && p.mode == 0);

  zcan_sys_power_source_build(&m, 0xC0C2u, Z_EVT, &src);
  uint8_t const wire[3] = {0xC2, 0xC0, 0x31};
  CHECK(m.nid == 0xC0C2u);
  CHECK(m.len == 3 && memcmp(m.data, wire, sizeof wire) == 0);
  m.len = 5; // extra bytes in an EVT are allowed and ignored
  CHECK(zcan_sys_power_source_parse(&m, &p) &&
        p.mode == ZCAN_SYS_SOURCE_LOW_BATTERY);
  m.len = 2;
  CHECK(!zcan_sys_power_source_parse(&m, &p));
}

static void test_sys_tse_error(void) {
  zcan_msg m;
  zcan_sys_tse_error const err = {0xD123u, 0x05u, 0x81u};
  zcan_sys_tse_error_build(&m, 0xD123u, Z_EVT, &err);
  uint8_t const wire[4] = {0x23, 0xD1, 0x05, 0x81};
  CHECK(m.cmd == ZCAN_SYS_TSE_ERROR && m.mode == Z_EVT && m.nid == 0xD123u);
  CHECK(m.len == 4 && memcmp(m.data, wire, sizeof wire) == 0);

  zcan_sys_tse_error e = {0, 0, 0};
  CHECK(zcan_sys_tse_error_parse(&m, &e));
  CHECK(e.nid == 0xD123u && e.code == 0x05u && e.pin == 0x81u);
  m.len = 3;
  CHECK(!zcan_sys_tse_error_parse(&m, &e));
}

int main(void) {
  test_pack_mixed_widths();
  test_id_pack();
  test_id_unpack();
  test_put();
  test_put_overflow();
  test_reader();
  test_net_ping();
  test_net_interface_error_reply();
  test_sys_state();
  test_sys_reset();
  test_sys_error();
  test_sys_power_source();
  test_sys_tse_error();
  return fails != 0;
}
