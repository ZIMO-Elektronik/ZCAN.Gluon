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
  return fails != 0;
}
