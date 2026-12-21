# Spec deviations

Frames where Gluon follows a device implementation instead of the ZCAN spec
(4.44 unless noted). One row per frame; **open** marks rows not yet settled.

## Group 0x00 System

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x00.0x00] State, power off | OFF = 4 | OFF = 13, OFF_LAN = 4. MX32 and MX33 send 13; MX10 acts on 1, 2, 3 and 13 only; StEin accepts 1 and 13 in a Z_CMD (other modes: BAD_PARAM) and answers a Z_REQ with 4 for an off section. **open**: 11 MinU, 12 ProgMaxI not named | MX10, MX32, MX33, StEin |
| [0x00.0x04] Power Source | Z_CMD asks, Z_EVT / Z_ACK report; modes 0x00, 0x01, 0x02 | adds 0x10 RailCom off, 0x11 RailCom on (Z_EVT). Mode 0x02 has two names: AUX_OFF (12V/32V off) and BUS_OFF (CAN bus off, update mode). No device answers a Z_CMD: MX10, MX32 and MX33 handle Z_EVT / Z_ACK only, StEin answers NOTIMPLEM. **open**: which meaning of 0x02 holds | MX10, MX32, MX33, StEin |
| [0x00.0x10] System Error | Z_EVT only | any mode | StEin sends Z_ACK |

## Group 0x01 Accessory

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x01.0x05] Data, vehicle counts (type 0x0E, 0x0F) | DLC 8 | DLC 6 | StEin |
| [0x01.0x07] Track Limit | 4.41-4.43: LocoReq; 4.44: "Auto Speed", Limit bit 7 active, bits 4-5 direction | Track Limit layout, DB8 = HLU index * 2, no direction | StEin |
| [0x01.0x09] Multi Limit | DLC 7 / 8, table holds 5 bytes | DLC 5 in every mode; Z_REQ carries DB4-5 too | StEin |

## Group 0x02 Vehicle

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x02.0x00] State reply | DB3-4 flags, DB5-6 CtrlNId, DB7-8 CtrlTick; second layout speed/F0-15/F16-31 | DB3 train, DB4-5 flags (raw), DB6 ctrl_sec (256 ms), DB7-8 ctrl_nid; no second layout | MX10, TS |
| [0x02.0x01] Mode | DLC 5 | DLC 8, DB6-7 train_nid; parse takes DLC 5. MX10 reads DB1-5 of a Z_CMD and ignores train_nid | MX10 CAN |
| [0x02.0x02] Speed | CMD DLC 6 | DLC 8, DB7-8 master_nid; parse takes DLC 6 and 4. MX10 reads DB1-4 of a Z_CMD and ignores div and master_nid | MX10 CAN |
| [0x02.0x02] Speed word bits 13 / 14 | shunting / manual (appendix) | not named; set via Sx 2 / Sx 1 | MX10 |
| [0x02.0x03] Fx states | DLC 6, F0 = DB3 bit 7 | DLC 8 + master_nid, F0 = DB3 bit 0; parse takes DLC 6 | MX10, MX33, TS |
| [0x02.0x05] Sx 3 east/west | 0 / 1 / 2 | **open**: MX33 also sends 3 (init) and bit 2 = inverse | MX33 |
| [0x02.0x08] Fx mode | not in spec | **open**: group u16 + modes u32; MX33, Arduino and the MX10 CAN reply use group u8 + 40 bits | MX10 LAN |
| [0x02.0x0C] Vendor UId | not in spec | nid, vendor, uid; DLC 8 in every mode | MX10 |
| [0x02.0x10] Active modes | 0x00, 0x01, 0x10, 0xAA, 0xD1 | adds 0x08 LAN, 0x55 net ack | MX10 |
| [0x02.0x11] Recall | Z_ACK | Z_CMD | MX10, MX33, TS |
| [0x02.0x12] Last Controller reply | Z_CMD | any mode but Z_REQ. MX10 sends Z_ACK with type 0 (for vehicles from XNet, Z10, RoCo LAN) and does not answer a Z_REQ | MX10 sends Z_ACK |
| [0x02.0x14] Delete | DLC 4 (fields need 8 / 6) | Z_CMD DLC 8 with check, replies DLC 6; error codes 0xFF01, 0xFF12, 0xFF13. **open**: no CAN firmware handles it: MX10 has no table row, the MX33 Z_CMD handler is empty; MX33 sends the Z_CMD | MX33 (sender), Arduino defines |
| [0x02.0x20] State X | not in spec | Z_REQ DLC 2 | MX10 |

## Group 0x05 Train

