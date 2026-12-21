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

static void test_msg_is(void) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE, Z_CMD, 0xC0C2u);
  CHECK(zcan_msg_is(&m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_MODE));
  CHECK(!zcan_msg_is(&m, ZCAN_GRP_ACCESSORY, ZCAN_ACC_STATE));
  CHECK(!zcan_msg_is(&m, ZCAN_GRP_VEHICLE, ZCAN_VEH_MODE)); // same cmd 0x01

  // File transfer: cmd and mode hold the counter, so no value may match
  zcan_id_unpack(&m, 0x1F040000u);
  CHECK(m.group == ZCAN_GRP_FILE_TRANSFER && m.cmd == 0x01u);
  CHECK(!zcan_msg_is(&m, ZCAN_GRP_FILE_TRANSFER, 0x01u));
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

  // Ping answer: own UID, device type, module number, mode ACK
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
  m.mode = Z_CMD;                          // CMD form of the request
  q.nid = 0;
  CHECK(zcan_net_ping_req_parse(&m, &q) && q.nid == 0xC0C2u);

  // DLC 0 form: all fields 0
  zcan_msg_init(&m, ZCAN_GRP_NETWORK, ZCAN_NET_PING, Z_EVT, 0xC201u);
  e = (zcan_net_ping_evt){1, 1, 1};
  CHECK(zcan_net_ping_evt_parse(&m, &e));
  CHECK(e.master_uid == 0 && e.type == 0 && e.session == 0);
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

  // In place: the received frame becomes the answer
  zcan_msg_init(&m, ZCAN_GRP_ACCESSORY, 0x06u, Z_CMD, 0xC0C2u);
  zcan_net_interface_error_reply(&m, 0xD123u, &m, 0x12345678u);
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  m.mode = Z_EVT; // EVT carries the same layout
  CHECK(zcan_net_interface_error_parse(&m, &e));
  m.mode = Z_CMD;
  CHECK(!zcan_net_interface_error_parse(&m, &e));

  // A DLC 4 frame (NId, counter) on this cmd is not an interface error
  zcan_msg_init(&m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR, Z_ACK, 0xC000u);
  zcan_put_u16(&m, 0xC301u);
  zcan_put_u16(&m, 0x0007u);
  CHECK(!zcan_net_interface_error_parse(&m, &e));
  CHECK(!zcan_net_interface_error_cmd_first_parse(&m, &e));
}

// DB3 cmd, DB4 group; Z_EVT build
static void test_net_interface_error_cmd_first(void) {
  zcan_net_interface_error const err = {0xD005u, 0x01u, 0x05u, 0x0000FFFFu};
  zcan_msg m;
  zcan_net_interface_error_cmd_first_build(&m, 0xD005u, Z_ACK, &err);
  uint8_t const wire[8] = {0x05, 0xD0, 0x05, 0x01, 0xFF, 0xFF, 0x00, 0x00};
  CHECK(m.mode == Z_ACK && m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  zcan_net_interface_error e = {0, 0, 0, 0};
  CHECK(zcan_net_interface_error_cmd_first_parse(&m, &e));
  CHECK(e.nid == 0xD005u && e.group == 0x01u && e.cmd == 0x05u &&
        e.value == 0x0000FFFFu);
  CHECK(zcan_net_interface_error_parse(&m, &e)); // same bytes, other order
  CHECK(e.group == 0x05u && e.cmd == 0x01u);

  zcan_net_interface_error_build(&m, 0xC301u, Z_EVT, &err);
  CHECK(m.mode == Z_EVT && m.data[2] == 0x01u && m.data[3] == 0x05u);
  CHECK(zcan_net_interface_error_parse(&m, &e) && e.group == 0x01u);
}

static void test_net_test(void) {
  zcan_msg m;
  zcan_net_test const cmd = {0xC0C2u, 0x0304u, 0x08070605u};
  zcan_net_test_build(&m, 0xC301u, Z_CMD, &cmd);
  uint8_t const wire[8] = {0xC2, 0xC0, 0x04, 0x03, 0x05, 0x06, 0x07, 0x08};
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == ZCAN_NET_TEST &&
        m.mode == Z_CMD && m.nid == 0xC301u);
  CHECK(m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);

  zcan_net_test t = {0, 0, 0};
  CHECK(zcan_net_test_parse(&m, &t));
  CHECK(t.nid == 0xC0C2u && t.counter == 0x0304u && t.timestamp == 0x08070605u);

  zcan_net_test const ack = {0xC301u, 0x0304u, 0x08070605u};
  zcan_net_test_build(&m, 0xC0C2u, Z_ACK, &ack);
  t = (zcan_net_test){0, 0, 0};
  CHECK(zcan_net_test_parse(&m, &t) && t.nid == 0xC301u && m.mode == Z_ACK);

  m.len = 7;
  CHECK(!zcan_net_test_parse(&m, &t));
  m.len = 8;
  m.mode = Z_REQ;
  CHECK(!zcan_net_test_parse(&m, &t));
  m.mode = Z_EVT;
  CHECK(!zcan_net_test_parse(&m, &t));

  // Short answer: [0x0A.0x0F] Z_ACK, DLC 4, no timestamp
  zcan_msg_init(&m, ZCAN_GRP_NETWORK, ZCAN_NET_INTERFACE_ERROR, Z_ACK, 0xC000u);
  zcan_put_u16(&m, 0xC301u);
  zcan_put_u16(&m, 0x0007u);
  t = (zcan_net_test){0, 0, 1};
  CHECK(zcan_net_test_parse(&m, &t));
  CHECK(t.nid == 0xC301u && t.counter == 0x0007u && t.timestamp == 0);
  m.mode = Z_EVT;
  CHECK(!zcan_net_test_parse(&m, &t));
  m.mode = Z_ACK;
  zcan_put_u32(&m, 0u); // DLC 8 on 0x0F is an interface error
  CHECK(!zcan_net_test_parse(&m, &t));
}

static void test_net_option(void) {
  zcan_msg m;
  zcan_net_option_req const req = {0xC000u, ZCAN_NET_OPTION_APP_CODE};
  zcan_net_option_req_build(&m, 0xC201u, &req);
  uint8_t const req_wire[4] = {0x00, 0xC0, 0x01, 0x00};
  CHECK(m.group == ZCAN_GRP_NETWORK && m.cmd == ZCAN_NET_OPTION &&
        m.mode == Z_REQ && m.nid == 0xC201u);
  CHECK(m.len == 4);
  CHECK(memcmp(m.data, req_wire, sizeof req_wire) == 0);
  zcan_net_option_req q = {0, 0};
  CHECK(zcan_net_option_req_parse(&m, &q));
  CHECK(q.nid == 0xC000u && q.type == ZCAN_NET_OPTION_APP_CODE);
  zcan_net_option o = {0, 0, 0};
  CHECK(!zcan_net_option_parse(&m, &o)); // REQ is not a CMD
  m.len = 3;
  CHECK(!zcan_net_option_req_parse(&m, &q));

  zcan_net_option const cmd = {0xC000u, ZCAN_NET_OPTION_BASE, 0x04030201u};
  zcan_net_option_build(&m, 0xC201u, Z_CMD, &cmd);
  uint8_t const wire[8] = {0x00, 0xC0, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04};
  CHECK(m.mode == Z_CMD && m.len == 8);
  CHECK(memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_net_option_parse(&m, &o));
  CHECK(o.nid == 0xC000u && o.type == ZCAN_NET_OPTION_BASE &&
        o.value == 0x04030201u);
  CHECK(!zcan_net_option_req_parse(&m, &q)); // CMD is not a REQ

  m.len = 6; // DLC 6 form: value u16 in DB5-6
  CHECK(zcan_net_option_parse(&m, &o) && o.value == 0x0201u);
  m.len = 5;
  CHECK(!zcan_net_option_parse(&m, &o));
  m.len = 8;
  m.mode = Z_EVT;
  CHECK(!zcan_net_option_parse(&m, &o));
}

