# Spec deviations

Frames where Gluon follows a device implementation instead of the ZCAN spec
(4.44 unless noted). One row per frame; **open** marks rows not yet settled.

## Group 0x00 System

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x00.0x00] State, power off | OFF = 4 | **open**: header still has OFF = 4. On CAN devices send 13 (4 is the LAN value); also 11 MinU, 12 ProgMaxI | StEin, MX10 |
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
| [0x02.0x01] Mode | DLC 5 | DLC 8, DB6-7 train_nid; parse takes DLC 5 | MX10 CAN |
| [0x02.0x02] Speed | CMD DLC 6 | DLC 8, DB7-8 master_nid; parse takes DLC 6 and 4 | MX10 CAN |
| [0x02.0x02] Speed word bits 13 / 14 | shunting / manual (appendix) | not named; set via Sx 2 / Sx 1 | MX10 |
| [0x02.0x03] Fx states | DLC 6, F0 = DB3 bit 7 | DLC 8 + master_nid, F0 = DB3 bit 0; parse takes DLC 6 | MX10, MX33, TS |
| [0x02.0x05] Sx 3 east/west | 0 / 1 / 2 | **open**: MX33 also sends 3 (init) and bit 2 = inverse | MX33 |
| [0x02.0x08] Fx mode | not in spec | **open**: group u16 + modes u32; MX33, Arduino and the MX10 CAN reply use group u8 + 40 bits | MX10 LAN |
| [0x02.0x0C] Vendor UId | not in spec | nid, vendor, uid; DLC 8 in every mode | MX10 |
| [0x02.0x10] Active modes | 0x00, 0x01, 0x10, 0xAA, 0xD1 | adds 0x08 LAN, 0x55 net ack | MX10 |
| [0x02.0x11] Recall | Z_ACK | Z_CMD | MX10, MX33, TS |
| [0x02.0x12] Last Controller reply | Z_CMD | any mode but Z_REQ | MX10 sends Z_ACK |
| [0x02.0x14] Delete | DLC 4 (fields need 8 / 6) | Z_CMD DLC 8 with check, replies DLC 6; error codes 0xFF01, 0xFF12, 0xFF13 | MX33, Arduino defines |
| [0x02.0x20] State X | not in spec | Z_REQ DLC 2 | MX10 |

## Group 0x0A Network

| Frame | Spec | Gluon | Follows |
|---|---|---|---|
| [0x0A.0x00] Ping | Z_REQ, Z_EVT | also Z_ACK answering a Z_REQ | StEin |