The spec text for this group is the same in 4.42 and 4.44.

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x05.0x01] Part List reply | DLC 7 (fields need 8) | DLC 8; flags bit 7 = part reversed | MX10, MX32, MX33 |
| [0x05.0x02] Part Find reply | DLC 6 (fields need 8); DB7-8 State u16 per "Train Status Bits": bits 15-8 owner train number, bit 7 reversed, bits 6-0 speed | DLC 8: DB7 owner_num, DB8 bit 0 reversed, bits 1-7 speed %; no train: DB3-8 0xFFFF | MX10, MX32, MX33 |
| [0x05.0x03] Owner Change | Z_EVT and Z_ACK; flag values not given | Z_CMD and Z_ACK (parse takes any mode); flag 1 = init, 2 = done | MX10, MX32, MX33 |
| [0x05.0x04] | Train Create (table shows Cmd 0x05) | Owner Delete: DLC 2, owner NId; deletes all trains of the owner. Create not implemented | MX10, MX32, MX33 |
| [0x05.0x05] Part Head | Z_REQ / Z_EVT / Z_ACK | not implemented, no device uses it. Part Data type 0x01 "head" is defined, but has no handler | MX10, MX32, MX33 |
| [0x05.0x08] Part Set | CMD DLC 4 (train, decoder), ACK DLC 6 + State u16, 0xFFFF = unknown decoder | DLC 8: + owner_nid, owner_num, state u8. CMD train 0 = new train, state bit 7 = reversed. Reply train 0xFFFF = rejected, state 0xFF = failed | MX10, MX32, MX33 |
| [0x05.0x09] Part Data | Type u16 DB5-6; types 0x0002 owner NId, 0x0003 owner train number, 0x0010 reversed, 0x0011 speed, 0x10nn functions (not implemented) | Type u8 DB5; DB6 = 0 in Z_REQ (so DB5-6 still reads as u16 type), DB6 = owner_num for type 0x02 in other modes. Types 0x02 owner (NId + owner_num), 0x04 code, 0x10 reversed (value bit 0), 0x11 speed; no type 0x03. Reply value 0xFFFF = failed | MX10, MX32, MX33 |
| [0x05.0x0F] Part Delete | DLC 6: CMD DB5-6 = 0, ACK DB5-6 State u16 | DLC 8, same layout as Part Set; reply state 0 = done, 0xFF = failed | MX10, MX32, MX33 |