// System group [0x00] against bytes worked out by hand from spec 4.41
static void test_sys_state(void) {
  zcan_msg m;
  zcan_sys_state const cmd = {0xD123u, 0x81u, ZCAN_SYS_POWER_OFF};
  zcan_sys_state_build(&m, 0xC0C2u, Z_CMD, &cmd);
  uint8_t const wire[4] = {0x23, 0xD1, 0x81, 0x0D};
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
  m.data[3] = 0x0Du;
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
  CHECK(m.cmd == ZCAN_SYS_POWER_SOURCE && m.mode == Z_CMD && m.nid == 0xD123u &&
        m.len == 2 && m.data[0] == 0xC2 && m.data[1] == 0xC0);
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

// Accessory group [0x01]. Wire bytes from real logs where one exists:
// MX10 log (ZIMO_1 - CanBus_LogFile.txt) and StEin log (STEINCAN-2.LOG)
static void test_acc_state(void) {
  zcan_msg m;
  zcan_acc_state const st = {0xD123u, ZCAN_ACC_STATE_NO_DCC, 0xC0C2u, 0xFFFFu};
  zcan_acc_state_build(&m, 0xC0C2u, Z_ACK, &st);
  uint8_t const wire[8] = {0x23, 0xD1, 0x04, 0x00, 0xC2, 0xC0, 0xFF, 0xFF};
  CHECK(m.group == ZCAN_GRP_ACCESSORY && m.cmd == ZCAN_ACC_STATE &&
        m.mode == Z_ACK && m.nid == 0xC0C2u);
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_state s = {0, 0, 0, 0};
  CHECK(zcan_acc_state_parse(&m, &s));
  CHECK(s.nid == 0xD123u && s.state == ZCAN_ACC_STATE_NO_DCC &&
        s.ctrl_nid == 0xC0C2u && s.ctrl_tick == 0xFFFFu);
  m.len = 7;
  CHECK(!zcan_acc_state_parse(&m, &s));

  zcan_acc_state_build(&m, 0xC0C2u, Z_REQ, &st);
  CHECK(m.len == 2 && zcan_acc_state_parse(&m, &s) && s.nid == 0xD123u &&
        s.state == 0 && s.ctrl_tick == 0);
}

// Short and long form share cmd 0x01: each parse must refuse the other
static void test_acc_mode(void) {
  zcan_msg m;
  // StEin EVT: D005 2 1 01  05 D0 20 00 0B 00 03 00
  zcan_acc_mode_long const lf = {0xD005u, 0x20u, 0x00u, 0x000Bu, 0x0003u};
  zcan_acc_mode_long_build(&m, 0xD005u, Z_EVT, &lf);
  uint8_t const wire[8] = {0x05, 0xD0, 0x20, 0x00, 0x0B, 0x00, 0x03, 0x00};
  CHECK(m.cmd == ZCAN_ACC_MODE && m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_mode_long l = {0, 0, 0, 0, 0};
  CHECK(zcan_acc_mode_long_parse(&m, &l));
  CHECK(l.nid == 0xD005u && l.type == 0x20u && l.pin == 0 &&
        l.mode1 == 0x000Bu && l.mode2 == 0x0003u);
  zcan_acc_mode s = {0, 0};
  CHECK(!zcan_acc_mode_parse(&m, &s));
  m.len = 6; // reply without Mode2
  CHECK(zcan_acc_mode_long_parse(&m, &l) && l.mode1 == 0x000Bu && l.mode2 == 0);

  zcan_acc_mode_long_build(&m, 0xC0C2u, Z_REQ, &lf);
  CHECK(m.len == 4 && zcan_acc_mode_long_parse(&m, &l) && l.pin == 0 &&
        l.mode1 == 0);
  m.len = 3; // REQ without pin
  m.data[3] = 0x07u;
  CHECK(zcan_acc_mode_long_parse(&m, &l) && l.type == 0x20u && l.pin == 0);

  zcan_acc_mode const sf = {0x3001u, 2};
  zcan_acc_mode_build(&m, 0xC0C2u, Z_CMD, &sf);
  uint8_t const swire[4] = {0x01, 0x30, 0x02, 0x00};
  CHECK(m.len == 4 && memcmp(m.data, swire, sizeof swire) == 0);
  CHECK(zcan_acc_mode_parse(&m, &s) && s.nid == 0x3001u && s.mode == 2);
  CHECK(!zcan_acc_mode_long_parse(&m, &l));
  zcan_acc_mode_build(&m, 0xC0C2u, Z_REQ, &sf);
  CHECK(m.len == 2 && zcan_acc_mode_parse(&m, &s) && s.mode == 0);
  CHECK(!zcan_acc_mode_long_parse(&m, &l));
}

static void test_acc_port(void) {
  zcan_msg m;
  zcan_acc_port const pt = {0xD123u, 0x0100u, 0x12345678u};
  zcan_acc_port_build(&m, 0xD123u, Z_ACK, &pt);
  uint8_t const wire[8] = {0x23, 0xD1, 0x00, 0x01, 0x78, 0x56, 0x34, 0x12};
  CHECK(m.cmd == ZCAN_ACC_PORT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_port p = {0, 0, 0};
  CHECK(zcan_acc_port_parse(&m, &p) && p.nid == 0xD123u && p.type == 0x0100u &&
        p.states == 0x12345678u);
  zcan_acc_port_build(&m, 0xC0C2u, Z_REQ, &pt);
  CHECK(m.len == 4 && zcan_acc_port_parse(&m, &p) && p.states == 0);
  // StEin key states: unsolicited Z_EVT (stmF4canl.c CANL_SendKeysInfo)
  zcan_acc_port const keys = {0xD123u, 0x0002u, 0x0000A501u};
  zcan_acc_port_build(&m, 0xD123u, Z_EVT, &keys);
  uint8_t const kwire[8] = {0x23, 0xD1, 0x02, 0x00, 0x01, 0xA5, 0x00, 0x00};
  CHECK(m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, kwire, sizeof kwire) == 0);
  CHECK(zcan_acc_port_parse(&m, &p) && p.nid == 0xD123u && p.type == 0x0002u &&
        p.states == 0x0000A501u);
}

static void test_acc_pin4(void) {
  zcan_msg m;
  zcan_acc_pin4 const pn = {0x3001u, 0x82u, 1};
  zcan_acc_pin4_build(&m, 0xC0C2u, Z_CMD, &pn);
  uint8_t const wire[4] = {0x01, 0x30, 0x82, 0x01};
  CHECK(m.cmd == ZCAN_ACC_PIN4 && m.len == 4 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_pin4 p = {0, 0, 0};
  CHECK(zcan_acc_pin4_parse(&m, &p) && p.pin == 0x82u && p.value == 1);
  m.len = 3;
  CHECK(!zcan_acc_pin4_parse(&m, &p));
  zcan_acc_pin4_build(&m, 0xC0C2u, Z_REQ, &pn);
  CHECK(m.len == 3 && zcan_acc_pin4_parse(&m, &p) && p.value == 0);
}

static void test_acc_data(void) {
  zcan_msg m;
  // StEin EVT: D00B 2 1 05  0B D0 05 11 47 C0 00 00, first vehicle 0xC047
  zcan_acc_data const dt = {0xD00Bu, 0x05u, 0x11u, 0x0000C047u};
  zcan_acc_data_build(&m, 0xD00Bu, Z_EVT, &dt);
  uint8_t const wire[8] = {0x0B, 0xD0, 0x05, 0x11, 0x47, 0xC0, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_ACC_DATA && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_data d = {0, 0, 0, 0};
  CHECK(zcan_acc_data_parse(&m, &d) && d.pin == 0x05u && d.type == 0x11u &&
        d.data == 0x0000C047u);
  // StEin vehicle count answers with DLC 6; stale DB7-8 must not leak in
  m.data[6] = 0xAAu;
  m.len = 6;
  CHECK(zcan_acc_data_parse(&m, &d) && d.data == 0xC047u);
  m.len = 5;
  CHECK(!zcan_acc_data_parse(&m, &d));
  zcan_acc_data_build(&m, 0xC0C2u, Z_REQ, &dt);
  CHECK(m.len == 4 && zcan_acc_data_parse(&m, &d) && d.data == 0);
  // vehicle counts (0x0E/0x0F): DLC 6, data bits 16..31 dropped
  zcan_acc_data const mod_cnt = {0xD00Bu, 0x00u, 0x0Eu, 0xFFFF0012u};
  zcan_acc_data_build(&m, 0xD00Bu, Z_ACK, &mod_cnt);
  uint8_t const cnt_wire[6] = {0x0B, 0xD0, 0x00, 0x0E, 0x12, 0x00};
  CHECK(m.mode == Z_ACK && m.len == 6 &&
        memcmp(m.data, cnt_wire, sizeof cnt_wire) == 0);
  CHECK(m.data[6] == 0 && m.data[7] == 0);
  CHECK(zcan_acc_data_parse(&m, &d) && d.pin == 0x00u && d.type == 0x0Eu &&
        d.data == 0x0012u);
  zcan_acc_data const sect_cnt = {0xD00Bu, 0x03u, 0x0Fu, 0x0004u};
  zcan_acc_data_build(&m, 0xD00Bu, Z_ACK, &sect_cnt);
  uint8_t const sect_wire[6] = {0x0B, 0xD0, 0x03, 0x0F, 0x04, 0x00};
  CHECK(m.len == 6 && memcmp(m.data, sect_wire, sizeof sect_wire) == 0);
  CHECK(zcan_acc_data_parse(&m, &d) && d.pin == 0x03u && d.type == 0x0Fu &&
        d.data == 0x0004u);
  zcan_acc_data_build(&m, 0xD00Bu, Z_REQ, &mod_cnt); // REQ: DLC 4
  CHECK(m.len == 4 && zcan_acc_data_parse(&m, &d) && d.data == 0);
}

static void test_acc_pin6(void) {
  zcan_msg m;
  // MX10 log: REQ 33 D0 00 02, ACK 33 D0 00 02 82 02
  zcan_acc_pin6 const pn = {0xD033u, 0x00u, 0x02u, 0x0282u};
  zcan_acc_pin6_build(&m, 0xC200u, Z_REQ, &pn);
  uint8_t const wire[6] = {0x33, 0xD0, 0x00, 0x02, 0x82, 0x02};
  CHECK(m.cmd == ZCAN_ACC_PIN6 && m.len == 4 && memcmp(m.data, wire, 4) == 0);
  zcan_acc_pin6 p = {0, 0, 0, 0xFFFFu};
  CHECK(zcan_acc_pin6_parse(&m, &p) && p.type == 0x02u && p.value == 0);
  zcan_acc_pin6_build(&m, 0xC0A2u, Z_ACK, &pn);
  CHECK(m.len == 6 && memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_acc_pin6_parse(&m, &p) && p.value == 0x0282u);
  m.len = 5;
  CHECK(!zcan_acc_pin6_parse(&m, &p));
}

static void test_acc_track_limit(void) {
  zcan_msg m;
  zcan_acc_track_limit const tl = {
    0xD123u, 0x02u, 0x11u, 0xD045u, 0x0Fu, 0x06u};
  zcan_acc_track_limit_build(&m, 0xC0C2u, Z_CMD, &tl);
  uint8_t const wire[8] = {0x23, 0xD1, 0x02, 0x11, 0x45, 0xD0, 0x0F, 0x06};
  CHECK(m.cmd == ZCAN_ACC_TRACK_LIMIT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_track_limit p = {0, 0, 0, 0, 0, 0};
  CHECK(zcan_acc_track_limit_parse(&m, &p) && p.track == 0x02u &&
        p.type == 0x11u && p.input_nid == 0xD045u && p.port == 0x0Fu &&
        p.hlu == 0x06u);
  m.len = 7;
  CHECK(!zcan_acc_track_limit_parse(&m, &p));
  zcan_acc_track_limit_build(&m, 0xC0C2u, Z_REQ, &tl);
  CHECK(m.len == 7 && zcan_acc_track_limit_parse(&m, &p) && p.port == 0x0Fu &&
        p.hlu == 0);
}

static void test_acc_pin8(void) {
  zcan_msg m;
  zcan_acc_pin8 const pn = {0xD123u, 0x03u, 0x10u, 0xDEADBEEFu};
  zcan_acc_pin8_build(&m, 0xD123u, Z_EVT, &pn);
  uint8_t const wire[8] = {0x23, 0xD1, 0x03, 0x10, 0xEF, 0xBE, 0xAD, 0xDE};
  CHECK(m.cmd == ZCAN_ACC_PIN8 && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_pin8 p = {0, 0, 0, 0};
  CHECK(zcan_acc_pin8_parse(&m, &p) && p.data == 0xDEADBEEFu);
  m.len = 7;
  CHECK(!zcan_acc_pin8_parse(&m, &p));
}

static void test_acc_multi_limit(void) {
  zcan_msg m;
  zcan_acc_multi_limit const ml = {0xD123u, 0x02u, 0x06u, 0x01u};
  zcan_acc_multi_limit_build(&m, 0xC0C2u, Z_CMD, &ml);
  uint8_t const wire[5] = {0x23, 0xD1, 0x02, 0x06, 0x01};
  CHECK(m.cmd == ZCAN_ACC_MULTI_LIMIT && m.len == 5 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_multi_limit p = {0, 0, 0, 0};
  CHECK(zcan_acc_multi_limit_parse(&m, &p) && p.track == 0x02u &&
        p.hlu == 0x06u && p.ow == 0x01u);
  m.len = 4;
  CHECK(!zcan_acc_multi_limit_parse(&m, &p));
  m.mode = Z_REQ; // REQ needs only NId and track
  m.len = 3;
  CHECK(zcan_acc_multi_limit_parse(&m, &p) && p.track == 0x02u && p.hlu == 0 &&
        p.ow == 0);
  m.len = 4; // REQ, hlu only, stale DB5
  CHECK(zcan_acc_multi_limit_parse(&m, &p) && p.hlu == 0x06u && p.ow == 0);
  zcan_acc_multi_limit_build(&m, 0xC0C2u, Z_REQ, &ml);
  CHECK(m.mode == Z_REQ && m.len == 5 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_acc_multi_limit_parse(&m, &p) && p.track == 0x02u &&
        p.hlu == 0x06u && p.ow == 0x01u);
}

static void test_acc_signal(void) {
  zcan_msg m;
  // MX10 log: C200 CMD 33 D0 08 03 41 55 53 00 = "AUS"
  zcan_acc_signal const sg = {0xD033u, 0x08u, 0x03u, {'A', 'U', 'S', 0}};
  zcan_acc_signal_build(&m, 0xC200u, Z_CMD, &sg);
  uint8_t const wire[8] = {0x33, 0xD0, 0x08, 0x03, 0x41, 0x55, 0x53, 0x00};
  CHECK(m.cmd == ZCAN_ACC_SIGNAL && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_signal p = {0, 0, 0, {0}};
  CHECK(zcan_acc_signal_parse(&m, &p) && p.i2c == 0x08u && p.point == 0x03u &&
        memcmp(p.code, "AUS", 4) == 0);
  m.len = 7;
  CHECK(!zcan_acc_signal_parse(&m, &p));
  zcan_acc_signal_build(&m, 0xC200u, Z_REQ, &sg);
  CHECK(m.len == 4 && zcan_acc_signal_parse(&m, &p) && p.code[0] == 0);
}

static void test_acc_time_diff(void) {
  zcan_msg m;
  zcan_acc_time_diff const td = {0xD123u, 0x0003u, 1500u};
  zcan_acc_time_diff_build(&m, 0xD123u, &td);
  uint8_t const wire[8] = {0x23, 0xD1, 0x03, 0x00, 0xDC, 0x05, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_ACC_TIME_DIFF && m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_acc_time_diff p = {0, 0, 0};
  CHECK(zcan_acc_time_diff_parse(&m, &p) && p.loco_nid == 0x0003u &&
        p.time_ms == 1500u);
  m.mode = Z_ACK;
  CHECK(!zcan_acc_time_diff_parse(&m, &p));
}

// Received group 0x02 frame from raw wire bytes, e.g. a capture
static zcan_msg
veh_rx(uint8_t cmd, zcan_mode mode, uint8_t const* bytes, uint8_t len) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_VEHICLE, cmd, mode, 0xC000u);
  memcpy(m.data, bytes, len);
  m.len = len;
  return m;
}

static void test_veh_state(void) {
  zcan_msg m;
  zcan_veh_state const st = {0x0211u, 0x33u, 0x5544u, 0x66u, 0x8877u};
  zcan_veh_state_build(&m, 0xC000u, Z_ACK, &st);
  uint8_t const wire[8] = {0x11, 0x02, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
  CHECK(m.group == ZCAN_GRP_VEHICLE && m.cmd == ZCAN_VEH_STATE && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_state s = {0, 0, 0, 0, 0};
  CHECK(zcan_veh_state_parse(&m, &s) && s.nid == 0x0211u && s.train == 0x33u &&
        s.flags == 0x5544u && s.ctrl_sec == 0x66u && s.ctrl_nid == 0x8877u);
  m.len = 7;
  CHECK(!zcan_veh_state_parse(&m, &s));
  m.cmd = ZCAN_VEH_MODE;
  CHECK(!zcan_veh_state_parse(&m, &s));
  zcan_veh_state_build(&m, 0xC0C2u, Z_REQ, &st);
  CHECK(m.len == 2 && zcan_veh_state_parse(&m, &s) && s.nid == 0x0211u &&
        s.flags == 0 && s.ctrl_nid == 0);
  // captured reply
  uint8_t const cap[8] = {0x57, 0x00, 0x00, 0x81, 0x16, 0x22, 0x00, 0x00};
  m = veh_rx(ZCAN_VEH_STATE, Z_ACK, cap, 8);
  CHECK(zcan_veh_state_parse(&m, &s) && s.nid == 0x57u && s.flags == 0x1681u &&
        s.ctrl_sec == 0x22u && s.ctrl_nid == 0);
}

static void test_veh_mode(void) {
  zcan_msg m;
  zcan_veh_mode const md = {0x0211u, 0x14u, 0x1Cu, 0x05u, 0x0706u};
  zcan_veh_mode_build(&m, 0xC000u, Z_ACK, &md);
  uint8_t const wire[8] = {0x11, 0x02, 0x14, 0x1C, 0x05, 0x06, 0x07, 0x00};
  CHECK(m.cmd == ZCAN_VEH_MODE && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_mode p = {0, 0, 0, 0, 0};
  CHECK(zcan_veh_mode_parse(&m, &p) && p.m1 == 0x14u && p.m2 == 0x1Cu &&
        p.m3 == 0x05u && p.train_nid == 0x0706u);
  zcan_veh_mode_build(&m, 0xC0C2u, Z_REQ, &md);
  CHECK(m.len == 2 && zcan_veh_mode_parse(&m, &p) && p.m1 == 0);
  // DLC 5 form, captured: DCC 128 steps, 28 Fx
  uint8_t const cap[5] = {0x4D, 0x00, 0x14, 0x1C, 0x00};
  m = veh_rx(ZCAN_VEH_MODE, Z_ACK, cap, 5);
  m.data[5] = 0xAAu; // stale byte past DLC must not leak into train_nid
  CHECK(zcan_veh_mode_parse(&m, &p) && p.nid == 0x4Du &&
        (p.m1 & 0x0Fu) == ZCAN_VEH_STEPS_128 && p.m2 == 28 && p.train_nid == 0);
  m.len = 4;
  CHECK(!zcan_veh_mode_parse(&m, &p));
}

static void test_veh_speed(void) {
  zcan_msg m;
  zcan_veh_speed const sp = {0x0211u, 0x0433u, 0x02u, 0xC3A7u};
  zcan_veh_speed_build(&m, 0xC0C2u, Z_CMD, &sp);
  uint8_t const wire[8] = {0x11, 0x02, 0x33, 0x04, 0x02, 0x00, 0xA7, 0xC3};
  CHECK(m.cmd == ZCAN_VEH_SPEED && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_speed p = {0, 0, 0, 0};
  CHECK(zcan_veh_speed_parse(&m, &p) && p.speed == 0x0433u && p.div == 2 &&
        p.master_nid == 0xC3A7u);
  zcan_veh_speed_build(&m, 0xC0C2u, Z_REQ, &sp);
  CHECK(m.len == 2 && zcan_veh_speed_parse(&m, &p) && p.speed == 0);
  // captured reply
  uint8_t const ack[8] = {0x57, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA7, 0xC3};
  m = veh_rx(ZCAN_VEH_SPEED, Z_ACK, ack, 8);
  CHECK(zcan_veh_speed_parse(&m, &p) && p.nid == 0x57u && p.speed == 0 &&
        p.master_nid == 0xC3A7u);
  // DLC 6 form, captured: 1008 reverse, e-stop, div 2
  uint8_t const cmd[6] = {0xFD, 0x03, 0xF0, 0x87, 0x02, 0x00};
  m = veh_rx(ZCAN_VEH_SPEED, Z_CMD, cmd, 6);
  m.data[6] = 0xAAu;
  CHECK(zcan_veh_speed_parse(&m, &p) && p.nid == 0x03FDu &&
        (p.speed & ZCAN_VEH_SPEED_MASK) == 1008 &&
        (p.speed & ZCAN_VEH_SPEED_DIR) && (p.speed & ZCAN_VEH_SPEED_ESTOP) &&
        p.div == 2 && p.master_nid == 0);
  m.len = 4; // DLC 4 form: speed only
  CHECK(zcan_veh_speed_parse(&m, &p) && p.speed == 0x87F0u && p.div == 0);
  m.len = 3;
  CHECK(!zcan_veh_speed_parse(&m, &p));
}

static void test_veh_fx_states(void) {
  zcan_msg m;
  // F0 and F31 set: LSB first, F0 = DB3 bit 0
  zcan_veh_fx_states const fs = {0x0211u, 0x80000001u, 0xC3A7u};
  zcan_veh_fx_states_build(&m, 0xC000u, Z_ACK, &fs);
  uint8_t const wire[8] = {0x11, 0x02, 0x01, 0x00, 0x00, 0x80, 0xA7, 0xC3};
  CHECK(m.cmd == ZCAN_VEH_FX_STATES && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_fx_states p = {0, 0, 0};
  CHECK(zcan_veh_fx_states_parse(&m, &p) && p.fx == 0x80000001u &&
        p.master_nid == 0xC3A7u);
  m.len = 6; // DLC 6 form
  CHECK(zcan_veh_fx_states_parse(&m, &p) && p.fx == 0x80000001u &&
        p.master_nid == 0);
  m.len = 5;
  CHECK(!zcan_veh_fx_states_parse(&m, &p));
  zcan_veh_fx_states_build(&m, 0xC0C2u, Z_REQ, &fs);
  CHECK(m.len == 2 && zcan_veh_fx_states_parse(&m, &p) && p.fx == 0);
}

static void test_veh_fx(void) {
  zcan_msg m;
  zcan_veh_fx const fx = {0x0211u, 0x0103u, 0x00FFu};
  zcan_veh_fx_build(&m, 0xC0C2u, Z_CMD, &fx);
  uint8_t const wire[6] = {0x11, 0x02, 0x03, 0x01, 0xFF, 0x00};
  CHECK(m.cmd == ZCAN_VEH_FX && m.len == 6 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_fx p = {0, 0, 0};
  CHECK(zcan_veh_fx_parse(&m, &p) && p.nr == 0x0103u && p.value == 0xFFu);
  CHECK(!zcan_veh_sx_parse(&m, &p));
  zcan_veh_fx_build(&m, 0xC0C2u, Z_REQ, &fx);
  CHECK(m.len == 4 && zcan_veh_fx_parse(&m, &p) && p.value == 0);
  // Sx shares the layout; captured reply: manual on
  uint8_t const cap[6] = {0x22, 0x00, 0x01, 0x00, 0x01, 0x00};
  m = veh_rx(ZCAN_VEH_SX, Z_ACK, cap, 6);
  CHECK(zcan_veh_sx_parse(&m, &p) && p.nid == 0x22u &&
        p.nr == ZCAN_VEH_SX_MANUAL && p.value == 1);
  CHECK(!zcan_veh_fx_parse(&m, &p));
  zcan_veh_sx_build(&m, 0xC0C2u, Z_CMD, &p);
  CHECK(m.cmd == ZCAN_VEH_SX && m.len == 6 && memcmp(m.data, cap, 6) == 0);
}

static void test_veh_fx_mode(void) {
  zcan_msg m;
  zcan_veh_fx_mode const fm = {0x0211u, 0x0003u, 0x87654321u};
  zcan_veh_fx_mode_build(&m, 0xC0C2u, Z_CMD, &fm);
  uint8_t const wire[8] = {0x11, 0x02, 0x03, 0x00, 0x21, 0x43, 0x65, 0x87};
  CHECK(m.cmd == ZCAN_VEH_FX_MODE && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_fx_mode p = {0, 0, 0};
  CHECK(zcan_veh_fx_mode_parse(&m, &p) && p.group == 3 &&
        p.modes == 0x87654321u);
  zcan_veh_fx_mode_build(&m, 0xC0C2u, Z_REQ, &fm);
  CHECK(m.len == 4 && zcan_veh_fx_mode_parse(&m, &p) && p.group == 3 &&
        p.modes == 0);
}

static void test_veh_vendor_uid(void) {
  zcan_msg m;
  zcan_veh_vendor_uid const vu = {0x0211u, 0x0091u, 0x87654321u};
  zcan_veh_vendor_uid_build(&m, 0xC000u, Z_ACK, &vu);
  uint8_t const wire[8] = {0x11, 0x02, 0x91, 0x00, 0x21, 0x43, 0x65, 0x87};
  CHECK(m.cmd == ZCAN_VEH_VENDOR_UID && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_vendor_uid p = {0, 0, 0};
  CHECK(zcan_veh_vendor_uid_parse(&m, &p) && p.vendor == 0x91u &&
        p.uid == 0x87654321u);
  zcan_veh_vendor_uid_build(&m, 0xC0C2u, Z_REQ, &vu);
  CHECK(m.len == 8 && zcan_veh_vendor_uid_parse(&m, &p) && p.uid == 0);
  m.len = 2;
  CHECK(zcan_veh_vendor_uid_parse(&m, &p) && p.nid == 0x0211u);
}

static void test_veh_active(void) {
  zcan_msg m;
  zcan_veh_active const ac = {0x0211u, ZCAN_VEH_ACTIVE_PRIO1};
  zcan_veh_active_build(&m, 0xC0C2u, Z_CMD, &ac);
  uint8_t const wire[4] = {0x11, 0x02, 0xD1, 0x00};
  CHECK(m.cmd == ZCAN_VEH_ACTIVE && m.len == 4 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_active p = {0, 0};
  CHECK(zcan_veh_active_parse(&m, &p) && p.mode == ZCAN_VEH_ACTIVE_PRIO1);
  m.len = 3;
  CHECK(!zcan_veh_active_parse(&m, &p));
  zcan_veh_active_build(&m, 0xC0C2u, Z_REQ, &ac);
  CHECK(m.len == 2 && zcan_veh_active_parse(&m, &p) && p.mode == 0);
}

static void test_veh_recall(void) {
  zcan_msg m;
  zcan_veh_recall const rc = {{0x0211u, 0x0433u, 0x0655u, 0}};
  zcan_veh_recall_build(&m, 0xC0C2u, Z_CMD, &rc);
  uint8_t const wire[8] = {0x11, 0x02, 0x33, 0x04, 0x55, 0x06, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_VEH_RECALL && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_recall p = {{0, 0, 0, 0}};
  CHECK(zcan_veh_recall_parse(&m, &p) && p.nid[0] == 0x0211u &&
        p.nid[2] == 0x0655u && p.nid[3] == 0);
  m.len = 6;
  CHECK(!zcan_veh_recall_parse(&m, &p));
}

static void test_veh_last_ctrl(void) {
  zcan_msg m;
  zcan_veh_last_ctrl const lc = {0x0211u, 0x0001u, 0xC3A7u, 0x0504u};
  zcan_veh_last_ctrl_build(&m, 0xC000u, Z_ACK, &lc);
  uint8_t const wire[8] = {0x11, 0x02, 0x01, 0x00, 0xA7, 0xC3, 0x04, 0x05};
  CHECK(m.cmd == ZCAN_VEH_LAST_CTRL && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_last_ctrl p = {0, 0, 0, 0};
  CHECK(zcan_veh_last_ctrl_parse(&m, &p) && p.type == 1 &&
        p.ctrl_nid == 0xC3A7u && p.seconds == 0x0504u);
  m.mode = Z_CMD; // reply as Z_CMD
  CHECK(zcan_veh_last_ctrl_parse(&m, &p) && p.ctrl_nid == 0xC3A7u);
  zcan_veh_last_ctrl_build(&m, 0xC0C2u, Z_REQ, &lc);
  CHECK(m.len == 4 && zcan_veh_last_ctrl_parse(&m, &p) && p.type == 1 &&
        p.ctrl_nid == 0 && p.seconds == 0);
}

static void test_veh_delete(void) {
  zcan_msg m;
  // check = 0xC000 ^ ~0x0003 = 0x3FFC
  zcan_veh_delete const dl = {0xC000u, 0x0003u, 0x1010u};
  zcan_veh_delete_build(&m, 0xC0C2u, Z_CMD, &dl);
  uint8_t const wire[8] = {0x00, 0xC0, 0x03, 0x00, 0x10, 0x10, 0xFC, 0x3F};
  CHECK(m.cmd == ZCAN_VEH_DELETE && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_veh_delete p = {0, 0, 0};
  CHECK(zcan_veh_delete_parse(&m, &p) && p.obj_nid == 0xC000u && p.nid == 3 &&
        p.value == 0x1010u);
  m.data[6] ^= 1u;
  CHECK(!zcan_veh_delete_parse(&m, &p));
  m.len = 6;
  CHECK(!zcan_veh_delete_parse(&m, &p));
  zcan_veh_delete const ok = {0xC000u, 0x0003u, 0x0001u};
  zcan_veh_delete_build(&m, 0xC000u, Z_ACK, &ok);
  CHECK(m.len == 6 && zcan_veh_delete_parse(&m, &p) && p.value == 1);
}

static void test_veh_state_x(void) {
  zcan_msg m;
  zcan_veh_state_x_build(&m, 0xC0C2u, 0x0211u);
  CHECK(m.cmd == ZCAN_VEH_STATE_X && m.mode == Z_REQ && m.len == 2 &&
        m.data[0] == 0x11u && m.data[1] == 0x02u);
  uint16_t nid = 0;
  CHECK(zcan_veh_state_x_parse(&m, &nid) && nid == 0x0211u);
  m.mode = Z_ACK;
  CHECK(!zcan_veh_state_x_parse(&m, &nid));
}

static void test_train_part_list(void) {
  zcan_msg m;
  zcan_train_part_list const rq = {0x2F03u, 0x02u, 0, 0, 0};
  zcan_train_part_list_build(&m, 0xC0C2u, Z_REQ, &rq);
  uint8_t const rq_wire[3] = {0x03, 0x2F, 0x02};
  CHECK(m.group == ZCAN_GRP_TRAIN_CONTROL && m.cmd == ZCAN_TRAIN_PART_LIST &&
        m.len == 3 && memcmp(m.data, rq_wire, sizeof rq_wire) == 0);
  zcan_train_part_list p = {1, 1, 1, 1, 1};
  CHECK(zcan_train_part_list_parse(&m, &p) && p.train_nid == 0x2F03u &&
        p.idx == 2 && p.nid == 0 && p.owner_nid == 0 && p.flags == 0);

  zcan_train_part_list const ack = {
    0x2F03u, 0x02u, 0x0211u, 0xC0C2u, ZCAN_TRAIN_FLAG_DIR_INV};
  zcan_train_part_list_build(&m, 0xC000u, Z_ACK, &ack);
  uint8_t const wire[8] = {0x03, 0x2F, 0x11, 0x02, 0xC2, 0xC0, 0x80, 0x02};
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_train_part_list_parse(&m, &p) && p.train_nid == 0x2F03u &&
        p.idx == 2 && p.nid == 0x0211u && p.owner_nid == 0xC0C2u &&
        p.flags == ZCAN_TRAIN_FLAG_DIR_INV);
  m.len = 7;
  CHECK(!zcan_train_part_list_parse(&m, &p));
  m.cmd = ZCAN_TRAIN_PART_FIND;
  CHECK(!zcan_train_part_list_parse(&m, &p));
}

static void test_train_part_find(void) {
  zcan_msg m;
  zcan_train_part_find const rq = {0x0211u, 0, 0, 0, false, 0};
  zcan_train_part_find_build(&m, 0xC0C2u, Z_REQ, &rq);
  CHECK(m.cmd == ZCAN_TRAIN_PART_FIND && m.len == 2 && m.data[0] == 0x11u &&
        m.data[1] == 0x02u);
  zcan_train_part_find p = {1, 1, 1, 1, true, 1};
  CHECK(zcan_train_part_find_parse(&m, &p) && p.nid == 0x0211u &&
        p.train_nid == 0 && p.owner_num == 0 && !p.dir_inv && p.speed == 0);

  // DB8 = speed 110 << 1 | dir_inv = 0xDD
  zcan_train_part_find const ack = {
    0x0211u, 0x2F03u, 0xC0C2u, 0x05u, true, 110u};
  zcan_train_part_find_build(&m, 0xC000u, Z_ACK, &ack);
  uint8_t const wire[8] = {0x11, 0x02, 0x03, 0x2F, 0xC2, 0xC0, 0x05, 0xDD};
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_train_part_find_parse(&m, &p) && p.nid == 0x0211u &&
        p.train_nid == 0x2F03u && p.owner_nid == 0xC0C2u && p.owner_num == 5 &&
        p.dir_inv && p.speed == 110);

  // Decoder in no train
  uint8_t const none[8] = {0x11, 0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  memcpy(m.data, none, sizeof none);
  CHECK(zcan_train_part_find_parse(&m, &p) && p.train_nid == ZCAN_TRAIN_NONE &&
        p.owner_nid == ZCAN_TRAIN_NONE);
  m.len = 7;
  CHECK(!zcan_train_part_find_parse(&m, &p));
}

static void test_train_owner_set(void) {
  zcan_msg m;
  zcan_train_owner const o = {0x2F03u, 0xC0C2u, 0x0005u, ZCAN_TRAIN_OWNER_DONE};
  zcan_train_owner_set_build(&m, 0xC0C2u, Z_CMD, &o);
  uint8_t const wire[8] = {0x03, 0x2F, 0xC2, 0xC0, 0x05, 0x00, 0x02, 0x00};
  CHECK(m.cmd == ZCAN_TRAIN_OWNER_SET && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_train_owner p = {0, 0, 0, 0};
  CHECK(zcan_train_owner_set_parse(&m, &p) && p.train_nid == 0x2F03u &&
        p.owner_nid == 0xC0C2u && p.owner_num == 5 &&
        p.flag == ZCAN_TRAIN_OWNER_DONE);
  m.len = 6;
  CHECK(!zcan_train_owner_set_parse(&m, &p));
}

static void test_train_owner_del(void) {
  zcan_msg m;
  zcan_train_owner_del_build(&m, 0xC0C2u, Z_CMD, 0xC0C2u);
  CHECK(m.cmd == ZCAN_TRAIN_OWNER_DEL && m.mode == Z_CMD && m.len == 2 &&
        m.data[0] == 0xC2u && m.data[1] == 0xC0u);
  uint16_t owner = 0;
  CHECK(zcan_train_owner_del_parse(&m, &owner) && owner == 0xC0C2u);
  m.len = 1;
  CHECK(!zcan_train_owner_del_parse(&m, &owner));
}

static void test_train_part_set_del(void) {
  zcan_msg m;
  // New train (train_nid 0), part reversed
  zcan_train_part const set = {
    0, 0x0211u, 0xC0C2u, 0x05u, ZCAN_TRAIN_FLAG_DIR_INV};
  zcan_train_part_set_build(&m, 0xC0C2u, Z_CMD, &set);
  uint8_t const wire[8] = {0x00, 0x00, 0x11, 0x02, 0xC2, 0xC0, 0x05, 0x80};
  CHECK(m.cmd == ZCAN_TRAIN_PART_SET && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_train_part p = {1, 1, 1, 1, 1};
  CHECK(zcan_train_part_set_parse(&m, &p) && p.train_nid == 0 &&
        p.nid == 0x0211u && p.owner_nid == 0xC0C2u && p.owner_num == 5 &&
        p.state == ZCAN_TRAIN_FLAG_DIR_INV);
  CHECK(!zcan_train_part_del_parse(&m, &p));
  m.len = 7;
  CHECK(!zcan_train_part_set_parse(&m, &p));

  zcan_train_part const del = {0x2F03u, 0x0211u, 0xC0C2u, 0x05u, 0xFFu};
  zcan_train_part_del_build(&m, 0xC000u, Z_ACK, &del);
  uint8_t const del_wire[8] = {0x03, 0x2F, 0x11, 0x02, 0xC2, 0xC0, 0x05, 0xFF};
  CHECK(m.cmd == ZCAN_TRAIN_PART_DEL && m.len == 8 &&
        memcmp(m.data, del_wire, sizeof del_wire) == 0);
  CHECK(zcan_train_part_del_parse(&m, &p) && p.train_nid == 0x2F03u &&
        p.state == 0xFFu);
  CHECK(!zcan_train_part_set_parse(&m, &p));
}

static void test_train_part_data(void) {
  zcan_msg m;
  zcan_train_part_data const rq = {
    0x2F03u, 0x0211u, ZCAN_TRAIN_DATA_SPEED, 0x77u, 0x1234u};
  zcan_train_part_data_build(&m, 0xC0C2u, Z_REQ, &rq);
  uint8_t const rq_wire[6] = {0x03, 0x2F, 0x11, 0x02, 0x11, 0x00};
  CHECK(m.cmd == ZCAN_TRAIN_PART_DATA && m.len == 6 &&
        memcmp(m.data, rq_wire, sizeof rq_wire) == 0);
  zcan_train_part_data p = {1, 1, 1, 1, 1};
  CHECK(zcan_train_part_data_parse(&m, &p) && p.train_nid == 0x2F03u &&
        p.nid == 0x0211u && p.type == ZCAN_TRAIN_DATA_SPEED &&
        p.owner_num == 0 && p.value == 0);

  zcan_train_part_data const owner = {
    0x2F03u, 0x0211u, ZCAN_TRAIN_DATA_OWNER, 0x05u, 0xC0C2u};
  zcan_train_part_data_build(&m, 0xC0C2u, Z_CMD, &owner);
  uint8_t const wire[8] = {0x03, 0x2F, 0x11, 0x02, 0x02, 0x05, 0xC2, 0xC0};
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_train_part_data_parse(&m, &p) && p.type == ZCAN_TRAIN_DATA_OWNER &&
        p.owner_num == 5 && p.value == 0xC0C2u);
  m.len = 7;
  CHECK(!zcan_train_part_data_parse(&m, &p));
}

// Received group 0x08 frame from raw wire bytes
static zcan_msg
info_rx(uint8_t cmd, zcan_mode mode, uint8_t const* bytes, uint8_t len) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_INFO, cmd, mode, 0x9A01u);
  memcpy(m.data, bytes, len);
  m.len = len;
  return m;
}

static void test_info_power_req(void) {
  zcan_msg m;
  zcan_info_power_req const rq = {0x9A01u, 0x02u};
  zcan_info_power_req_build(&m, 0xC000u, &rq);
  uint8_t const wire[3] = {0x01, 0x9A, 0x02};
  CHECK(m.group == ZCAN_GRP_INFO && m.cmd == ZCAN_INFO_POWER &&
        m.mode == Z_REQ && m.len == 3 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_power_req p = {0, 0};
  CHECK(zcan_info_power_req_parse(&m, &p) && p.nid == 0x9A01u && p.pin == 2);
  m.len = 2;
  CHECK(!zcan_info_power_req_parse(&m, &p));
  m.len = 3;
  m.mode = Z_ACK;
  CHECK(!zcan_info_power_req_parse(&m, &p));
}

static void test_info_power(void) {
  zcan_msg m;
  zcan_info_power const pw = {0x01u,
                              ZCAN_INFO_POWER_RAILCOM |
                                ZCAN_INFO_POWER_SERVICE << 4 |
                                ZCAN_INFO_POWER_MAX_I,
                              0x5544u,
                              0x7766u};
  zcan_info_power_build(&m, 0xC000u, Z_EVT, &pw);
  uint8_t const wire[8] = {0x01, 0x00, 0x44, 0x01, 0x44, 0x55, 0x66, 0x77};
  CHECK(m.cmd == ZCAN_INFO_POWER && m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_power p = {0, 0, 0, 0};
  CHECK(zcan_info_power_parse(&m, &p) && p.pin == 1 && p.status == 0x0144u &&
        p.voltage == 0x5544u && p.current == 0x7766u);
  CHECK((p.status & ZCAN_INFO_POWER_MODE_MASK) >> 4 == ZCAN_INFO_POWER_SERVICE);
  m.len = 7;
  CHECK(!zcan_info_power_parse(&m, &p));
  m.len = 8;
  m.mode = Z_REQ;
  CHECK(!zcan_info_power_parse(&m, &p));
}

static void test_info_tse_stats(void) {
  zcan_msg m;
  zcan_info_tse_stats const ts = {
    0xC000u, ZCAN_INFO_TSE_DCC_BIDI, 0x0433u, 0x0211u};
  zcan_info_tse_stats_build(&m, 0xC000u, Z_EVT, &ts);
  uint8_t const wire[8] = {0x00, 0xC0, 0x00, 0x00, 0x33, 0x04, 0x11, 0x02};
  CHECK(m.cmd == ZCAN_INFO_TSE_STATS && m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_tse_stats p = {0, 0, 0, 0};
  CHECK(zcan_info_tse_stats_parse(&m, &p) && p.nid == 0xC000u &&
        p.type == ZCAN_INFO_TSE_DCC_BIDI && p.tx_count == 0x0433u &&
        p.rx_count == 0x0211u);
  m.len = 7;
  CHECK(!zcan_info_tse_stats_parse(&m, &p));
  m.len = 8;
  m.mode = Z_REQ;
  CHECK(!zcan_info_tse_stats_parse(&m, &p));
}

static void test_info_loco(void) {
  zcan_msg m;
  zcan_info_loco const lo = {0x0211u, 0x4433u, 0x6655u};
  zcan_info_loco_build(&m, 0xC000u, Z_EVT, &lo);
  uint8_t const wire[8] = {0x11, 0x02, 0x33, 0x44, 0x55, 0x66, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_INFO_LOCO && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_loco p = {0, 0, 0};
  CHECK(zcan_info_loco_parse(&m, &p) && p.nid == 0x0211u &&
        p.tx_count == 0x4433u && p.rx_count == 0x6655u);
  m.len = 6; // DLC 6 form
  CHECK(zcan_info_loco_parse(&m, &p) && p.rx_count == 0x6655u);
  m.len = 5;
  CHECK(!zcan_info_loco_parse(&m, &p));
  zcan_info_loco_build(&m, 0xC0C2u, Z_REQ, &lo);
  CHECK(m.len == 2 && zcan_info_loco_parse(&m, &p) && p.nid == 0x0211u &&
        p.tx_count == 0 && p.rx_count == 0);
}

static void test_info_bidi(void) {
  zcan_msg m;
  zcan_info_bidi_req const rq = {0xC000u, 0x0211u, ZCAN_INFO_BIDI_SPEED};
  zcan_info_bidi_req_build(&m, 0xC0C2u, &rq);
  uint8_t const rq_wire[6] = {0x00, 0xC0, 0x11, 0x02, 0x00, 0x01};
  CHECK(m.cmd == ZCAN_INFO_BIDI && m.mode == Z_REQ && m.len == 6 &&
        memcmp(m.data, rq_wire, sizeof rq_wire) == 0);
  zcan_info_bidi_req q = {0, 0, 0};
  CHECK(zcan_info_bidi_req_parse(&m, &q) && q.src_nid == 0xC000u &&
        q.nid == 0x0211u && q.type == ZCAN_INFO_BIDI_SPEED);
  m.len = 5;
  CHECK(!zcan_info_bidi_req_parse(&m, &q));

  zcan_info_bidi const bd = {0x0211u, ZCAN_INFO_BIDI_TILT_CURVE, 0x88776655u};
  zcan_info_bidi_build(&m, 0xC000u, Z_EVT, &bd);
  uint8_t const wire[8] = {0x11, 0x02, 0x01, 0x01, 0x55, 0x66, 0x77, 0x88};
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_bidi p = {0, 0, 0};
  CHECK(zcan_info_bidi_parse(&m, &p) && p.nid == 0x0211u &&
        p.type == ZCAN_INFO_BIDI_TILT_CURVE && p.data == 0x88776655u);
  m.len = 7;
  CHECK(!zcan_info_bidi_parse(&m, &p));
  m.len = 8;
  m.mode = Z_REQ;
  CHECK(!zcan_info_bidi_parse(&m, &p));
  // fill level of container 2, 75 %; reply without value
  uint8_t const level[8] = {0x11, 0x02, 0x02, 0x04, 0x4B, 0x00, 0x00, 0x00};
  m = info_rx(ZCAN_INFO_BIDI, Z_EVT, level, 8);
  CHECK(zcan_info_bidi_parse(&m, &p) && p.type == ZCAN_INFO_BIDI_LEVEL + 2 &&
        p.data == 75);
  uint8_t const failed[8] = {0x11, 0x02, 0x00, 0x10, 0xFF, 0xFF, 0xFF, 0xFF};
  m = info_rx(ZCAN_INFO_BIDI, Z_ACK, failed, 8);
  CHECK(zcan_info_bidi_parse(&m, &p) && p.type == ZCAN_INFO_BIDI_TRACK_U &&
        p.data == ZCAN_INFO_BIDI_FAILED);
}

static void test_info_modul(void) {
  zcan_msg m;
  zcan_info_modul const mi = {0x9A01u, ZCAN_INFO_SW_VERSION, 0x0802002Au};
  zcan_info_modul_build(&m, 0x9A01u, Z_ACK, &mi);
  uint8_t const wire[8] = {0x01, 0x9A, 0x02, 0x00, 0x2A, 0x00, 0x02, 0x08};
  CHECK(m.cmd == ZCAN_INFO_MODUL && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_modul p = {0, 0, 0};
  CHECK(zcan_info_modul_parse(&m, &p) && p.nid == 0x9A01u &&
        p.type == ZCAN_INFO_SW_VERSION && p.value == 0x0802002Au);
  m.len = 7;
  CHECK(!zcan_info_modul_parse(&m, &p));
  zcan_info_modul_build(&m, 0x9A01u, Z_REQ, &mi);
  CHECK(m.len == 4 && zcan_info_modul_parse(&m, &p) &&
        p.type == ZCAN_INFO_SW_VERSION && p.value == 0);
  m.len = 3;
  CHECK(!zcan_info_modul_parse(&m, &p));
  // DLC 6 form: clock date 17.12.2026, module = sender
  uint8_t const dlc6[6] = {0x05, 0x00, 0x11, 0x0C, 0xEA, 0x07};
  m = info_rx(ZCAN_INFO_MODUL, Z_ACK, dlc6, 6);
  CHECK(zcan_info_modul_parse(&m, &p) && p.nid == 0x9A01u &&
        p.type == ZCAN_INFO_CLOCK_DATE && p.value == 0x07EA0C11u);
  // add-on at connector 1: one servo board
  uint8_t const addon[8] = {0x01, 0x9A, 0x10, 0x02, 0x01, 0x00, 0x00, 0x91};
  m = info_rx(ZCAN_INFO_MODUL, Z_ACK, addon, 8);
  CHECK(zcan_info_modul_parse(&m, &p) && p.type == ZCAN_INFO_ADDON1 &&
        p.value >> 16 == ZCAN_INFO_DEVICE_SERVO_ADDON && (p.value & 0xFF) == 1);
}

static void test_info_config(void) {
  zcan_msg m;
  zcan_info_config const cf = {0x9A01u, 0x90112010u, 0x0BB8u};
  zcan_info_config_build(&m, 0xC000u, Z_CMD, &cf);
  uint8_t const wire[8] = {0x01, 0x9A, 0x10, 0x20, 0x11, 0x90, 0xB8, 0x0B};
  CHECK(m.cmd == ZCAN_INFO_CONFIG && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_config p = {0, 0, 0};
  CHECK(zcan_info_config_parse(&m, &p) && p.nid == 0x9A01u &&
        p.tag == 0x90112010u && p.value == 0x0BB8u);
  m.len = 7;
  CHECK(!zcan_info_config_parse(&m, &p));
  zcan_info_config_build(&m, 0xC000u, Z_REQ, &cf);
  CHECK(m.len == 6 && zcan_info_config_parse(&m, &p) && p.tag == 0x90112010u &&
        p.value == 0);
  m.len = 5;
  CHECK(!zcan_info_config_parse(&m, &p));
}

static void test_info_zack(void) {
  zcan_msg m;
  zcan_info_zack const zk = {0x0211u, ZCAN_INFO_ZACK_LOCO, 0x0433u};
  zcan_info_zack_build(&m, 0xC000u, Z_ACK, &zk);
  uint8_t const wire[6] = {0x11, 0x02, 0x00, 0x02, 0x33, 0x04};
  CHECK(m.cmd == ZCAN_INFO_ZACK && m.len == 6 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_zack p = {0, 0, 0};
  CHECK(zcan_info_zack_parse(&m, &p) && p.nid == 0x0211u &&
        p.type == ZCAN_INFO_ZACK_LOCO && p.value == 0x0433u);
  m.len = 5;
  CHECK(!zcan_info_zack_parse(&m, &p));
}

static void test_info_config_docu(void) {
  zcan_msg m;
  zcan_info_config_docu const dq = {0x9A01u, ZCAN_INFO_DOCU_NEXT, 0};
  zcan_info_config_docu_build(&m, 0xC3A7u, Z_REQ, &dq);
  uint8_t const wire[8] = {0x01, 0x9A, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_INFO_CONFIG_DOCU && m.mode == Z_REQ && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_config_docu p = {0, 0, 0};
  CHECK(zcan_info_config_docu_parse(&m, &p) && p.nid == 0x9A01u &&
        p.cmd == ZCAN_INFO_DOCU_NEXT && p.tag == 0);
  // reply with the next tag
  uint8_t const next[8] = {0x01, 0x9A, 0x01, 0x00, 0x10, 0x20, 0x11, 0x90};
  m = info_rx(ZCAN_INFO_CONFIG_DOCU, Z_ACK, next, 8);
  CHECK(zcan_info_config_docu_parse(&m, &p) && p.tag == 0x90112010u);
  m.len = 7;
  CHECK(!zcan_info_config_docu_parse(&m, &p));
}

static void test_info_time_diff_cfg(void) {
  zcan_msg m;
  zcan_info_time_diff_cfg const td = {0x9A01u,
                                      0x5F01u,
                                      ZCAN_INFO_TD_ONE_SHOT |
                                        ZCAN_INFO_TD_SECTION3_MID,
                                      {0x02, 0x03, 0x04}};
  zcan_info_time_diff_cfg_build(&m, 0xC000u, Z_CMD, &td);
  uint8_t const wire[8] = {0x01, 0x9A, 0x01, 0x5F, 0x82, 0x02, 0x03, 0x04};
  CHECK(m.cmd == ZCAN_INFO_TIME_DIFF_CFG && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_info_time_diff_cfg p = {0, 0, 0, {0, 0, 0}};
  CHECK(zcan_info_time_diff_cfg_parse(&m, &p) && p.nid == 0x9A01u &&
        p.time_diff_nid == 0x5F01u && p.mode == 0x82u && p.pin[0] == 2 &&
        p.pin[1] == 3 && p.pin[2] == 4);
  m.len = 7;
  CHECK(!zcan_info_time_diff_cfg_parse(&m, &p));
  zcan_info_time_diff_cfg_build(&m, 0xC000u, Z_REQ, &td);
  CHECK(m.len == 4 && zcan_info_time_diff_cfg_parse(&m, &p) && p.mode == 0 &&
        p.pin[2] == 0);
  m.len = 3;
  CHECK(!zcan_info_time_diff_cfg_parse(&m, &p));
  // reply for an empty slot
  uint8_t const empty[8] = {0x01, 0x9A, 0x07, 0x5F, 0xFF, 0xFF, 0xFF, 0xFF};
  m = info_rx(ZCAN_INFO_TIME_DIFF_CFG, Z_ACK, empty, 8);
  CHECK(zcan_info_time_diff_cfg_parse(&m, &p) && p.time_diff_nid == 0x5F07u &&
        p.mode == ZCAN_INFO_TD_NONE && p.pin[0] == ZCAN_INFO_TD_NONE);
}

static void test_put_read_u24(void) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_TSE, 0, Z_CMD, 0);
  zcan_put_u24(&m, 0xAB332211u); // top byte dropped
  uint8_t const wire[3] = {0x11, 0x22, 0x33};
  CHECK(m.len == 3 && memcmp(m.data, wire, sizeof wire) == 0);
  zcan_reader r = zcan_reader_init(&m);
  CHECK(zcan_read_u24(&r) == 0x332211u && r.ok);
  CHECK(zcan_read_u24(&r) == 0 && !r.ok);
  m.len = 7; // 2 free bytes: put must not write a partial value
  zcan_put_u24(&m, 0x665544u);
  CHECK(m.len == 7);
}

static zcan_msg
tse_rx(uint8_t cmd, zcan_mode mode, uint8_t const* bytes, uint8_t len) {
  zcan_msg m;
  zcan_msg_init(&m, ZCAN_GRP_TSE, cmd, mode, 0xC000u);
  memcpy(m.data, bytes, len);
  m.len = len;
  return m;
}

static void test_tse_mode(void) {
  zcan_msg m;
  zcan_tse_mode const rq = {0xC000u, 0x01u, 0, 0, 0};
  zcan_tse_mode_build(&m, 0xC0C2u, Z_REQ, &rq);
  uint8_t const req[3] = {0x00, 0xC0, 0x01};
  CHECK(m.cmd == ZCAN_TSE_MODE && m.len == 3 && memcmp(m.data, req, 3) == 0);
  zcan_tse_mode p = {1, 1, 1, 1, 1};
  CHECK(zcan_tse_mode_parse(&m, &p) && p.nid == 0xC000u && p.pin == 1 &&
        p.mode == 0 && p.voltage == 0 && p.current == 0);
  zcan_tse_mode const ack = {
    0xC0C2u, 0x01u, ZCAN_INFO_POWER_SERVICE, 0x2EE0u, 0x01F4u};
  zcan_tse_mode_build(&m, 0xC000u, Z_ACK, &ack);
  uint8_t const wire[8] = {0xC2, 0xC0, 0x01, 0x04, 0xE0, 0x2E, 0xF4, 0x01};
  CHECK(m.len == 8 && memcmp(m.data, wire, sizeof wire) == 0);
  CHECK(zcan_tse_mode_parse(&m, &p) && p.nid == 0xC0C2u &&
        p.mode == ZCAN_INFO_POWER_SERVICE && p.voltage == 12000u &&
        p.current == 500u);
  m.len = 4; // spec Z_CMD form
  CHECK(zcan_tse_mode_parse(&m, &p) && p.mode == ZCAN_INFO_POWER_SERVICE &&
        p.voltage == 0 && p.current == 0);
  m.len = 3;
  CHECK(!zcan_tse_mode_parse(&m, &p));
}

static void test_tse_info(void) {
  zcan_msg m;
  zcan_tse_info const in = {0x0211u, 0x030201u, ZCAN_TSE_INFO_BUSY0};
  zcan_tse_info_build(&m, 0xC000u, Z_EVT, &in);
  uint8_t const wire[8] = {0x11, 0x02, 0x01, 0x02, 0x03, 0x00, 0x82, 0x00};
  CHECK(m.cmd == ZCAN_TSE_INFO && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_info p = {0, 0, 0};
  CHECK(zcan_tse_info_parse(&m, &p) && p.nid == 0x0211u &&
        p.cfg_num == 0x030201u && p.code == ZCAN_TSE_INFO_BUSY0);
  // sent-packet code carries a counter in the low bits
  uint8_t const sent[8] = {0x11, 0x02, 0x08, 0x00, 0x00, 0x03, 0x42, 0x00};
  m = tse_rx(ZCAN_TSE_INFO, Z_EVT, sent, 8);
  CHECK(zcan_tse_info_parse(&m, &p) &&
        (p.code & 0xFF00u) == ZCAN_TSE_INFO_SENT_WRITE && (p.code & 0xFF) == 3);
  // reset code carries a reference byte; bits 0, 1, 5 stay set
  uint8_t const reset[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x10, 0x00};
  m = tse_rx(ZCAN_TSE_INFO, Z_ACK, reset, 8);
  CHECK(zcan_tse_info_parse(&m, &p) &&
        (p.code & 0xF023u) == ZCAN_TSE_INFO_RESET);
  // bit count code: count in the low nibble
  uint8_t const byte[8] = {0x00, 0x00, 0x1D, 0x00, 0x00, 0x03, 0x30, 0x00};
  m = tse_rx(ZCAN_TSE_INFO, Z_ACK, byte, 8);
  CHECK(zcan_tse_info_parse(&m, &p) && p.cfg_num == 29u &&
        (p.code & 0xFF00u) == ZCAN_TSE_INFO_BYTE && (p.code & 0xFu) == 3);
  m.len = 6;
  CHECK(!zcan_tse_info_parse(&m, &p));
}

static void test_tse_clear(void) {
  zcan_msg m;
  zcan_tse_clear const cl = {0xC000u, 0x0211u, ZCAN_TSE_CLEAR_ALL};
  zcan_tse_clear_build(&m, 0xC0C2u, Z_CMD, &cl);
  uint8_t const wire[6] = {0x00, 0xC0, 0x11, 0x02, 0x00, 0x10};
  CHECK(m.cmd == ZCAN_TSE_CLEAR && m.len == 6 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_clear p = {0, 0, 0};
  CHECK(zcan_tse_clear_parse(&m, &p) && p.obj_nid == 0xC000u &&
        p.nid == 0x0211u && p.options == ZCAN_TSE_CLEAR_ALL);
  m.len = 4;
  CHECK(!zcan_tse_clear_parse(&m, &p));
}

static void test_tse_write_bit(void) {
  zcan_msg m;
  zcan_tse_write_bit const wb = {0xC000u, 0x0211u, 29u, 5u, 1u};
  zcan_tse_write_bit_build(&m, 0xC0C2u, Z_CMD, &wb);
  uint8_t const wire[8] = {0x00, 0xC0, 0x11, 0x02, 0x1D, 0x00, 0x00, 0x15};
  CHECK(m.cmd == ZCAN_TSE_WRITE_BIT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_write_bit p = {0, 0, 0, 0, 0};
  CHECK(zcan_tse_write_bit_parse(&m, &p) && p.nid == 0x0211u &&
        p.cfg_num == 29u && p.bit == 5 && p.value == 1);
  m.len = 7;
  CHECK(!zcan_tse_write_bit_parse(&m, &p));
}

static void test_tse_cv(void) {
  zcan_msg m;
  zcan_tse_cv const rd = {0xC000u, 0x0211u, 0x030201u, 0};
  zcan_tse_read_build(&m, 0xC0C2u, Z_CMD, &rd);
  uint8_t const req[8] = {0x00, 0xC0, 0x11, 0x02, 0x01, 0x02, 0x03, 0x00};
  CHECK(m.cmd == ZCAN_TSE_READ && m.len == 8 && memcmp(m.data, req, 8) == 0);
  // central's result: own NId in DB1-2, value in DB8
  uint8_t const res[8] = {0x00, 0xC0, 0x11, 0x02, 0x08, 0x00, 0x00, 0x91};
  m = tse_rx(ZCAN_TSE_READ, Z_EVT, res, 8);
  zcan_tse_cv p = {0, 0, 0, 0};
  CHECK(zcan_tse_read_parse(&m, &p) && p.obj_nid == 0xC000u &&
        p.nid == 0x0211u && p.cfg_num == 8u && p.value == 0x91u);
  CHECK(!zcan_tse_write_parse(&m, &p));
  CHECK(!zcan_tse_buffer_read_parse(&m, &p));

  zcan_tse_cv const wr = {0xC000u, 0, 1u, 3u}; // service mode: nid 0
  zcan_tse_write_build(&m, 0xC0C2u, Z_CMD, &wr);
  uint8_t const wire[8] = {0x00, 0xC0, 0x00, 0x00, 0x01, 0x00, 0x00, 0x03};
  CHECK(m.cmd == ZCAN_TSE_WRITE && m.len == 8 && memcmp(m.data, wire, 8) == 0);
  CHECK(zcan_tse_write_parse(&m, &p) && p.nid == 0 && p.value == 3);
  m.len = 7;
  CHECK(!zcan_tse_write_parse(&m, &p));

  zcan_tse_buffer_read_build(&m, 0xC0C2u, Z_CMD, &rd);
  CHECK(m.cmd == ZCAN_TSE_BUFFER_READ && m.len == 7 &&
        memcmp(m.data, req, 7) == 0);
  p.value = 0xEE;
  CHECK(zcan_tse_buffer_read_parse(&m, &p) && p.cfg_num == 0x030201u &&
        p.value == 0);
  zcan_tse_buffer_read_build(&m, 0xC000u, Z_ACK, &wr);
  CHECK(m.len == 8 && zcan_tse_buffer_read_parse(&m, &p) && p.value == 3);
}

static void test_tse_write16(void) {
  zcan_msg m;
  zcan_tse_write16 const w = {0xC000u, 0x0211u, ZCAN_TSE_CV17_18, 0xC4D2u};
  zcan_tse_write16_build(&m, 0xC0C2u, Z_CMD, &w);
  uint8_t const wire[8] = {0x00, 0xC0, 0x11, 0x02, 0xB6, 0x06, 0xD2, 0xC4};
  CHECK(m.cmd == ZCAN_TSE_WRITE16 && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_write16 p = {0, 0, 0, 0};
  CHECK(zcan_tse_write16_parse(&m, &p) && p.cfg_num == 1718u &&
        p.value == 0xC4D2u);
  m.len = 6;
  CHECK(!zcan_tse_write16_parse(&m, &p));
}

static void test_tse_find(void) {
  zcan_msg m;
  // found report: DB1-2 of the start frame, raw address, time in 250 ms units
  uint8_t const stein[8] = {0xC2, 0xC0, 0x00, 0x11, 0x03, 0xC1, 0x2A, 0x00};
  m = tse_rx(ZCAN_TSE_FIND, Z_ACK, stein, 8);
  zcan_tse_find p = {0, 0, 0, 0};
  CHECK(zcan_tse_find_parse(&m, &p) && p.sys_nid == 0xC0C2u &&
        p.sub == ZCAN_TSE_FIND_FOUND && p.value == 0xC103u && p.time == 42u);
  zcan_tse_find_build(&m, 0x9A01u, Z_ACK, &p);
  CHECK(m.cmd == ZCAN_TSE_FIND && m.mode == Z_ACK && m.len == 8 &&
        memcmp(m.data, stein, sizeof stein) == 0);
  // start request; a short frame keeps sub
  zcan_tse_find const start = {0xC0C2u, ZCAN_TSE_FIND_START, 0, 30000u};
  zcan_tse_find_build(&m, 0xC0C2u, Z_REQ, &start);
  CHECK(m.mode == Z_REQ && m.len == 8 && m.data[2] == 0x00 &&
        m.data[3] == 0x10);
  m.len = 4;
  CHECK(zcan_tse_find_parse(&m, &p) && p.sub == ZCAN_TSE_FIND_START &&
        p.value == 0 && p.time == 0);
  m.len = 3;
  CHECK(!zcan_tse_find_parse(&m, &p));
}

static void test_tse_stock(void) {
  zcan_msg m;
  zcan_tse_stock const st = {0xC000u, ZCAN_TSE_STOCK_RESULT, 0x87654321u};
  zcan_tse_stock_build(&m, 0xC000u, Z_ACK, &st);
  uint8_t const wire[8] = {0x00, 0xC0, 0x01, 0x01, 0x21, 0x43, 0x65, 0x87};
  CHECK(m.cmd == ZCAN_TSE_FIND && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_stock p = {0, 0, 0};
  CHECK(zcan_tse_stock_parse(&m, &p) && p.uid == 0x87654321u);
  m.data[2] = 0x00; // sub 0x0100: not a stock result
  CHECK(!zcan_tse_stock_parse(&m, &p));
}

static void test_tse_logon_ctrl(void) {
  zcan_msg m;
  zcan_tse_logon_ctrl const lc = {0, ZCAN_TSE_LOGON_ONCE, 64u, 100u};
  zcan_tse_logon_ctrl_build(&m, 0xC0C2u, Z_CMD, &lc);
  uint8_t const wire[6] = {0x02, 0x00, 0x40, 0x00, 0x64, 0x00};
  CHECK(m.cmd == ZCAN_TSE_LOGON_CTRL && m.len == 6 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_logon_ctrl p = {1, 1, 1, 1};
  CHECK(zcan_tse_logon_ctrl_parse(&m, &p) && p.obj_nid == 0 &&
        p.ctrl == ZCAN_TSE_LOGON_ONCE && p.count == 64u && p.ticks == 100u);
  uint8_t const dlc8[8] = {0x00, 0xC0, 0x01, 0x02, 0x20, 0x00, 0x64, 0x00};
  m = tse_rx(ZCAN_TSE_LOGON_CTRL, Z_CMD, dlc8, 8);
  CHECK(zcan_tse_logon_ctrl_parse(&m, &p) && p.obj_nid == 0xC000u &&
        p.ctrl == (ZCAN_TSE_LOGON_NEW_SESSION | ZCAN_TSE_LOGON_FULL) &&
        p.count == 32u);
  m.len = 7;
  CHECK(!zcan_tse_logon_ctrl_parse(&m, &p));
}

static void test_tse_logon_result(void) {
  zcan_msg m;
  zcan_tse_logon_result const lr = {
    ZCAN_TSE_LOGON_RESULT_INFO, 0x091u, 0x87654321u, 0x0211u};
  zcan_tse_logon_result_build(&m, 0xC000u, Z_EVT, &lr);
  uint8_t const wire[8] = {0x12, 0x09, 0x21, 0x43, 0x65, 0x87, 0x11, 0x02};
  CHECK(m.cmd == ZCAN_TSE_LOGON_RESULT && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_logon_result p = {0, 0, 0, 0};
  CHECK(zcan_tse_logon_result_parse(&m, &p) &&
        p.ctrl == ZCAN_TSE_LOGON_RESULT_INFO && p.vendor == 0x091u &&
        p.uid == 0x87654321u && p.nid == 0x0211u);
  m.len = 7;
  CHECK(!zcan_tse_logon_result_parse(&m, &p));
}

static void test_tse_logon_assign(void) {
  zcan_msg m;
  zcan_tse_logon_assign const la = {0x0211u, 0x0091u, 0x87654321u};
  zcan_tse_logon_assign_build(&m, 0xC0C2u, Z_CMD, &la);
  uint8_t const wire[8] = {0x11, 0x02, 0x91, 0x00, 0x21, 0x43, 0x65, 0x87};
  CHECK(m.cmd == ZCAN_TSE_LOGON_ASSIGN && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_logon_assign p = {0, 0, 0};
  CHECK(zcan_tse_logon_assign_parse(&m, &p) && p.nid == 0x0211u &&
        p.vendor == 0x91u && p.uid == 0x87654321u);
  m.len = 7;
  CHECK(!zcan_tse_logon_assign_parse(&m, &p));
}

static void test_tse_gui(void) {
  zcan_msg m;
  zcan_tse_gui const g = {0x0211u, ZCAN_TSE_GUI_ZIMO, 0};
  zcan_tse_gui_build(&m, 0xC0C2u, Z_CMD, &g);
  uint8_t const wire[8] = {0x11, 0x02, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00};
  CHECK(m.cmd == ZCAN_TSE_GUI && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_gui p = {0, 0, 1};
  m.len = 4; // short request form
  CHECK(zcan_tse_gui_parse(&m, &p) && p.nid == 0x0211u &&
        p.action == ZCAN_TSE_GUI_ZIMO && p.data == 0);
  uint8_t const full[8] = {0x11, 0x02, 0x00, 0x10, 0x01, 0x02, 0x03, 0x04};
  m = tse_rx(ZCAN_TSE_GUI, Z_ACK, full, 8);
  CHECK(zcan_tse_gui_parse(&m, &p) && p.data == 0x04030201u);
  m.len = 3;
  CHECK(!zcan_tse_gui_parse(&m, &p));
}

static void test_tse_gui_progress(void) {
  zcan_msg m;
  zcan_tse_gui_progress const gp = {
    0x0211u, ZCAN_TSE_GUI_INFO_BLOCK, 0x0ABCu, 0x0DEFu, 0x55u, 0x66u};
  zcan_tse_gui_progress_build(&m, 0xC000u, Z_EVT, &gp);
  uint8_t const wire[8] = {0x11, 0x02, 0x10, 0xBC, 0xFA, 0xDE, 0x55, 0x66};
  CHECK(m.cmd == ZCAN_TSE_GUI_PROGRESS && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_gui_progress p = {0, 0, 0, 0, 0, 0};
  CHECK(zcan_tse_gui_progress_parse(&m, &p) && p.tx_count == 0x0ABCu &&
        p.rx_count == 0x0DEFu && p.bidi_crc == 0x55u && p.calc_crc == 0x66u);
  m.len = 7;
  CHECK(!zcan_tse_gui_progress_parse(&m, &p));
}

static void test_tse_gui_log(void) {
  zcan_msg m;
  zcan_tse_gui_log const gl = {0x0211u, 0x07u, 0, 0x8765u, 0x4321u};
  zcan_tse_gui_log_build(&m, 0xC000u, Z_EVT, &gl);
  uint8_t const wire[8] = {0x11, 0x02, 0x07, 0x00, 0x65, 0x87, 0x21, 0x43};
  CHECK(m.cmd == ZCAN_TSE_GUI_LOG && m.len == 8 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_gui_log p = {0, 0, 1, 0, 0};
  CHECK(zcan_tse_gui_log_parse(&m, &p) && p.num == 7 && p.state == 0 &&
        p.data1 == 0x8765u && p.data2 == 0x4321u);
  m.len = 7;
  CHECK(!zcan_tse_gui_log_parse(&m, &p));
}

static void test_tse_bidi_broadcast(void) {
  zcan_msg m;
  zcan_tse_bidi_broadcast const bb = {0x0211u, 0x03u, 0x1234u};
  zcan_tse_bidi_broadcast_build(&m, 0x9A01u, &bb);
  uint8_t const wire[5] = {0x11, 0x02, 0x03, 0x12, 0x34};
  CHECK(m.cmd == ZCAN_TSE_BIDI_BROADCAST && m.mode == Z_EVT && m.len == 5 &&
        memcmp(m.data, wire, sizeof wire) == 0);
  zcan_tse_bidi_broadcast p = {0, 0, 0};
  CHECK(zcan_tse_bidi_broadcast_parse(&m, &p) && p.nid == 0x0211u &&
        p.pin == 3 && p.data == 0x1234u);
  m.len = 4;
  CHECK(!zcan_tse_bidi_broadcast_parse(&m, &p));
}

static void test_tse_bidi_data(void) {
  zcan_msg m;
  // accessory 5, section 2, 6 groups, ID 3, data MSB first
  uint8_t const stein[8] = {0x05, 0x30, 0x02, 0x63, 0x12, 0x34, 0x56, 0x78};
  m = tse_rx(ZCAN_TSE_BIDI_DATA, Z_EVT, stein, 8);
  zcan_tse_bidi_data p = {0, 0, 0, 0, 0};
  CHECK(zcan_tse_bidi_data_parse(&m, &p) && p.nid == ZCAN_TSE_BIDI_ACC + 5u &&
        p.pin == 2 && p.len == 6 && p.id == 3 && p.data == 0x12345678u);
  zcan_tse_bidi_data_build(&m, 0x9A01u, &p);
  CHECK(m.cmd == ZCAN_TSE_BIDI_DATA && m.mode == Z_EVT && m.len == 8 &&
        memcmp(m.data, stein, sizeof stein) == 0);
  // RailCom ACK on the data channel: DB4 0x10, data 0
  uint8_t const ack[8] = {0x11, 0x02, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00};
  m = tse_rx(ZCAN_TSE_BIDI_DATA, Z_EVT, ack, 8);
  CHECK(zcan_tse_bidi_data_parse(&m, &p) && p.len == 1 && p.id == 0 &&
        p.data == 0);
  // short forms: only the used data bytes, missing bytes 0
  m.len = 4;
  CHECK(zcan_tse_bidi_data_parse(&m, &p) && p.len == 1 && p.data == 0);
  uint8_t const dlc5[5] = {0x03, 0x00, 0x01, 0x24, 0xAB};
  m = tse_rx(ZCAN_TSE_BIDI_DATA, Z_EVT, dlc5, 5);
  CHECK(zcan_tse_bidi_data_parse(&m, &p) && p.nid == 3u && p.pin == 1 &&
        p.len == 2u && p.id == 4u && p.data == 0xAB000000u);
  m.len = 3;
  CHECK(!zcan_tse_bidi_data_parse(&m, &p));
}

static void test_tse_wrong_cmd(void) {
  zcan_msg m;
  zcan_tse_cv const rd = {0xC000u, 0x0211u, 8u, 0};
  zcan_tse_read_build(&m, 0xC0C2u, Z_CMD, &rd);
  zcan_tse_write16 w;
  zcan_tse_find f;
  CHECK(!zcan_tse_write16_parse(&m, &w));
  CHECK(!zcan_tse_find_parse(&m, &f));
  m.group = ZCAN_GRP_DATA; // same cmd, other group
  zcan_tse_cv p;
  CHECK(!zcan_tse_read_parse(&m, &p));
}

int main(void) {
  test_pack_mixed_widths();
  test_id_pack();
  test_id_unpack();
  test_put();
  test_put_overflow();
  test_reader();
  test_msg_is();
  test_net_ping();
  test_net_interface_error_reply();
  test_net_interface_error_cmd_first();
  test_net_test();
  test_net_option();
  test_sys_state();
  test_sys_reset();
  test_sys_error();
  test_sys_power_source();
  test_sys_tse_error();
  test_acc_state();
  test_acc_mode();
  test_acc_port();
  test_acc_pin4();
  test_acc_data();
  test_acc_pin6();
  test_acc_track_limit();
  test_acc_pin8();
  test_acc_multi_limit();
  test_acc_signal();
  test_acc_time_diff();
  test_veh_state();
  test_veh_mode();
  test_veh_speed();
  test_veh_fx_states();
  test_veh_fx();
  test_veh_fx_mode();
  test_veh_vendor_uid();
  test_veh_active();
  test_veh_recall();
  test_veh_last_ctrl();
  test_veh_delete();
  test_veh_state_x();
  test_train_part_list();
  test_train_part_find();
  test_train_owner_set();
  test_train_owner_del();
  test_train_part_set_del();
  test_train_part_data();
  test_info_power_req();
  test_info_power();
  test_info_tse_stats();
  test_info_loco();
  test_info_bidi();
  test_info_modul();
  test_info_config();
  test_info_zack();
  test_info_config_docu();
  test_info_time_diff_cfg();
  test_put_read_u24();
  test_tse_mode();
  test_tse_info();
  test_tse_clear();
  test_tse_write_bit();
  test_tse_cv();
  test_tse_write16();
  test_tse_find();
  test_tse_stock();
  test_tse_logon_ctrl();
  test_tse_logon_result();
  test_tse_logon_assign();
  test_tse_gui();
  test_tse_gui_progress();
  test_tse_gui_log();
  test_tse_bidi_broadcast();
  test_tse_bidi_data();
  test_tse_wrong_cmd();
  return fails != 0;
}