## Group 0x06 Track Signal Engine

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x06.0x00] Track Mode | Z_REQ DLC 2, Z_CMD DLC 4, reply DLC 4 with voltage / current; modes 0 leave, 1 enter service mode | Z_REQ DLC 3 (nid, pin), other modes DLC 8; parse takes DLC 4. Mode = power mode (0 run, 1 SSP0, 4 service, 9 service refused). Reply nid = owner of service mode, 0 = none. MX10 enters on any mode ≠ 0, ignores the pin, reports leaving with mode 1 and refusal with mode 9 and 0xFFFF / 0xFFFF. MX10 ends a find with a Ctrl-layout frame on cmd 0x00 (Z_ACK `FF FF 00 00 00 00 00 00`); it parses as nid 0xFFFF, mode 0. **open**: [0x06.0x01] Control not implemented, no device uses it | MX10, MX32, MX33 |
| [0x06.0x02] Info / Error | ObjNId, Pin, 0, InfoCode, InfoData; codes 0x1001..0x1003, 0x8100 busy, 0xF000..0xF300 | DLC 8: nid (vehicle, 0 in service mode), cfg_num 24 bit, code u16, DB8 0. Code list of the central: 0x1001..0x1023 init / power, 0x2x00, 0x3x00, 0x4x00 \| n packet sent, 0x5000 \| value, 0x8200 busy, 0xF001..0xF280 errors; mask 0xF00F keeps the low nibble, so a switch on it misses 0x3001..0x300F. **open**: MX33 uses other values for the same names (0x1000 init, 0x1001..0x1004 power / ok / idle / reset, 0x8100..0x8300 busy, 0xF001 CV number), so it misreads 0x8200 and 0x1021 | MX10, MX32 |
| [0x06.0x04] Prog Clear | DLC 4 (fields need 6) | DLC 6; options 0x1000 = all. MX10 does not reply and ignores options | MX10, MX32, MX33 |
| [0x06.0x06] Write Bit | table shows group 0x16, cmd 0x09, DLC 9; bit code: bit 0 value, bits 1-3 bit number | DLC 8: obj_nid, nid, cfg_num 24 bit, DB8 low nibble bit, high nibble value. **open**: no device sends it; MX10 handles it and reports the result as a Read Z_EVT | MX10 |
| [0x06.0x08] Read | heading shows [0x16.0x08] (LAN: CfgNum u32, reply DLC 10) | DLC 8: obj_nid, nid (0 = service mode), cfg_num 24 bit, value; parse takes DLC 7 (value 0). Reply: obj_nid = central; Z_EVT on the main track, Z_ACK in service mode | MX10, MX32, MX33 |
| [0x06.0x09] Write | heading shows [0x16.0x09] (LAN: CfgNum u32, DLC 9) | as Read, DLC 8 required. **open**: MX32 also parses a DLC 7 Z_EVT (nid, cfg_num, DB6 skipped, value DB7); no sender found | MX10, MX32, MX33 |
| [0x06.0x0D] Write16 | heading shows [0x06.0x0E], table 0x0D without fields | DLC 8: obj_nid, nid, cfg_num u16 (1718 = CV17/18, 3132 = CV31/32), value u16. MX10 also takes 17 and 31, answers with Info 0x1004 and reports the result as a Write Z_EVT | MX10, MX32, MX33 |
| [0x06.0x0E] Buffer Read | not in spec; heading [0x06.0x0E] is Write16 | layout of Read; Z_CMD DLC 7 (no value). MX10 answers with a Read. The spec heading shows this code until it moves to 0x0D | MX10, MX32, MX33 |
| [0x06.0x10] Find | no fields | DLC 8 in any mode: sys_nid, sub, value u16, time u16; parse takes DLC 4. Subs 0x1000 start (0x0010 old), 0x1001 progress, 0x1100 found, 0x1FFF end, 0x0100..0x010F stock search, 0x0180 / 0x0181 ZACK. Stock result 0x0101: uid u32 in DB5-8 (`zcan_tse_stock`). StEin reports a find as Z_ACK with DB1-2 of the start frame (the asker's NId; the StEin NId for a start addressed to StEin) and the raw address (not masked); MX10 sends its own NId and address & 0x3FFF. MX32 sends Z_CMD, MX33 Z_REQ. StEin takes any 0x06 Z_REQ / Z_CMD whose DB1-2 is its NId as a find | StEin, MX10, MX32, MX33 |
| [0x06.0x11] Logon Control | DLC 8 with SysNId; actions 0x0100..0x0102; count 0 = 64 | DLC 6: ctrl, count, ticks; parse also takes DLC 8 with obj_nid in front. Ctrl 0 stop, 1 full, 2 once, 0x0200 new session, 0x0800 active, 0x1000 assigned, 0x0010 assign accepted, 0x8FFF error | MX10, MX32, MX33 |
| [0x06.0x12] Logon Result | DB1-2 ctrl in bits 12-15, vendor bits 0-11; DB3-4 nid; DB5-8 UID; ctrl 0 / 1 | DB1-2 ctrl bits 0-3, vendor bits 4-15; DB3-6 UID; DB7-8 nid. Ctrl 1 logon answer, 2 short info | MX10, MX32, MX33 |
| [0x06.0x13] Logon Assign | table shows cmd 0x12 | DLC 8 in every mode: nid, vendor u16, UID | MX10, MX33 |
| [0x06.0x14] Decoder GUI | DLC 4; actions 0x0100, 0x0101, 0x0201; errors 0xF000, 0xF001, 0xF010, 0xF011 | DLC 8, data u32 (0 on CAN); parse takes DLC 4. Actions 0x1000 ZIMO, 0x4001 RCN-218 block a; status 0x8001, 0x8002, 0x8FFF, errors 0xF000..0xF104. MX33 sends DLC 4 and 0x8001 (`ZCAN_TSE_GUI_WAIT_DATA`) for block a. **open**: MX33 also sends action 0x4000 | MX10, MX32, MX33 |
| [0x06.0x15] GUI Progress | table shows cmd 0x14 | DLC 8: nid, type, tx_count / rx_count 12 bit each in DB4-6, bidi_crc, calc_crc. **open**: no device sends it on CAN; MX33 reads type 0x04 as block and 0x10 as check ok | MX32, MX33 |
| [0x06.0x16] GUI Log | sent only after activation | DLC 8: nid, num, state, data1 (upper half), data2 (lower half). MX10 always sends it. MX33 reads the same byte positions with other meanings (nid, receive count, type, chunk 1, chunk 2) | MX10 |
| [0x06.0x1D] BiDi Raw Broadcast | DLC 5, data byte order not given | data big-endian (DB4 high byte). **open**: no device sends it | StEin |
| [0x06.0x1E] BiDi Raw Data Channel | same | same; DB5-8 big-endian. Accessory nid = 0x3000 + address (9 bit), 0x3200 + address (11 bit). StEin sends a RailCom ACK as 0x1E with DB4 0x10, data 0 (spec: 0x1F). Z21 detector sends DLC 4..8 with only the used data bytes (ACK DLC 4), DB4 high nibble = (data bits + 3) / 4 (8 for 36 bit; spec and StEin: bits / 6), no accessory offset; parse takes DLC 4..8 | StEin, MX10, Z21 detector |

## Group 0x08 Info / Config

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x08.0x00] Power Info, status | bit 3 power supply; mode 1 SSP, 2 service, 4 decoder update, 5 sound; bit 10 ZACK, 11 RailCom, 12 mfx | bit 3 overtemperature; mode 1 SSP0, 2 SSPE, 4 service, 5 update, 6 sound, 8 error, 9 error in service mode; bit 8 RailCom; no ZACK / mfx bit | MX10 (StEin sends 0) |
| [0x08.0x00] Power Info, pin and units | pin 1 = track 1, 2 = track 2, 3.. = booster | **open**: pin raw. StEin uses the Z_REQ pin as the index of its current channel and echoes it in the reply; the voltage is module-wide. MX10 (TRACKS=2) reads the Z_REQ pin 0-based and replies index + 1. Voltage and current raw, unit open: StEin current mA, voltage overflows (mV * 1000); MX10 mV and mA in both builds (TRACKS=1 and 2) | StEin, MX10 |
| [0x08.0x02] Track Signal Statistics | not in spec | DLC 8: nid, type, tx_count, rx_count per second; type 0 = DCC / BiDi. Z_EVT every second; Z_REQ not answered | MX10 |
| [0x08.0x04] Loco Info | DLC 6; Z_ACK answers Vehicle Active | DLC 8, DB7-8 = 0; parse takes DLC 6. Sent as Z_EVT after Vehicle Active; Z_REQ not answered on CAN | MX10 |
| [0x08.0x05] BiDi Info, request | DLC 4 (fields need 6); table shows cmd 0x04 | Z_REQ DLC 6: src_nid, nid, type | MX10 |
| [0x08.0x05] BiDi Info, reply | DataH / DataL; level type 0x0400 | data u32; level 0x0400 + container 0..11; no value = 0xFFFFFFFF. **open**: MX32 reads DB5-6 only, so tilt / curve loses its upper half | MX10 |
| [0x08.0x06] ZACK Info | Z_ACK DLC 6; table shows cmd 0x04 | DLC 6 in every mode; types 0x0100 scan, 0x0200 loco. No device sends it | MX33 |
| [0x08.0x08] Module Info, types not in spec | – | 18 / 19 HW / SW version of the central's radio module, 128 IP address, 200 run time (MX10); 101 module mode, 800 options, 801 / 802 outputs, 811 inputs (MX32 requests and decodes them; no sender found) | MX10, MX32 |
| [0x08.0x08] Module Info, radio counts (types 12, 13) | bytes 1-2 master tick, bytes 3-4 count | count in bits 0-15. **open**: no sender found | MX32 |
| [0x08.0x08] Module Info, modes | Z_REQ DLC 4, Z_CMD and Z_ACK DLC 8 | also Z_EVT (type 20 when the module number changes); parse takes a DLC 6 form: type, value, module = sender | StEin, MX32, MX33 |
| [0x08.0x08] Module Info, types | type 100: 0x9001 / 0x9002 StEin | type 100: 0x9003 StEin, 0x9013 StEin light. Add-on value: type << 16, current << 8, count | StEin |
| [0x08.0x08] Module Info, clock date / time (types 5, 6) | type 6: hour, minute, second, 0 (bytes) | same. **open**: write mode: MX10, MX32 and MX33 take Z_CMD; StEin takes Z_ACK only and answers a Z_CMD with Interface Error READONLY. Type 6 format: MX33 replies `__tTime` (ms 12 bit, second << 12, minute << 18, hour << 24); MX32 and MX33 decode `__tTime`; MX10, MX32 and MX33 read a Z_CMD time as `__tTime`; MX10 on LAN reads a Z_CMD second at bit 10 | StEin, MX10, MX32 |
| [0x08.0x08] Module Info, active config | 0x0201..0x0203 | same. **open**: MX33 defines 901..903; no code uses them | StEin, MX10, MX32 |
| [0x08.0x08] Module Info, unknown type | not given | **open**, not part of the layout: StEin sends Interface Error NOTIMPLEM, MX10 value 0, MX32 and MX33 value 0xFFFFFFFF | – |
| [0x08.0x0C] Module Config Docu | text only, no table | DLC 8 in every mode: nid, cmd u16, tag u32; cmd 0x0001 = next tag; tag 0, 0xFFFFFFFF or a repeated tag ends the list. **open**: no device in the sources answers on CAN | MX32, MX33 |
| [0x08.0x10]..[0x08.0x14] Signal config | tables show group 0x07, 0x14 shows cmd 0x13 | not implemented, no device uses them. MX10 defines 0x10 / 0x11 for debug; no code uses them | – |

## Group 0x0A Network

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x0A.0x00] Ping | Z_REQ, Z_EVT; DB7-8 session | request parse also takes Z_CMD (MX10 treats it as Z_REQ); answer parse takes Z_EVT and Z_ACK, and the DLC 0 form (ZIMO app on LAN, fields 0). StEin answers every Z_REQ with Z_ACK, whatever DB1-2 holds; MX32 and MX33 answer with Z_ACK; MX10 answers with Z_EVT, and only for DB1-2 in 0xC000..0xC0FF; the detector does not answer. DB7-8 holds the module number (StEin), the session (MX32) or 0 (detector). MX10 sends Z_REQ to group NIds 0xC300 / 0xD000, and its Z_EVT type alternates between the device type and 0x0100 | StEin, MX10, MX32, MX33, detector, ZIMO app |
| [0x0A.0x02] Test | Z_CMD / Z_ACK DLC 8: target NId, counter, timestamp | same; parse also takes the short answer: 0x0A.0x0F Z_ACK DLC 4 (requester NId, counter), timestamp 0. MX10 sends that short answer, with no target check. MX32 and MX33 wait for a 0x02 Z_ACK and read DB1-4 only. No device sends the Z_CMD. **open**: no build for the short answer | Spec; MX10, MX32, MX33 |
| [0x0A.0x06], [0x0A.0x07] Port Open / Close | 0x0A.0x06 named in the LAN section; only 0x1A.0x06 defined | not implemented: LAN only (0x1A.0x06 / 0x07) | MX10, MX33, ZIMO app |
| [0x0A.0x08] Sys Info | not in spec | not implemented: radio module to its own central or cab only (DB1-2 type 8 HW / 9 SW, DB3-6 version) | MX10, MX32, MX33 |
| [0x0A.0x0A] Interface Option | type 0 bits: 0 long datagrams, 1 lock logic, 2 routes, 16 MX9 train numbers "0", 17 full power message | type 0 bits: 0 long datagrams, 1 programming enable, 2 programming info, 3-7 object list, 8 deleted objects, 21 Fx info, 22 GUI on save, 23 stop on link loss, 24 debug, 28-31 Port Open ACK version. Parse also takes DLC 6 (value u16). App codes add 0x0101 ZIMO app / MoBa Tool and 0x52320467 ZCS. **open**: no device handles it on CAN; MX10 handles it on LAN only and does not send the Z_ACK; type 0x10 filter defined, unused | MX10 LAN |
| [0x0A.0x0F] Interface Error | Z_ACK; DB3 group, DB4 cmd | default DB3 group, DB4 cmd; the `_cmd_first` build and parse use DB3 cmd, DB4 group (StEin, detector). Build takes Z_ACK or Z_EVT, parse accepts both (MX32 sends Z_EVT on a reply timeout, value 0xF0000000 \| data). The detector puts its module number in DB1-2 when it is not logged in to an MX10, and swaps NOTIMPLEM (0xFFFE) and BAD_PARAM (0xFFFF). MX10 does not send it on CAN. StEin and the detector drop unknown 0x0A cmds without an error reply. **open**: the frame does not show its order; the caller picks the function per sender | Spec; StEin, detector, MX32 |
| [0x0A.0x10] RF Connect | DB1 task, DB2 channel | not implemented: radio module link only. MX10 and MX33 send DB1 channel, DB2 task; task 0x10 connect (no region nibble), 0xF0 disconnect; ACK u16 0x8001 = error | MX10, MX33 |
| [0x0A.0x11] RF State | Z_REQ and reply, task u16, value u16 | not implemented: radio module link only. Task 0x10 buffer state arrives as Z_CMD. **open**: MX32 and MX33 also read 0x11 Z_EVT / Z_ACK from other senders as "Z21 Sys Info" (DB1-2 type, value DB3-4 << 16 \| DB5-6); sender unknown | MX10, MX32, MX33 |
| [0x0A.0x12] WLan Info / RF Wait | not in spec | not implemented: radio module link only | MX33 |
| [0x0A.0x18]..[0x0A.0x1B] MiWi repeat | not in spec | not implemented: MX33 receives them, no device sends them | MX33 |
