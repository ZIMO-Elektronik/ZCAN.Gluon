# ZIMO CAN Protokoll

Portable C99 library for the ZIMO ZCAN protocol. Hardware-, driver- and OS-independent.

**Work in progress.** Frame layouts follows ZIMO device implementations, not ZCAN spec. Will be resolved with upcoming ZCAN version.

Verbatim from the specification by Mike F. Schwarzer. Original: <a href="Zimo%20CAN%20Protokoll%204.42.pdf">PDF</a>.

## Wichtige Hinweise

Diese Beschreibung enthält bereits geprüfte, noch ungeprüfte und geplante Datagramme.

Zwecks Unterscheidung werden Farben verwendet:

Alle normal/schwarz geschriebenen Datagramme sind durch das MX32 und eine interne PC Testsoftware geprüft und funktionieren gemäß dieser Dokumentation.

<span style="color:#C0504D">Alle rot geschriebenen Angaben sind geplante/vorbereitete Datagramme, welche derzeit noch nicht oder fehlerhaft implementiert sind.</span>

<span style="color:#5B9BD5">Ausnahme davon sind nur jene Datagramme und System Verhalten, welche in der ÖFFENTLICHEN Doku bekanntgeben sind.</span>

<span style="color:#5B9BD5">Alle blau geschrieben Texte sind in dieser Dokumentation neu hinzugekommen.</span>

<span style="color:#70AD47">***Alle grün kursiv beschrieben Funktionen sind in Planung!!***</span>

### LAN Verbindung

Ab MX10 Version 1.18.0090 stellt das MX10 auch eine Ethernet/LAN Schnittstelle zur Kommunikation zur Verfügung. Die Version 4.00 des Schnittstellen Protokolls enthält einen ersten Entwurf, wie diese zu nutzen ist.

## Übersicht:

Das derzeit genutzte ZIMO CAN Protokoll ist mittlerweile ziemlich alt (\> 10Jahre) und historisch gewachsen. Daher ist es kaum möglich, dieses Protokoll an neue Anforderungen anzupassen. Aus diesem Grunde werden die Geräte der Zs Serie (2010) parallel zum derzeitigen CAN Protokoll (ZCAN10) ein neues erweitertes Protokoll verwenden.

Das MX10 unterstützt beide Protokolle an seinen beiden CAN Buchsen.

Wobei die mit ZIMO beschrifteten CAN Buchsen Default mäßig das ‚alte‘ Protokoll nutzen, die Fremdgeräte Buchse das neue CAN Protokoll. Dies kann aber im MX10 Menu jederzeit nach Bedarf geändert werden.

## ZCAN20 Layer-7 Definition

Damit aber eine Modellbahn tatsächlich gesteuert werden kann, muss auch ein Layer-7 (Application/Anwendung) definiert werden.

Die Layer-7 Definition enthält die Definition der 29Bit ID's und der 8 Datenbytes. Damit ein solches CAN Protokoll einwandfrei funktioniert, muss sichergestellt werden, dass die 29Bit ID's des CAN Busses systemweit eindeutig ist. Zusätzlich ist zu bedenken, dass praktisch alle CAN Controller die CAN ID maskieren und/oder Filtern können. Durch einen geschickten Aufbau der CAN ID's ist es also möglich alle CAN Nachrichten so zu filtern, dass das jeweilige Gerät nur jene Nachrichten verarbeiten muss, welche tatsächlich relevant sind. Ein Weichendecoder bekommt so beispielsweise 'Lok Befehle' gar nicht mit. Umgekehrt braucht sich ein Booster nicht um 'Schaltbefehle' kümmern.

## Wesentliche Begriffe:

Im Folgenden werden einige in dieser Anleitung genutzten Begriffe beschrieben.

### Der Begriff Object:

Im Folgenden wird häufig der Begriff 'Object' verwendet. Unter diesem Begriff kann man sich jegliches 'adressierbare' Ding auf einer Modellbahnanlage vorstellen. Konkret ist es also vorerst unerheblich, ob es sich um ein Fahrzeug, eine Weiche oder einem USB Stick handelt. Wichtig ist nur, dass solch ein Objekt im aktiven System eindeutig Identifizierbar ist und einige wenige Basiseigenschaften (Properties).

Naturgemäß verfügen konkrete Objekte neben Ihren Core Properties auch über ‚eigene‘ Properties, welche eben nur für dieses eine Objekt Gültigkeit haben.

Aus historischen Gründen ist es notwendig zwischen 'Legacy Objects' und ZCAN20 Objects zu unterscheiden. Legacy Objects (DCC Lok /Weichen Decoder, ...) haben keine eigene UID und Ihre Properties sind meist über unterschiedliche CV's verteilt, bzw. teilweise nicht vorhanden. ZCAN20 (aber auch ESU/Märklin) Objects haben eine eindeutige UID und auch die notwenigen Basis Properties. Damit auch herkömmliche Decoder und Geräte genutzt werden können, muss es ein 'Verwaltungssystem' geben, welches durch Berechnung, gespeicherte Konfigurationen, etc. dem restlichen System gegenüber ZCAN20 Objekte simuliert. Dadurch verhalten sich auch 'alte/herkömmliche' Decoder und andere Geräte nach außen hin wie ZCAN20 Objects.

### Der Begriff UId:

Im Sinne des ZIMO Systems ist eine UId eine 32 Bit Zahl, welche über alle ZIMO Systemgeräte hinweg eindeutig ist.

Jedes ZCan 2.x Gerät sendet diese UId im Ping Event, womit der Zusammenhang zwischen UId und NId hergestellt wird.

### Der Begriff NId:

Da im CAN System jedes Datagramm eindeutig sein muss, erfüllt die 16 Bit NId hauptsächlich diese Aufgabe.

Darüber hinaus ist sie auch eine deutliche Vereinfachung zur eindeutigen Identifizierung von Fahrzeugen und Modul Nummern. Typischerweise besteht so eine NId immer aus der jeweiligen Adresse/Modul Nummer und einem Offset Wert.

Anhand des Offset Wertes kann auch leicht die jeweilige Klasse abgeleitet werden. Eine exakte Auflistung befindet sich im Abschnitt ‚Translate Tabelle für Legacy Devices‘.

### Der Begriff Pin:

Unter Pin ist EIN Anschluss eines Moduls, Decoders zu verstehen. Dies kann EIN Schienenausgänge der Zentrale/Boosters sein, EIN Gleisabschnitt, EIN Schaltausgang (z.B.: für Weichen) oder EIN Eingang (z.B.: Balisen) sein. Da das Protokoll ja einen abstrakten Transportlayer (Siehe ISO Layer Definition) obliegt die physische Realisierung den jeweiligen Endgeräten und ist auch in deren Detailbeschreibung zu finden.

### Der Begriff Port:

Ports haben nur den Zweck mehrere Pins (=Anschlüsse), sofern möglich, mit einer Abfrage einzulesen. Ports als solches können keine Stellbefehle übermitteln.

Man kann sich ein Port vorstellen wie früher die Parallel Ports an einem PC. Dort waren

25 Pins in einem Stecker (eben dem Parallel Port) zusammengefasst.

## Translate Tabelle für Legacy Devices:

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 10%" />
<col style="width: 13%" />
<col style="width: 13%" />
<col style="width: 13%" />
<col style="width: 48%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>UID Word1</strong></th>
<th style="text-align: center;"><strong>UID Word2 Min.</strong></th>
<th style="text-align: center;"><strong>UID Word2 Max</strong></th>
<th style="text-align: center;"><strong>Verfügbare Adressen</strong></th>
<th></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x27FF</td>
<td style="text-align: right;">10240</td>
<td>DCC Loks</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x2800</td>
<td style="text-align: right;">0x28FF</td>
<td style="text-align: right;">256</td>
<td>MM1/MM2 Loks</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x2900</td>
<td style="text-align: right;">0x2EFF</td>
<td style="text-align: right;">3072</td>
<td>Frei [1]</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x2F00</td>
<td style="text-align: right;">0x2FFF</td>
<td style="text-align: right;">256</td>
<td>Multitraktionen</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x3000</td>
<td style="text-align: right;">0x31FF</td>
<td style="text-align: right;">512</td>
<td>DCC ‚Basic‘ Zubehördecoder</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x3200</td>
<td style="text-align: right;">0x39FF</td>
<td style="text-align: right;">2058</td>
<td>DCC ‚eXtended‘ Zubehördecoder</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x3A00</td>
<td style="text-align: right;">0x3DFF</td>
<td style="text-align: right;">1024</td>
<td>MM1 Zubehördecoder</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x4000</td>
<td style="text-align: right;">0x43FF</td>
<td style="text-align: right;">1024</td>
<td>S88 Rückmelder</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x4400</td>
<td style="text-align: right;">0x45FF</td>
<td style="text-align: right;">1024</td>
<td>X-Net Decoder</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x4600</td>
<td style="text-align: right;">0x47FF</td>
<td style="text-align: right;">1024</td>
<td>X-Net FeedBack</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x4800</td>
<td style="text-align: right;">0x48FF</td>
<td style="text-align: right;">256</td>
<td>StEin I2C eXtender</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x4900</td>
<td style="text-align: right;">0x49FF</td>
<td style="text-align: right;"></td>
<td>Frei [2]</td>
</tr>
<tr>
<td colspan="5" style="text-align: center;"><strong>ZIMO Gerätegeneration 1</strong></td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5000</td>
<td style="text-align: right;">0x503F</td>
<td style="text-align: right;">64</td>
<td>MX1</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5040</td>
<td style="text-align: right;">0x507F</td>
<td style="text-align: right;">64</td>
<td>MX8 Module, Channel 1</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5080</td>
<td style="text-align: right;">0x50BF</td>
<td style="text-align: right;">64</td>
<td>MX9 Module, Channel 1</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x50C0</td>
<td style="text-align: right;">0x50CF</td>
<td style="text-align: right;">16</td>
<td>CSA Module</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x50D0</td>
<td style="text-align: right;">0x50DF</td>
<td style="text-align: right;">16</td>
<td>MX31</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5100</td>
<td style="text-align: right;">0x513F</td>
<td style="text-align: right;">64</td>
<td>MX8 Module, Channel 2</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5140</td>
<td style="text-align: right;">0x517F</td>
<td style="text-align: right;">64</td>
<td>MX9 Module, Channel 2</td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x5800</td>
<td style="text-align: right;">0x5800</td>
<td style="text-align: right;">128</td>
<td>I2C eXtender, Unterscheidung siehe SubCmd</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x5A00</td>
<td style="text-align: right;">0x5AFF</td>
<td style="text-align: right;">256</td>
<td>Blockstellen</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td colspan="5" style="text-align: center;"><strong>ZIMO System Database</strong></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x6000</td>
<td style="text-align: right;">0x60FF</td>
<td style="text-align: right;">256</td>
<td>Panels / GBS / Stellwerke</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x6100</td>
<td style="text-align: right;">0x63FF</td>
<td style="text-align: right;">768</td>
<td>Routes (Fahrstraßen)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x6400</td>
<td style="text-align: right;">0x65FF</td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x6600</td>
<td style="text-align: right;">0x66FF</td>
<td style="text-align: right;">256</td>
<td>Sound Projects</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x6700</td>
<td style="text-align: right;">0x7FFF</td>
<td style="text-align: right;"></td>
<td>RESERVIERT</td>
</tr>
<tr>
<td colspan="5" style="text-align: center;"><strong>mfx Adressen</strong></td>
</tr>
<tr>
<td style="text-align: right;">0x0000</td>
<td style="text-align: right;">0x8000</td>
<td style="text-align: right;">0xBFFF</td>
<td style="text-align: right;">16384</td>
<td>Mfx Loks</td>
</tr>
<tr>
<td colspan="5" style="text-align: center;"><strong>ZIMO CAN 2.xx Geräte (Auch von nicht ZIMO-Herstellern)</strong></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xC000</td>
<td style="text-align: right;">0xC0FF</td>
<td style="text-align: right;">256</td>
<td>MX10 Zentralen</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xC100</td>
<td style="text-align: right;">0xC1FF</td>
<td style="text-align: right;">256</td>
<td>MX10 Booster</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xC200</td>
<td style="text-align: right;">0xC2FF</td>
<td style="text-align: right;">256</td>
<td>Spezialgeräte (IF, ....)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xC300</td>
<td style="text-align: right;">0xC3FF</td>
<td style="text-align: right;">256</td>
<td>Fahrpulte</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xC400</td>
<td style="text-align: right;">0xC4FF</td>
<td style="text-align: right;">256</td>
<td>MX32 Funkmodule</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xD000</td>
<td style="text-align: right;">0xDFFF</td>
<td style="text-align: right;">4096</td>
<td>Module</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xE000</td>
<td style="text-align: right;">0xEFFF</td>
<td style="text-align: right;">4096</td>
<td>Objekte</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0xF000</td>
<td style="text-align: right;">0xFFFF</td>
<td style="text-align: right;">4096</td>
<td>Files</td>
</tr>
</tbody>
</table>

### Tabelle StEin Modul Nummern:

 

| **StEin Nr.** | **NId** | **StEin Nr.** | **NId** | **StEin Nr.** | **NId** | **StEin Nr.** | **NId** |
|---:|:--:|---:|:--:|---:|:--:|---:|:--:|
| 0 | 0xD000 | 1 | 0xD001 | 2 | 0xD002 | 3 | 0xD003 |
| 4 | 0xD004 | 5 | 0xD005 | 6 | 0xD006 | 7 | 0xD007 |
| 8 | 0xD008 | 9 | 0xD009 | 10 | 0xD00A | 11 | 0xD00B |
| 12 | 0xD00C | 13 | 0xD00D | 14 | 0xD00E | 15 | 0xD00F |
| 16 | 0xD010 | 17 | 0xD011 | 18 | 0xD012 | 19 | 0xD013 |
| 20 | 0xD014 | 21 | 0xD015 | 22 | 0xD016 | 23 | 0xD017 |
| 24 | 0xD018 | 25 | 0xD019 | 26 | 0xD01A | 27 | 0xD01B |
| 28 | 0xD01C | 29 | 0xD01D | 30 | 0xD01E | 31 | 0xD01F |
| 32 | 0xD020 | 33 | 0xD021 | 34 | 0xD022 | 35 | 0xD023 |
| 36 | 0xD024 | 37 | 0xD025 | 38 | 0xD026 | 39 | 0xD027 |
| 40 | 0xD028 | 41 | 0xD029 | 42 | 0xD02A | 43 | 0xD02B |
| 44 | 0xD02C | 45 | 0xD02D | 46 | 0xD02E | 47 | 0xD02F |
| 48 | 0xD030 | 49 | 0xD031 | 50 | 0xD032 | 51 | 0xD033 |
| 52 | 0xD034 | 53 | 0xD035 | 54 | 0xD036 | 55 | 0xD037 |
| 56 | 0xD038 | 57 | 0xD039 | 58 | 0xD03A | 58 | 0xD03B |
| 60 | 0xD03C | 61 | 0xD03D | 62 | 0xD03E | 63 | 0xD03F |
| 64 | 0xD040 | 65 | 0xD041 | 66 | 0xD042 | 67 | 0xD043 |
| 68 | 0xD044 | 69 | 0xD045 | 70 | 0xD046 | 71 | 0xD047 |
| 72 | 0xD048 | 73 | 0xD049 | 74 | 0xD04A | 75 | 0xD04B |
| 76 | 0xD04C | 77 | 0xD04D | 78 | 0xD04E | 79 | 0xD04F |
| 80 | 0xD050 | 81 | 0xD051 | 82 | 0xD052 | 83 | 0xD053 |
| 84 | 0xD054 | 85 | 0xD055 | 86 | 0xD056 | 87 | 0xD057 |
| 88 | 0xD058 | 89 | 0xD059 | 90 | 0xD05A | 91 | 0xD05B |
| 92 | 0xD05C | 93 | 0xD05D | 94 | 0xD05E | 95 | 0xD05F |
| 96 | 0xD060 | 97 | 0xD061 | 98 | 0xD062 | 99 | 0xD063 |

### Tabelle MX8 Modul Nummern:

 

| **MX8 Nr.** | **NId** | **MX8 Nr.** | **NId** | **MX8 Nr.** | **NId** | **MX8 Nr.** | **NId** |
|------------:|:-------:|------------:|:-------:|------------:|:-------:|------------:|:-------:|
|           0 | 0x5040  |           1 | 0x5041  |           2 | 0x5042  |           3 | 0x5043  |
|           4 | 0x5044  |           5 | 0x5045  |           6 | 0x5046  |           7 | 0x5047  |
|           8 | 0x5048  |           9 | 0x5049  |          10 | 0x504A  |          11 | 0x504B  |
|          12 | 0x504C  |          13 | 0x504D  |          14 | 0x504E  |          15 | 0x504F  |
|          16 | 0x5050  |          17 | 0x5050  |          18 | 0x5052  |          19 | 0x5053  |
|          20 | 0x5054  |          21 | 0x5055  |          22 | 0x5056  |          23 | 0x5057  |
|          24 | 0x5058  |          25 | 0x5059  |          26 | 0x505A  |          27 | 0x505B  |
|          28 | 0x505C  |          29 | 0x505D  |          30 | 0x505E  |          31 | 0x505F  |
|          32 | 0x5060  |          33 | 0x5061  |          34 | 0x5062  |          35 | 0x5063  |
|          36 | 0x5064  |          37 | 0x5065  |          38 | 0x5066  |          39 | 0x5067  |
|          40 | 0x5068  |          41 | 0x5069  |          42 | 0x506A  |          43 | 0x506B  |
|          44 | 0x506C  |          45 | 0x506D  |          46 | 0x506E  |          47 | 0x506F  |
|          48 | 0x5070  |          49 | 0x5071  |          50 | 0x5072  |          51 | 0x5073  |
|          52 | 0x5074  |          53 | 0x5075  |          54 | 0x5076  |          55 | 0x5077  |
|          56 | 0x5078  |          57 | 0x5079  |          58 | 0x507A  |          58 | 0x507B  |
|          60 | 0x507C  |          61 | 0x507D  |          62 | 0x507E  |          63 | 0x507F  |

### Tabelle MX9 Modul Nummern:

 

| **MX9 Nr.** | **NId** | **MX9 Nr.** | **NId** | **MX9 Nr.** | **NId** | **MX9 Nr.** | **NId** |
|------------:|:-------:|------------:|:-------:|------------:|:-------:|------------:|:-------:|
|           0 | 0x5080  |           1 | 0x5081  |           2 | 0x5082  |           3 | 0x5083  |
|           4 | 0x5084  |           5 | 0x5085  |           6 | 0x5086  |           7 | 0x5087  |
|           8 | 0x5088  |           9 | 0x5089  |          10 | 0x508A  |          11 | 0x508B  |
|          12 | 0x508C  |          13 | 0x508D  |          14 | 0x508E  |          15 | 0x508F  |
|          16 | 0x5090  |          17 | 0x5090  |          18 | 0x5092  |          19 | 0x5093  |
|          20 | 0x5094  |          21 | 0x5095  |          22 | 0x5096  |          23 | 0x5097  |
|          24 | 0x5098  |          25 | 0x5099  |          26 | 0x509A  |          27 | 0x509B  |
|          28 | 0x509C  |          29 | 0x509D  |          30 | 0x509E  |          31 | 0x509F  |
|          32 | 0x50A0  |          33 | 0x50A1  |          34 | 0x50A2  |          35 | 0x50A3  |
|          36 | 0x50A4  |          37 | 0x50A5  |          38 | 0x50A6  |          39 | 0x50A7  |
|          40 | 0x50A8  |          41 | 0x50A9  |          42 | 0x50AA  |          43 | 0x50AB  |
|          44 | 0x50AC  |          45 | 0x50AD  |          46 | 0x50AE  |          47 | 0x50AF  |
|          48 | 0x50B0  |          49 | 0x50B1  |          50 | 0x50B2  |          51 | 0x50B3  |
|          52 | 0x50B4  |          53 | 0x50B5  |          54 | 0x50B6  |          55 | 0x50B7  |
|          56 | 0x50B8  |          57 | 0x50B9  |          58 | 0x50BA  |          59 | 0x50BB  |
|          60 | 0x50BC  |          61 | 0x50BD  |          62 | 0x50BE  |          63 | 0x50BF  |

 

## Genereller Aufbau der Telegramme

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 12%" />
<col style="width: 10%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>ID Command Group</strong></th>
<th style="text-align: center;"><strong>Counter</strong></th>
<th style="text-align: center;"><strong>Data Byte 1</strong></th>
<th style="text-align: center;"><strong>Data Byte 2</strong></th>
<th style="text-align: center;"><strong>Data Byte 3</strong></th>
<th style="text-align: center;"><strong>Data Byte 4</strong></th>
<th style="text-align: center;"><strong>Data Byte 5</strong></th>
<th style="text-align: center;"><strong>Data Byte 6</strong></th>
<th style="text-align: center;"><strong>Data Byte 7</strong></th>
<th style="text-align: center;"><strong>Data Byte 8</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td>Befehls Gruppe</td>
<td></td>
<td colspan="2" style="text-align: center;">[Ziel-ID]</td>
<td colspan="6" style="text-align: center;">[Weitere Daten ja nach Befehl]</td>
</tr>
</tbody>
</table>

Die Befehlsgruppen sind so aufgebaut, dass die jeweiligen CAN Geräte diese als Filterkriterium verwenden können und somit nicht alle Nachrichten am CAN Bus auswerten müssen.\
Die Verwendung der Datenbytes ist vom jeweiligen Kommando abhängig.\
Soweit sinnvoll, werden Sie in folgender Reihenfolge benutzt:\
1. Ziel-ID Wird verwendet, wenn ein bestimmtes Gerät angesprochen werden soll (z.B.: Eine Weiche, ein Rückmelder oder eine Lok).\
2. Restliche Datenbytes\
Diese werden ja nach Befehl unterschiedlich benutzt; die genaue Verwendung ist bei den einzelnen Kommandos angeführt.

### Grundsätzlicher ID Aufbau:

Hinweis: Es sind alle 29 ID Bits in Folge dargestellt, die 'CAN' internen Flags sind nicht dargestellt.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 19%" />
<col style="width: 19%" />
<col style="width: 19%" />
<col style="width: 16%" />
<col style="width: 23%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Bit 28</th>
<th style="text-align: center;">Bit 27 ... 24</th>
<th style="text-align: center;">Bit 23 ... 18</th>
<th style="text-align: center;">Bit 17 .. 16</th>
<th style="text-align: center;">Bit 15 ... 0</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">1</td>
<td style="text-align: right;">4</td>
<td style="text-align: right;">6</td>
<td style="text-align: right;">2</td>
<td style="text-align: right;">16</td>
</tr>
<tr>
<td style="text-align: right;">Flag ('1')</td>
<td style="text-align: right;">Group</td>
<td style="text-align: right;">Command</td>
<td style="text-align: right;">Mode</td>
<td style="text-align: right;">Network ID</td>
</tr>
<tr>
<td style="text-align: right;">Flag ('1')</td>
<td style="text-align: right;">Group</td>
<td colspan="2" style="text-align: right;">Counter</td>
<td style="text-align: right;">File ID</td>
</tr>
</tbody>
</table>

#### Beschreibung der Bit Felder:

<table class="zspec">
<colgroup>
<col style="width: 19%" />
<col style="width: 80%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><p><strong>ID Feld Aufteilung bei Anfragen, Befehlen, Events und Bestätigungen</strong></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">Flag</td>
<td><p>Immer '1', dient zur Unterscheidung anderer Protokolle</p></td>
</tr>
<tr>
<td style="text-align: right;">Group</td>
<td><p>4 Bit für die jeweilige Kommandogruppe.<br />
Gibt die jeweilige Command Group an (Sys, FeedBack, Loco, ...)</p></td>
</tr>
<tr>
<td style="text-align: right;">Cmd</td>
<td><p>Dieses 6 Bit Feld enthält das jeweilige Command</p></td>
</tr>
<tr>
<td style="text-align: right;">Mode</td>
<td><p>0b00: Req (Abfragen)</p>
<p>0b01: Cmd (Steuerbefehle, Wert setzen, ....)</p>
<p>0b10: Evt (Events = Ungefragte Informationen)</p>
<p>0b11: ACK (Bestätigung)</p></td>
</tr>
<tr>
<td style="text-align: right;">NetworkID</td>
<td><p>Identifikationsnummer des 'Absenders'. Primär notwendig um Kollisionen am Bus zu vermeiden.</p></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><p><strong>ID Feld Aufteilung bei File Transfer</strong></p></td>
</tr>
<tr>
<td style="text-align: right;">Flag</td>
<td><p>Immer '1', dient zur Unterscheidung anderer Protokolle</p></td>
</tr>
<tr>
<td style="text-align: right;">Group</td>
<td><p>0x0F (File Transfer)</p></td>
</tr>
<tr>
<td style="text-align: right;">Counter</td>
<td><p>8 Bit Telegrammzähler</p></td>
</tr>
<tr>
<td style="text-align: right;">File ID</td>
<td><p>File ID</p></td>
</tr>
</tbody>
</table>

### Command Group's (Befehls Gruppen):

Alle Befehle sind in folgenden Gruppen zusammengefasst:

<table class="zspec">
<colgroup>
<col style="width: 18%" />
<col style="width: 9%" />
<col style="width: 72%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Gruppe</strong></th>
<th style="text-align: center;"><strong>Code</strong></th>
<th style="text-align: center;"><strong>Verwendung/Inhalt</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">System</td>
<td style="text-align: center;">0x00</td>
<td>systemkritische Aufgaben (Ein/Aus, Notstopp, ...)</td>
</tr>
<tr>
<td style="text-align: right;">Zubehör</td>
<td style="text-align: center;">0x01</td>
<td>Befehle zum Steuern des Zubehörs.<br />
Damit sind sowohl Encoder/Rückmelder wie auch Decoder gemeint.</td>
</tr>
<tr>
<td style="text-align: right;">Fahrzeuge</td>
<td style="text-align: center;">0x02</td>
<td>Befehle zum Steuern der Fahrzeuge (Mobile Decoder)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">Frei</td>
<td style="text-align: center;">0x03</td>
<td>Derzeit noch unbenutzt</td>
</tr>
<tr>
<td style="text-align: right;">GBS</td>
<td style="text-align: center;">0x04</td>
<td>Telegramme für Gleisbildstellpulte</td>
</tr>
<tr>
<td style="text-align: right;">Config</td>
<td style="text-align: center;">0x05</td>
<td>Konfiguration von Geräten, ZIMO Command Language</td>
</tr>
<tr>
<td style="text-align: right;">TrackCfg</td>
<td style="text-align: center;">0x06</td>
<td>Konfiguration von 'Gleis' Zubehör</td>
</tr>
<tr>
<td style="text-align: right;">Data</td>
<td style="text-align: center;">0x07</td>
<td>Object-Daten Transfer</td>
</tr>
<tr>
<td style="text-align: right;">Info</td>
<td style="text-align: center;">0x08</td>
<td>Statusmeldungen, meist ungefragte Meldungen</td>
</tr>
<tr>
<td style="text-align: right;">Frei</td>
<td style="text-align: center;">0x09</td>
<td>Darf von Fremdsystemen je nach Bedarf verwendet werden.</td>
</tr>
<tr>
<td style="text-align: right;">Network</td>
<td style="text-align: center;">0x0A</td>
<td>Network Management, Modulanmeldung, ...</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">File Control</td>
<td style="text-align: center;">0x0E</td>
<td>Steuer Befehle für File Transfer wie z.B.: File Open, Close, ..</td>
</tr>
<tr>
<td style="text-align: right;">File Transfer</td>
<td style="text-align: center;">0x0F</td>
<td>File 'Inhalt' (Daten) Telegramme</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">PC Datagramme</td>
<td style="text-align: center;">0x1n</td>
<td>Um den Datendurchsatz zwischen einer PC Anwendung und dem MX10 zu optimieren, gibt es einige spezifische Datagramme.</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
</tbody>
</table>

## PC Interface:

### Ethernet/UDP Interface

Das Ethernet Interface nutzt grundsätzlich die gleiche Methode zur Daten Übertragung.

Der App-Layer Datentransfer erfolgt im Ethernet (LAN/W-LAN) über IP/UDP Frames.

Eine PC Software (bzw. App) sendet Ihre Anfragen/Befehle über der UDP Port 14520 an das MX10, die Antworten des MX10 kommen am PC, Tab, … am Port 14521 an.

<span style="color:#FF0000">Hinweis: Die Ports können am MX10 auch auf andere Werte gestellt werden,</span>

<span style="color:#FF0000">bitte Anleitung MX10 beachten.</span>

Um die Verbindung zu initiieren muss die Anwendung ein Port ‚Open‘ (\[0x0A.0x06 bzw. 0x1A.0x06\]) an das MX10 senden.

#### Aufbau der Datentelegramme für das ZIMO 2.x Format per UDP:

Für die Datagramm Übertragung im Ethernet sind keine Delimiter erforderlich (‚Z2‘ … ‚2Z‘) da dies ja durch dir Ethernet Framelogik abgedeckt ist. Wie auch bei der USB (VCom-) Schnittstelle werden im Ethernet die Daten 1:1 wie am CAN Bus übertragen. Allerdings gibt es einige zusätzliche Ethernet Datagramme, welche deutlich mehr Daten an das System übertragen können bzw. kann das MX10 auch deutlich mehr Daten in einem Datagramm an den PC senden. Diese LAN Spezialbefehle sind gesondert angeführt.

| **Size (DLC)** | **\[Counter\]** | **Group** | **Cmd+Mode** | **NID** | **Data 0 ... x** |
|---:|---:|---:|---:|---:|---:|
| 16 Bit | 16 Bit | 8Bit | 8Bit | 16 Bit |  |
|  | Nur für Debug |  |  |  |  |
|  |  |  |  |  |  |

Da ein Ethernet Frame ja bis zu 1536 Byte umfasst, ist die Längenangabe gegenüber dem CAN Bus auf 16 Bit angewachsen. Zusätzlich gibt es, ein derzeit ungenutztes, 16 Bit Feld. Dieses ist für spätere Erweiterungen vorgesehen.

### Hinweise zur Protokollimplementierung

1.  Grundsätzlich werden alle Befehle durch ‚ACKs‘ bestätigt, diese Bestätigung kann jedoch, je nach Befehl, einige Zeit dauern.

2.  Eine PC Software MUSS auch ‚ACKs‘ für Befehle, welche Sie nicht selber gesendet hat, verarbeiten.\
    Das MX10 sendet ‚Befehlsbestätigungen‘ immer und generell an alle Schnittstellen (physischen CAN Bus, X-PressNet, PC-Interface).

3.  Eine PC Software **muss** mit abweichenden Daten in einem ‚ACK‘ umgehen können. Es obliegt der PC-Software, die abweichenden Daten entsprechend zu verarbeiten und darzustellen.

4.  Eine PC Software **muss** davon ausgehen, dass Sie nicht die einzige Befehlsquelle im System ist, dass also z.B.: Fahrpulte, eventuell andere Programme oder systeminterne Abläufe Befehle generieren.

5.  Die ‚ACKs‘ repräsentieren **immer** den MX10 internen Zustand. Dieser kann aus diversen Gründen vom gewünschten **Sollzustand** einer PC Software abweichen.

6.  Das MX10 ist auf maximalen Datendurchsatz ausgelegt. Per USB Interface können Befehle mit bis zu 1MBaud vom PC gesendet werden. Das entspricht etwa 5000 bis 15.000 Befehlen / Sekunde (abhängig von den übertragenen Daten Bytes).

7.  Alle Befehle (CMDs) werden vom MX10 sofort im jeweils betroffenen Objekt (Fahrzeug, Weiche, MX8, MX9, …) abgebildet.

8.  Jedes Objekt verfügt über eigene, asynchron laufende State Engine, welche den gewünschten **Sollzustand** umsetzt.

9.  Die Objekt State Engines verarbeiten die Befehle mit der jeweils möglichen Geschwindigkeit. DCC Befehle benötigen ca. 20mS bis sie einen Fahrzeugdecoder zum ersten Mal erreichen. Befehle an MX8 oder MX9 Module im Mittel nur ca. 5mS.

10. Daraus ergibt sich, dass MX8/MX9 Befehle z.B.: Schienenbefehle (Fahrzeuge, Weichen) ‚überholen‘ können. Der PC **muss** also davon ausgehen, dass er ein ACK für ‚später‘ gesendete Befehle bekommen kann.

11. Insbesondere bei Fahrzeugbefehlen ist auf Folgendes zu achten:\
    Wenn an ein und dasselbe Fahrzeug Geschwindigkeitsänderungen und Funktionsbefehle gesendet werden, so haben die Geschwindigkeitsbefehle **Vorrang** vor den Funktionsbefehlen und werden daher zuerst verarbeitet und auch bestätigt.

12. Sollten per Interface fortlaufend Geschwindigkeitsbefehle gesendet werden, in schnellerer Folge, als diese ans Gleis gesendet werden können, so wird immer die ‚aktuellste‘ Geschwindigkeit gesendet. Zwischenstufen werden ignoriert und somit übersprungen.

13. Eine PC Software **muss** ebenfalls davon ausgehen, das Funktionsbefehle erheblich verzögert an das Fahrzeug gesendet werden, wenn das Fahrzeug gleichzeitig mit Geschwindigkeitsbefehlen ‚zugemüllt‘ wird. Im Worst Case (weil Fahrbefehle vorliegen) wird nur jeder 32ste Befehl zum Senden der Funktionen verwendet (somit kann dies 640mS dauern), für ein komplettes Update aller Funktionen (28) ergibt das ca. 1.5 Sekunden!

14. Wie oben angeführt, wird normalerweise jeder Befehl durch ‚sein‘ ACK bestätigt, also im wesentlichen das jeweilige Kommando 1:1 als ACK mit den jeweiligen ‚IST‘ Daten zurückgesendet. In einigen Fällen ist dies jedoch nicht möglich. Im DCC Format werden Funktionen ja in Gruppen an das Fahrzeug übertragen. Daher erfolgt das ACK auch als ‚Sammel‘ ACK, in welchem der Zustand aller 32 Funktionen enthalten ist.

15. Eine Anwendung muss zumindest alle 60Sec. eine Nachricht an das MX10 senden, ansonsten wird die Verbindung vom MX10 ‚beendet‘. Dies ist eine Schutzvorkehrung für Anwendungen, welche z.B.: ‚abstürzen‘, oder den W-LAN Bereich verlassen.

#### Optimale Implementierung für eine PC Software:

Damit eine PC Software den möglichen Interface Durchsatz nutzen kann, sollte diese folgende Implementierung umsetzten:

1.  Alle von Ihr gesendeten Befehle sollte die PC-Software in einer Liste ablegen (Ringbuffer)

2.  Befehle, welche **nur** Daten verändern (z.B.: Geschwindigkeit) sollen in dieser Liste nicht **neu** eingetragen werden, sondern den schon vorhandenen Befehl überschreiben.

3.  Alle ‚ACKs‘ vom MX10 sollten aus der Liste gelöscht werden, da ja ‚erledigt‘

4.  Gleichzeitig sollte geprüft werden, ob die ‚bestätigten‘ Daten (z.B.: Geschwindigkeit) von dem eigenen **Sollwert** abweichen.

5.  Bei Abweichung MUSS die Software sinnvoll reagieren, z.B. durch Senden von:\
    - Eigenen **Sollwert**,\
    - Benutzer Info,\
    - Automatische Anpassung von Stellwerken,\
    - Geschwindigkeiten anderer Fahrzeuge … etc.

6.  ACKs, welche nicht in der Liste vorhanden sind, also nicht von der PC Software gesendet wurden, müssen sinnvoll verarbeitet werden. Insbesondere sind hier ‚ALLES AUS‘, ‚ALLES STOP‘ zu beachten.\
    Aber natürlich auch Fahrbefehle und Schaltbefehle an Fahrzeuge.

7.  Je nach Befehlsart kann eine PC Software davon ausgehen, dass die ACK’s 500mS bis 2000mS benötigen. Vor allem Schienen Befehle können erhebliche Verzögerungen aufweisen. Sollte die PC Software innerhalb dieser Worst-Case Zeitspanne KEIN ACK bekommen, so muss diese von einem Fehler ausgehen.

### Verbindungsaufbau

<span style="color:#C00000">Hinweis:</span>

<span style="color:#C00000">Doku noch nachtragen!</span>

## Befehlssatz:

### System Control Group \[0x00\]

Die Command Group 0x00 fasst alle System ‚High-Priority‘ Befehle zusammen und muss von allen Boostern und Fahrpulten implementiert werden.

#### System State \[0x00.0x00\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Mode</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Mode</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

<a href="#x00.0x00-type-definition-für-system-power">\[0x00.0x00\], Type Definition für System Power</a>

Mit Cmd=0x00/M=0b00 kann der Power Status des jeweiligen Gerätes abgefragt werden.

**ACHTUNG:**

Eine Abfrage unmittelbar nach einem Power Command kann zu inkonsistenten Antworten führen! Nach einem Power Mode Command wechselt das Gerät (Spezifiziert durch ObjectNId, Z.B.: MX10, StEin, …)) in den jeweils gewünschten Mode, dieser wird aber erst NACHDEM die internen Regelschleifen den Wechsel ausgeführt und durch Messungen verifiziert ist auch gemeldet.

Dieser Vorgang kann je nach gewünschtem Wechsel mehrere 100ms dauern.

Mit Cmd=0x00/M=0b01 kann der Pin Power Status des Gerätes gesetzt werden, nach ‚Ausführung‘ der Status- Änderung wird der aktuelle Status per Cmd=0x00/M=0b11 ‚quittiert‘.

Der jeweils gültige Status ist auch in der regelmäßigen (ca. 500ms) Power Meldung enthalten.

Die Objekt Ports werden binär kodiert, Kombinationen sind erlaubt:

| Port       | Ausgang                                             |
|------------|-----------------------------------------------------|
| 0b00000001 | Schiene 1                                           |
| 0b00000010 | Schiene 2                                           |
| 0b0………. 00 | Schiene 3 … 7 (Weitere MX10 im Booster Mode)        |
| 0b10000000 | Booster Ausgang, bzw. Gleisausgang 8 beim MX9/StEin |

Um ALLE Ausgänge mit einem Befehl zu schalten ist daher als Pin 255 (=0xFF, =0b11111111) zu verwenden.

**ACHTUNG:**

Wenn mehrere Ausgänge gleichzeitig geschalten werden, so erfolgt die Bestätigung trotzdem jeweils einzeln für die ‚vorhandenen‘ Pins. Wenn also z.B.: kein weiteres MX10 im Booster Mode vorhanden ist, so gibt es KEIN ACK für diese nichtexistenten Schienen!

Anwendungen (egal ob per PC Interface oder an einem der internen Bussysteme) sollten nach einem Power-Modewechsel IMMER auf das jeweilige ACK des MX10 warten, wodurch sich im Grunde eine ‚Abfrage‘ erübrigt.

Power Modes:

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 68%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: right;"><p><strong>Mode</strong></p></th>
<th><p><strong>Zustand (Allgemein, MX10)</strong></p></th>
<th style="text-align: center;"><p><strong>MX10</strong></p></th>
<th style="text-align: center;"><p><strong>MX9</strong></p></th>
<th style="text-align: center;"><p><strong>StEin</strong></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0</p></td>
<td><p>Als Command ungültig.</p>
<p>Wird bei Request im ACK verwendet, wenn das MX10 einen Zustandswechsel ausführt, dieser aber zum Zeitpunkt der Abfrage noch unklar/bzw. noch nicht stabil ist.</p></td>
<td style="text-align: center;"><p>N.A.</p></td>
<td style="text-align: center;"><p>N.A.</p></td>
<td style="text-align: center;"><p>N.A.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>1</p></td>
<td><p>Der ‚Pin‘ wird in Normalbetrieb geschalten</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>2</p></td>
<td><p>Der ‚Pin‘ wird in Sammelstopp mit Fahrstufe ‚0‘ geschalten (SSP0)</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>3</p></td>
<td><p>Der ‚Pin‘ wird in Emergency Sammelstopp geschalten (SSPe)</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>4</p></td>
<td><p>Der ‚Pin‘ wird ‚AUS‘ geschalten</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>5</p></td>
<td><p>Der ‚Pin‘ wird in Service Mode geschalten</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>6</p></td>
<td></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>7</p></td>
<td></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>8</p></td>
<td></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>9</p></td>
<td></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
<td style="text-align: center;"><p>n.a.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>10</p></td>
<td><p>Überstrom</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
<td style="text-align: center;"><p>Ja</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

####  System RESET \[0x00.0x02\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td colspan="2" style="text-align: center;">ResetCode</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td colspan="2" style="text-align: center;">ResetCode</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td colspan="2" style="text-align: center;">ResetCode</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Mit diesen Datagrammen wird ein System Reset an alle Bus Teilnehmer gesendet.

Aktuell wird dies von einem MX10 Master unmittelbar nach seinem Reset ausgesendet, damit alle Booster und andere Module sich neu mit diesem Synchronisieren. Im einfachsten Falle in dem sie selber einen Reset ausführen.

Reset Code:

0x0100: Master hat Reset ausgeführt, Neusynchronisation durchführen

0x0900: StEin Modul hat Reset ausgeführt.

#### System Power Source \[0x00.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td style="text-align: center;">Mode</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td style="text-align: center;">Mode</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Mit diesem Datagramm Meldet das System welche Stromquelle aktuell genutzt wird, bzw. deren Zustand

Mode=0x00: Versorgung per Netzteil, Normalbetrieb. Wird nur Auf abfrage gesendet, weil eben ‚Normalzustand‘

Mode=0x01: MX10 Netzteil wurde abgeschaltet, Power Down Sequenz läuft, Kommunikation wird eingestellt.

Mode=0x02: Hilfsspannungen sind AUS (12V/32V). Fehlerzustand!!! Overheat und oder Overcurrent

Mode=0x31: MX32/MX33 Low Battery

Hinweis:

Events und Ack’s können auch mehr Bytes enthalten, sofern für den jeweiligen Mode zusätzliche Informationen

sinnvoll sind.

####  System Error \[0x00.0x10\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td colspan="2" style="text-align: center;">Pin</td>
<td colspan="2" style="text-align: center;">Error Code</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Mit diesem Event meldet das System Fehlerzustände.

Die Bedeutung der Pin Nummern und Error Codes sind Geräte abhängig.

Die derzeit festgelegten Werte befinden sich im Anhang, Tabellen.

#### TSE Error (0x11)

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SystemNID</td>
<td style="text-align: center;">Code</td>
<td style="text-align: center;">Pin</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Fehlermeldungen der Track Signal Engine.

<span style="color:#FF0000">Hinweis: Die Fehlercodes und deren Bedeutung sind derzeit noch nicht definiert.</span>

### Accessory Command Group \[0x01\]

Die Command Group 0x01 fasst die Zubehörbefehle zusammen. Als Zubehör gilt dabei jegliches stationäres Gerät angefangen bei simplen Weichendecodern oder S88 Rückmelder bis hin zu komplexen Modulen mit RailCom/mfx Empfängern.

#### Accessory State \[0x01.0x00\]

Jedes Steuersystem (Fahrpult, PC-Software) sollte den Zubehörstatus immer als erste Initialabfrage ausführen. Insbesondere für die MX8 und MX9 Module.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td colspan="2" style="text-align: center;">State/Error</td>
<td colspan="2" style="text-align: center;">Data 1</td>
<td colspan="2" style="text-align: center;">Data2</td>
</tr>
</tbody>
</table>

<a href="#x01.0x00-type-definition-für-accessory-state">\[0x01.0x00\], Type Definition für Accessory State</a>

Wenn M = 0b00, DLC = 2, dann wird der Status des Zubehörs mit 'NID' angefragt.\
Wenn M = 0b11, DLC = 8, dann sendet die Zentrale die Status Antwort für das jeweilige Zubehör.

Wenn ‚State/Error‘ = 0x0000, dann befindet sich das Modul in einem ‚normalen‘ Betriebszustand. In Data1 wird die CtrlNID von jenem Gerät gesendet, welches das jeweilige Zubehör zuletzt gesteuert hat. In Data2 wird die Anzahl der mS gesendet, welche seit dem letzten Steuerbefehl vergangen sind.

Alle ‚States/Errors‘ ungleich 0x0000 sind Fehlercodes.

Hinweis:\
Sollte ein Steuergerät für mehr als 65 Sec. (65536ms) keinen Steuerbefehl senden, so wird es zu einem nicht aktiven Steuergerät. In dem Falle sendet die Zentrale nur mehr die CtrlNID und als CtrlTick 0xFFFF.

Die Status Flags sind im Anhang aufgelistet.

##### Hinweis, StEin:

<span style="color:#4F81BD">Die StEin Module werden in den NID Bereich 0xD000 bis 0xDFFF gemappt.</span>

| <span style="color:#4F81BD">Error</span> | <span style="color:#4F81BD">Verwendung</span> | <span style="color:#4F81BD">Data 1/2</span> |
|---:|----|----|
| <span style="color:#4F81BD">0x0000</span> | <span style="color:#4F81BD">Kein Fehler</span> |  |
| <span style="color:#4F81BD">0x0002</span> | <span style="color:#4F81BD">Keine Gleisspannung</span> |  |
| <span style="color:#4F81BD">0x0003</span> | <span style="color:#4F81BD">Keine Zubehör Versorgung</span> |  |
| <span style="color:#4F81BD">0x0004</span> | <span style="color:#4F81BD">Kein DCC Signal</span> |  |
| <span style="color:#4F81BD">0x0005</span> | <span style="color:#4F81BD">Keine CAN Spannung</span> |  |
| <span style="color:#4F81BD">0x0006</span> | <span style="color:#4F81BD">Keine +20V</span> |  |
| <span style="color:#4F81BD">0x0007</span> | <span style="color:#4F81BD">Keine +5V</span> |  |
|  |  |  |

#### Accessory Mode \[0x01.0x01\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="13" style="text-align: center;"><strong>Kurzform für Schienen Decoder (DCC/MMx) bzw. einfache Module</strong></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td colspan="2" style="text-align: center;">Mode</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td colspan="13" style="text-align: center;"><strong>Langform, für komplexe Module</strong></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6/8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Pin/Port</td>
<td colspan="2" style="text-align: center;">Mode1</td>
<td colspan="2" style="text-align: center;">Mode2</td>
</tr>
<tr>
<td colspan="13" style="text-align: center;"><strong>Langform, für komplexe Module</strong></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Pin/Port</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6/8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Pin/Port</td>
<td colspan="2" style="text-align: center;">Mode1</td>
<td colspan="2" style="text-align: center;">Mode2</td>
</tr>
</tbody>
</table>

Dieses Datagramm dient der Abfrage und der Einstellung der Zubehörbetriebsart.

##### Hinweis, DCC Basic Decoder:

Für DCC bzw. MMx Decoder gilt die Kurzform des Datagrammes.

DCC Basic Decoder haben eine Zubehör NID im Bereich 0x3000 … 0x31FF (Adresse 1 … 512).

Die Standard DCC Zubehör Decoder kennen 2 Betriebsarten:

Mode ‚0‘: Default Mode (bzw. Betriebsart unbekannt)

Mode ‚1‘: Paarbetrieb (Typischerweise Weichendecoder)

Mode ‚2‘: Einzelbetrieb (Jeder Ausgang kann getrennt geschalten werden).

Wenn das MX10 Eingeschalten wird, befinden sich alle Decoder im ‚Default‘ Mode (‚0‘), typischerweise arbeiten DCC Decoder dann im Paar (Weichen) Modus.

Wenn eine bestimmte Betriebsart gewünscht ist, so muss diese zuvor durch diesen Befehl für den jeweiligen Decoder festgelegt werden. Diese Festlegung wird im MX10 gespeichert und gilt bis diese geändert wird.

##### Hinweis, MX8 Module:

Für die MX8 Module gilt die Kurzform des Datagrammes.

MX8 Module haben eine Zubehör NID im Bereich 0x5040 … 0x507F (Adresse 0 … 63).

Die MX8 Module kennen folgende Betriebsarten:

Mode ‚0‘: Default Mode (bzw. Betriebsart unbekannt)

Mode ‚1‘: Beide Ausgangsgruppen im Paar/Paar Betrieb

Mode ‚2‘: Ausgangsgruppe 1: Paarbetrieb, Ausgangsgruppe 2: Einzelbetrieb\
Derzeit nicht unterstützt

Mode ‚3‘: Ausgangsgruppe 1: Einzelbetrieb, Ausgangsgruppe 2: Einzelbetrieb\
Derzeit nicht unterstützt

##### Hinweis, MX9 Module:

Für die MX9 Module gilt die Kurzform des Datagrammes.

MX9 Module haben eine Zubehör NID im Bereich 0x5080 … 0x50BF (Adresse 0 … 63).

Die MX8 Module kennen keine besonderen Betriebsarten:

Mode ‚0‘: Default Mode (bzw. Betriebsart unbekannt)

Mode ‚1‘: MX9 Modul vorhanden

#####  Hinweis, MX10 Zentrale:

Für das MX10 gilt die jeweilige MX10 NId.

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 20%" />
<col style="width: 40%" />
<col style="width: 26%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p><strong>Type</strong></p></th>
<th style="text-align: center;"><p><strong>Verwendung</strong></p></th>
<th style="text-align: center;"><p><strong>Mode1</strong></p></th>
<th style="text-align: center;"><p><strong>Mode2</strong></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x00</p></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10</p></td>
<td><p>ABA Ausgänge</p></td>
<td><p>0x0000 = unbekannt</p>
<p>0xnnn1 = Ausgang kann ‚offen‘ sein</p>
<p>0xnnn2 = Ausgang kann ‚GND‘ schalten</p>
<p>0xnnn4 = Ausgang kann ‚+5V‘ schalten</p>
<p>0x100n = Einzelbetrieb</p>
<p>0x110n = Service Mode Relais</p>
<p>0x8001 = Signale</p>
<p>0x8000 = CZ Signale</p>
<p>0x9nn0 = S88</p>
<p>0xAnn0 = I2C</p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x80 ... 0xFF</p></td>
<td><p>I2C eXtender,</p>
<p>3Byte Abfrage</p></td>
<td><p>Chip Type</p></td>
<td><p>Next I2C Addr</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x80 ... 0xFF</p></td>
<td><p>I2C eXtender,</p>
<p>4 Byte Abfrage</p></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

#####  Hinweis, StEin Module:

Die StEin Module werden in den NID Bereich 0xD000 bis 0xDFFF gemappt.

<table class="zspec" style="width:99%;">
<colgroup>
<col style="width: 6%" />
<col style="width: 26%" />
<col style="width: 39%" />
<col style="width: 26%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p><strong>Type</strong></p></th>
<th style="text-align: center;"><p><strong>Verwendung</strong></p></th>
<th style="text-align: center;"><p><strong>Mode1</strong></p></th>
<th style="text-align: center;"><p><strong>Mode2</strong></p></th>
</tr>
</thead>
<tbody>
<tr>
<td><p>0x00</p></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td><p>0x00</p></td>
<td><p>Gleisabschnitt 1 … 16, Besetztmeldungen</p></td>
<td><p>Schwelle</p>
<p>mA ab wann Besetzt gilt</p></td>
<td><p>Timing</p>
<p>mS wie lange Besetzt gilt</p></td>
</tr>
<tr>
<td><p>0x10</p></td>
<td><p>Output Ports</p></td>
<td><p>0x0000 = unbekannt</p>
<p>0xnnn1 = Ausgang kann ‚offen‘ sein</p>
<p>0xnnn2 = Ausgang kann ‚GND‘ schalten</p>
<p>0xnnn4 = Ausgang kann ‚+5V‘ schalten 0xnnn8 = Ausgang kann ‚+20V‘ schalten</p>
<p>0x100n = Einzelbetrieb</p>
<p>0x200n = Paarbetrieb</p>
<p>0x300n = Mehrfachausgang</p>
<p>0x310n = Matrix Output</p>
<p>0x8200 = CZ Signale, Seriell</p></td>
<td><p>Bitmuster für 2. Ausgang</p>
<p>Bitmuster für Ausgänge</p>
<p>HLU Stufe, wenn Balise</p>
<p>Anzahl Stellungen</p></td>
</tr>
<tr>
<td><p>0x20</p></td>
<td><p>Input Ports</p></td>
<td><p>0x0000 = unbekannt</p>
<p>0x02nn = Schwelle für ‚Low‘</p>
<p>0x04nn = Schwelle für ‚High‘</p>
<p>0x300n = Eingang</p>
<p>0x310n = Matrix Input</p>
<p>0x5Tnn = Balise für Abschnitt ‚nn‘, ‚T‘ gibt den ‚Umschaltzustand‘ an.</p></td>
<td><p>Bitmuster für Ausgang</p>
<p>Bitmuster für Eingang</p>
<p>HLU Stufe, wenn Balise (0xFF00 = Keine Vorgabe)</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Beispiel für Balisen Mode (0x5Tnn):

T=‘0‘: Umschaltung erfolgt wenn Balisen Eingang von ‚High‘ nach ‚Low‘ geht.

T=‘1‘: Umschaltung erfolgt wenn Balisen Eingang von ‚Low‘ nach ‚High‘ geht.

‚nn‘ gibt den Abschnitt an, auf welchen die Balise wirkt.

#### Accessory Port \[0x01.0x02\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">PORT States</td>
</tr>
</tbody>
</table>

<a href="#x01.0x02-type-definition-für-accessory-port">\[0x01.0x02\], Type Definition für Accessory Port</a>

Diese Datagramme dienen der effizienten Statusabfrage von simplen Ein-/Ausgängen. Es werden je Gruppe bis zu 32 Ein-/Ausgangszustände übertragen.

Durch M=0b00 kann vom Gerät ‚ZubehörNID‘ der Port Bereich ‚Type‘ abgefragt werden.

Diese werden mit M=0b11 (ACK) beantwortet. Sollte irrtümlicherweise ein Command (0b01) an die Zentrale gesendet werden, so wird die mit einem ‚Command Error‘ beantwortet.

<span style="color:#C0504D">ACHTUNG:</span>

<span style="color:#C0504D">Diese Datagramme sind nur als ‚Request‘ erlaubt und haben NUR den Zweck einer schnellen Informationsbeschaffung.</span>

<span style="color:#C0504D">ECHTE Schaltvorgänge MÜSSEN über die Pin Datagramme abgewickelt werden.</span>

##### Hinweis, DCC Basic Decoder:

Die DCC Basic Decoder sind in den NID Bereich 0x3000 bis 0x31FF gemappt.

Diese Datagramme werden NUR für DCC Decoder im Einzel Betrieb (Mode=2) unterstützt. Diese Betriebsart MUSS VOR Verwendung entsprechend gesetzt werden.

##### Hinweis, MX8:

Die MX8 Module werden in den NID Bereich 0x5040 bis 0x507F gemappt.

Type=‘0‘: MX 8 in Betriebsart unbekannt 🡺 FEHLER

Type=‘1‘: MX 8 in Paar/Paar Mode

Type=‘2‘: MX 8 in Paar/Einzel/Einzel Mode

Type=‘3‘: MX 8 in Einzel/Einzel/Einzel/Einzel Mode

ACHTUNG:

Ein Request wird mit einem Acknowledge aus dem internen MX10 Speicher beantwortet!!

Gleichzeitig wird an das jeweilige MX8 eine Anfrage gesendet.

Es kann daher bei fehlerhaften Weichen bzw. MX8 Modulen zu falschen Antworten kommen.

Sobald ein MX8 die Statusanfrage beantwortet wird die als PIN EVENT an den PC weitergemeldet.

Eine PC Software muss daher die Differenzen zwischen ACK und EVT berücksichtigen und entsprechende Maßnahmen setzen. Z.B.: Befehl wiederholen, Anwender Informieren, …

Je nach verwendet MX8 und/oder Weichenantrieb sind Fehlmeldungen (Fehlerhafte ACK’s) mehr oder minder wahrscheinlich. Bei Motor, Servo Antrieben stimmen die Stellungen typischerweise immer, bei ‚Klick-Klack‘ Antrieben ist dies extrem vom jeweiligen Antrieb abhängig.

##### Hinweis, MX9:

Die MX9 Module werden in den NID Bereich 0x5080 bis 0x50BF gemappt.

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 68%" />
<col style="width: 22%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
<th style="text-align: center;"><p>Value</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x0000</p></td>
<td><p>Gleisabschnitt 1 … 16, Besetztmeldungen</p>
<p>Da ein MX9 über 16 Abschnitte verfügt, sind nur die ersten 16 Bits benutzt.</p></td>
<td><p>‚0‘ = Frei, ‚1‘ = Besetzt</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x0002</p></td>
<td><p>MX9 Signal Ausgänge, sofern das jeweilige MX9 mit ALA Platinen bestückt ist.</p></td>
<td><p>‚0‘ = AUS, ‚1‘ = EIN</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Sofern die Daten des MX9 zum Zeitpunkt der Abfrage ‚unklar‘ sind, wird die Abfrage mit einer Accessory Error Meldung (Grp=0x01, Cmd=0x00) beantwortet. Da das MX9 die Zustände der ALA nicht speichert und auch beim MX9 nicht abgefragt werden können, erhält man nur den gültigen Status von zuvor gesetzten MX9ALA Zuständen, weil nur das MX10 diese speichert.

##### Hinweis, StEin:

<span style="color:#4F81BD">Die StEin Module werden in den NID Bereich 0xD000 bis 0xDFFF gemappt.</span>

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 41%" />
<col style="width: 46%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p><span style="color:#4F81BD">Type</span></p></th>
<th style="text-align: center;"><p><span style="color:#4F81BD">Verwendung</span></p></th>
<th style="text-align: center;"><p><span style="color:#4F81BD">Value</span></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0000</span></p></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0002</span></p></td>
<td><p><span style="color:#4F81BD">Lokale StEin Tasten NUR EVENT!!</span></p></td>
<td><p><span style="color:#4F81BD">Bit ‚0‘ = Taste 1,</span></p>
<p><span style="color:#4F81BD">Bit ‚1‘ = Taste 2,</span></p>
<p><span style="color:#4F81BD">Bit ‚2‘ = Taste 3,</span></p></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0100</span></p></td>
<td><p><span style="color:#4F81BD">Gleisabschnitt 1 … 8, Besetztmeldungen</span></p></td>
<td><p><span style="color:#FF0000">0b0xxx: Frei, 0b1xxx: Besetzt</span></p>
<p><span style="color:#FF0000">0bx0xx: Keine Zugnummern, 0bx1xx: Zugnummern</span></p>
<p><span style="color:#FF0000">0bxx0x/0bxx1x: Reserviert</span></p>
<p><span style="color:#FF0000">0bxxx0: Normal Last, 0bxxx1: Überlast</span></p></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0200</span></p></td>
<td><p><span style="color:#4F81BD">Ausgänge</span></p></td>
<td><p><span style="color:#4F81BD">0b00 = N.A., 0b01=Offen, 0b10= Low, 0b11=High</span></p></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0300</span></p></td>
<td><p><span style="color:#4F81BD">Eingänge</span></p></td>
<td><p><span style="color:#4F81BD">0b00 = N.A., 0b01=Offen, 0b10= Low, 0b11=High</span></p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
<col style="width: 2%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>31</p></th>
<th style="text-align: center;"><p>30</p></th>
<th style="text-align: center;"><p>29</p></th>
<th style="text-align: center;"><p>28</p></th>
<th style="text-align: center;"><p>27</p></th>
<th style="text-align: center;"><p>26</p></th>
<th style="text-align: center;"><p>25</p></th>
<th style="text-align: center;"><p>24</p></th>
<th style="text-align: center;"><p>23</p></th>
<th style="text-align: center;"><p>22</p></th>
<th style="text-align: center;"><p>21</p></th>
<th style="text-align: center;"><p>20</p></th>
<th style="text-align: center;"><p>19</p></th>
<th style="text-align: center;"><p>18</p></th>
<th style="text-align: center;"><p>17</p></th>
<th style="text-align: center;"><p>16</p></th>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="4" style="text-align: center;"><p>GA8</p></td>
<td colspan="4" style="text-align: center;"><p>GA7</p></td>
<td colspan="4" style="text-align: center;"><p>GA6</p></td>
<td colspan="4" style="text-align: center;"><p>GA5</p></td>
<td colspan="4" style="text-align: center;"><p>GA4</p></td>
<td colspan="4" style="text-align: center;"><p>GA3</p></td>
<td colspan="4" style="text-align: center;"><p>GA2</p></td>
<td colspan="4" style="text-align: center;"><p>GA1</p></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>16</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>15</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>14</p></td>
<td colspan="2" style="text-align: center;"><p>Out 13</p></td>
<td colspan="2" style="text-align: center;"><p>Out 12</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>11</p></td>
<td colspan="2" style="text-align: center;"><p>Out 10</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>09</p></td>
<td colspan="2" style="text-align: center;"><p>Out 08</p></td>
<td colspan="2" style="text-align: center;"><p>Out 07</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>06</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>05</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>04</p></td>
<td colspan="2" style="text-align: center;"><p>Out 03</p></td>
<td colspan="2" style="text-align: center;"><p>Out</p>
<p>02</p></td>
<td colspan="2" style="text-align: center;"><p>Out 01</p></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>16</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>15</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>14</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>13</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>12</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>11</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>10</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>09</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>08</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>07</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>06</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>05</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>04</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>03</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>02</p></td>
<td colspan="2" style="text-align: center;"><p>Inp</p>
<p>01</p></td>
</tr>
</tbody>
</table>

<span style="color:#243F60">\
</span>

#### Accessory Pin4 \[0x01.0x04\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b0x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Value</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Value</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

<a href="#x01.0x04-type-definition-für-accessory-pin4">\[0x01.0x04\], Type Definition für Accessory Pin4</a>

Wenn M = 0b00, DLC = 3, dann wird der Zustand des Ein/Ausganges (Pin) vom Zubehör NID abgefragt.

Durch M = 0b01, DLC = 4 wird der Ausgang des Zubehörs (NID) auf den angegeben Wert eingestellt.

Die Abfrage wird durch 0b1x beantwortet, ebenso Änderungen welche durch andere Einflüsse verursacht werden (z.B.: Manuelles Verstellen, Zeitablauf, ... oder andere Events)

Jedes Zubehör (Egal ob 'Schienen' gebunden oder am Bus System) darf bis zu 128 Ein/Ausgänge haben. Jeder Ausgang darf bis zu 256 'Stellungen' haben. Wie viele dieser Möglichkeiten genutzt sind, ist vom jeweiligen Modul abhängig.

Bit 7 der Pin Nummer gibt an ob der Pin Wert gültig (Valid) oder nur ‚virtuell‘ (gespeichert) ist.

##### Hinweis, DCC Basic Decoder:

DCC Basic Decoder haben eine Zubehör NID im Bereich 0x3000 … 0x31FF (Adresse 1 … 512).

Die Pins werden von 0 … 7 gezählt, bei Weichendecodern sind nur die geraden Pin Nummern gültig (0 = Weiche 1; 2 = Weiche 2; 4 = Weiche 3; 6 = Weiche 4;).

Ein Value von ‚0‘ bedeutet, dass der jeweilige Ausgang (Pin) abgeschaltet sein soll, ein Value von ‚1‘, das dieser eingeschalten sein soll.

ACHTUNG:

Die tatsächliche Funktion bei DCC Decodern ist extrem vom jeweiligen Decoder und dessen Konfiguration abhängig. Im Grunde bewirkt dieser Befehl nur, dass die Zentrale einen DCC Befehl gemäß NMRA Norm ‚Basic Accessory Decoder Packet Format‘ ans Gleis sendet.

Folgende Bitzuordnung wird dabei verwendet:

NMRA Befehl: 10AAAAAA 0 1AAACDDD (siehe NMRA Norm 9.2.1: <http://www.nmra.org/sites/default/files/s-9.2.1_2012_07.pdf>)

A = 9 Bit Adresse des Decoders

D = Pin Nummer

C = Pin Zustand

##### Hinweis, DCC Extended Decoder:

DCC Extended Decoder haben eine Zubehör NID im Bereich 0x3200 … 0x39FF (Adresse 1 … 2048) gemäß NMRA. Die Port Nummer ist bei diesen Decodern immer ‚0‘, mit Value wird der jeweilige Aspekt angegeben.

ACHTUNG:

Die tatsächliche Funktion bei DCC Decodern ist extrem vom jeweiligen Decoder und dessen Konfiguration abhängig. Im Grunde bewirkt dieser Befehl nur, dass die Zentrale einen DCC Befehl gemäß NMRA Norm ‚Extended Accessory Decoder Packet Format‘ ans Gleis sendet.

Folgende Bitzuordnung wird dabei verwendet:

NMRA Befehl: 10AAAAAA 0 0AAA0AA1 0 000XXXXX

A = 11 Bit Adresse des Decoders

X = Pin Aspect (Value)

##### Hinweis, MX8:

Die bekannten MX8 Module werden entsprechend Ihrer Adressen in den Zubehör NID Bereich gemappet.

Die MX8 Module belegen dabei den Bereich 0x5040 bis 0x507F. Dabei gilt 0x5040 ist der Offset, die jeweilige Modul Nummer ist hinzuzuaddieren (Siehe Tabelle MX8 Modul Nummern)

Die MX8 Module haben 32 Ausgänge, welche je nach MX8 Konfiguration getrennt oder paarweise angesteuert werden können.

Im Paar Betrieb gelten für die Ansteuerung jeweils die geraden Pin Nummern (0, 2, 4, 6, …).

Die Antwort über die Schnittstelle kommt mit der gleichen Pin Nummer (0, 2, 4, …) und jeweils einem Bit für die beiden Ausgänge. Dabei bedeutet 0b00 und 0b11 eine fehlerhafte Stellung, 0b01 bzw. 0b10 die jeweils gültige Stellung.

##### Hinweis, MX9:

Die MX9 Module werden in den NID Bereich 0x5080 bis 0x50BF gemappt. Dabei gilt 0x5080 ist der Offset, die jeweilige Modul Nummer ist hinzuzuaddieren (Siehe Tabelle MX9 Modul Nummern)

Die Pin Nummer wird für die verschiedenen MX9 Funktionen wie folgt genutzt:

| Pin | Verwendung |
|---:|----|
| 0 … 15 | Gleisabschnitt 1 … 16, Besetztmeldungen |
| <span style="color:#C0504D">32 … 63</span> | <span style="color:#C0504D">ALA Ausgänge</span> |
| 128 … 143 | HLU Geschwindigkeit. Wobei die HLU Geschwindigkeit immer für Hauptabschnitt und Folgeabschnitt gemeinsam gilt. Bit 0 … 5 🡺 HLU Speed. |
|  |  |
|  |  |

Sofern die Daten des MX9 zum Zeitpunkt der Abfrage ‚unklar‘ sind, wird die Abfrage mit einer Accessory Error Meldung (Grp=0x01, Cmd=0x00) beantwortet.

#### Accessory Data \[0x01.0x05\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;">Data</td>
</tr>
</tbody>
</table>

<a href="#x01.0x05-type-definition-für-accessory-data">\[0x01.0x05\], Type Definition für Accessory Data</a>

Mit diesen Datagrammen können Objektdaten abgefragt und gesetzt werden.

In einigen Fällen sind die Objektdaten ‚read only‘, z.B. Zugnummern können immer nur abgefragt werden bzw. werden bei Änderung als ‚Event‘ gemeldet.

##### Hinweis, MX9:

Die MX9 Module werden in den NID Bereich 0x5080 bis 0x50BF gemappt. Die Pin Nummer wird fortlaufend von ‚0‘ bis ‚15‘ gezählt. Der ‚alte‘ Hauptabschnitt 1 hat daher die Pin Nummer ‚0‘ und ‚1‘, usw.

<table class="zspec">
<colgroup>
<col style="width: 9%" />
<col style="width: 49%" />
<col style="width: 40%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
<th style="text-align: center;"><p>Data (DB5 … DB8)</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x00</p></td>
<td><p>MX9 HLU Geschwindigkeit</p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10</p></td>
<td><p>MX9 Fahrzeug ‚Sammelmeldung‘</p>
<p>ACHTUNG: Nur für PC Interface</p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x11</p></td>
<td><p>Erste, zweite erkannte Fahrzeugadresse an Pin</p></td>
<td><p>Erste Fahrzeug Adresse in DB 5&amp;6,</p>
<p>Zweite Fahrzeug Adresse in DB 7&amp;8.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x12</p></td>
<td><p>Dritte, vierte erkannte Fahrzeugadresse an Pin</p></td>
<td><p>Dritte Fahrzeug Adresse in DB 5&amp;6,</p>
<p>Vierte Fahrzeug Adresse in DB 7&amp;8.</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Wenn das MX9 nur eine Fahrzeug Adresse kennt, dann ist DB7&8 = 0x000, bei 3 Adressen dann wieder die Bytes 7&8 im Datagramm mit Type 0x12.

#####  Hinweis, StEin:

<span style="color:#4F81BD">Die StEin Module werden in den NID Bereich 0xD000 bis 0xDFFF gemappt.</span>

<span style="color:#4F81BD">Die Pin Nummer wird fortlaufend von ‚0x01‘ bis ‚0x0F‘ gezählt.</span>

<span style="color:#4F81BD">Fahrzeugliste endet mit Fahrzeugadresse ‚0‘.</span>

<span style="color:#4F81BD">Hinweis: StEin, Roco10808 Melder!</span>

<span style="color:#4F81BD">Diese benutzen das MSB der Adressen um die jeweilige Aufgleisrichtung der betroffen Adresse zu melden.</span>

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 53%" />
<col style="width: 36%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p><span style="color:#C0504D">Type</span></p></th>
<th style="text-align: center;"><p><span style="color:#C0504D">Verwendung</span></p></th>
<th style="text-align: center;"><p><span style="color:#C0504D">Data (DB5 … DB8)</span></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x00</span></p></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x01</span></p></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0E</span></p></td>
<td><p><span style="color:#4F81BD">Anzahl Fahrzeuge gesamtes Modul/Objekt</span></p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#4F81BD">0x0F</span></p></td>
<td><p><span style="color:#4F81BD">Anzahl Fahrzeuge für Pin</span></p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x11</p></td>
<td><p>Erste, zweite erkannte Fahrzeugadresse an Pin</p></td>
<td><p>Erste Fahrzeug Adresse in DB 5&amp;6,</p>
<p>Zweite Fahrzeug Adresse in DB 7&amp;8.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x12</p></td>
<td><p>Dritte, Vierte erkannte Fahrzeugadresse an Pin</p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>….</p></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x1F</p></td>
<td><p>Erkannte Fahrzeugadressen 31, 32</p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

#### Accessory Pin6 \[0x01.0x06\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">Value</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

<span style="color:#C0504D"></span><a href="#x01.0x06-type-definition-für-accessory-pin6">\[0x01.0x06\], Type Definition für Accessory Pin6</a>

Wenn M = 0b00, DLC = 4 dann wird der Zustand des Ein/Ausganges (Pin) vom Zubehör NID abgefragt.

Durch M = 0b01, DLC = 6 wird der Ausgang des Zubehörs (NID) auf den angegeben Wert eingestellt.

Die Abfrage wird durch 0b1x beantwortet, ebenso Änderungen welche durch andere Einflüsse verursacht werden (z.B.: Manuelles Verstellen, Zeitablauf, ...)

##### Hinweis, MX10:

Die ABA Ein-/Ausgänge des MX10 sind über die NId des MX10 ansprechbar.

Die Pin Nummer gibt den Ein- bzw. Ausgang an.

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 9%" />
<col style="width: 77%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Pin</p></th>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x00 … 0x07</p></td>
<td style="text-align: right;"><p>0x20</p></td>
<td><p>ABA Eingänge<br />
Value enthält den jeweiligen Analog Wert des Eingangs</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x06</p></td>
<td style="text-align: right;"><p>0x21</p></td>
<td><p>ABA Ausgänge</p>
<p>Value ‚0x00‘ 🡺 Ausgang ‚offen‘,</p>
<p>‚0x10‘ 🡺 Ausgang ‚Low‘, ‚0x11‘ 🡺 Ausgang ‚High‘</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0xFF</p></td>
<td style="text-align: right;"><p>0x8n</p></td>
<td><p>I2C eXtender</p></td>
</tr>
</tbody>
</table>

#####  Hinweis, StEin:

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 9%" />
<col style="width: 77%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Pin</p></th>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x00</p></td>
<td style="text-align: right;"><p>0</p></td>
<td><p>Spezial Fälle</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x01</p></td>
<td style="text-align: right;"><p>0</p></td>
<td><p>StEin Display, Nur COMMAND, Antwort ACK</p>
<p>DB5 = Digit 1, DB6 = Digit 2.</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x07</p></td>
<td style="text-align: right;"><p>0x01</p></td>
<td><p>Block, Status:</p>
<p>Value = 0x0000 🡺 Fahrspannung AUS, Anzeigezustand Frei</p>
<p>Value = 0x0100 🡺 Fahrspannung Ein, Anzeigezustand Frei</p>
<p>Value = 0x1000 🡺 Fahrspannung AUS, Anzeigezustand Besetzt</p>
<p>Value = 0x1100 🡺 Fahrspannung Ein, Anzeigezustand Besetzt</p>
<p>Value = 0x1201 🡺 UESL- temporär, Anzeigezustand Besetzt</p>
<p>Value = 0x1202 🡺 UESL- temporär, Anzeigezustand Frei</p>
<p>Value = 0x1203 🡺 UESL- abgeschaltet, Anzeigezustand, Besetzt</p>
<p>Hinweis:</p>
<p>Kurzschluss Zustand kommt über System Gruppe (0x00) wegen CAN Priorität</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x07</p></td>
<td style="text-align: right;"><p>0x02</p></td>
<td><table class="zspec" style="width:76%;">
<colgroup>
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 9%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>12 … 13</p></th>
<th style="text-align: center;"><p>8 … 11</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>4 … 5</p></th>
<th style="text-align: center;"><p>0 … 3</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>A2</p></td>
<td style="text-align: center;"><p>OW/FR</p></td>
<td style="text-align: center;"><p>Dir 2</p></td>
<td style="text-align: center;"><p>HLU 2</p></td>
<td style="text-align: center;"><p>A1</p></td>
<td style="text-align: center;"><p>OW/FR</p></td>
<td style="text-align: center;"><p>Dir 1</p></td>
<td style="text-align: center;"><p>HLU 1</p></td>
</tr>
</tbody>
</table>
<p>HLU 1/2:</p>
<p>0x0 🡺 AUS, 0x2 🡺 Halt, 0x4 🡺 UH, 0x6 🡺 U,</p>
<p>0x8 🡺LU, 0xA 🡺 L, 0xC 🡺 FL, 0xE 🡺 Fahrt</p>
<p>Dir 1/2:</p>
<p>0x00 🡺 KEIN Richtungsbit, 0x01 🡺 Ost, 0x02 🡺 West</p>
<p>FR/OW: ‘0’ 🡺 Ost/West, ‘1’ 🡺 Vorwärts/Rückwärts.</p>
<p>A (Aktiv):</p>
<p>Bei Command muss A1 immer mit ‚1‘ gesendet werden.</p>
<p>Wenn im Command A2 ‚0‘ ist, so werden die Anweisungen für den Kontaktmelder ignoriert.</p>
<p>Wenn A2=‘1‘ so gelten die Vorgaben für den Kontaktmelder, sobald dieser ausgelöst wird.</p>
<p>Im ACK auf das Command wird immer mit A1=1 geantwortet, sollte jedoch der Kontaktmelder zum Zeitpunkt des Command’s aktiv sein, dann wird unmittelbar nach dem Command ACK das Umschalten per Event gemeldet.</p>
<p>Bei Abfrage bzw. Event ist je nach aktuellem Status A1 oder A2 = ‚1‘.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x07</p></td>
<td style="text-align: right;"><p>0x03</p></td>
<td><p>HLU Funktion</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x07</p></td>
<td style="text-align: right;"><p>0x08</p></td>
<td><p>Aktueller Anschluss Strom, Value = Strom in mA</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x0F</p></td>
<td style="text-align: right;"><p>0x10</p></td>
<td><p>Output Pins:</p>
<p>Value = 0x0000 🡺 Unbekannt</p>
<p>Value = 0x0001 🡺 AUS/OFFEN</p>
<p>Value = 0x0002 🡺 Masse</p>
<p>Value = 0x0004 🡺 VCC</p>
<p>Value = 0x10nn 🡺 Mehrfach Stellungen 1 …. Bis Anzahl Mode Command</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0x0F</p></td>
<td style="text-align: right;"><p>0x20</p></td>
<td><p>Input Pins:</p>
<p>Value = 0x0000 🡺 Unbekannt (Z.B. Wechselspannung, Pulse, …)</p>
<p>Value = 0x0001 🡺 AUS/OFFEN</p>
<p>Value = 0x0002 🡺 Masse</p>
<p>Value = 0x0004 🡺 Positiv (&gt; 3V3)</p></td>
</tr>
</tbody>
</table>

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 9%" />
<col style="width: 77%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Pin</p></th>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x00</p></td>
<td style="text-align: right;"><p>0</p></td>
<td><p>Spezial Fälle</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0xFF</p></td>
<td style="text-align: right;"><p>0x40</p></td>
<td><p>LED Signal Ausgänge auf Basis PCA9955 (16 Fach konstant Strom)</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="8" style="text-align: center;"><p>Auf-/Ab Blendzeit (10mS Unit!!)</p></td>
<td colspan="8" style="text-align: center;"><p>PWM</p></td>
</tr>
</tbody>
</table></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x00 … 0xFF</p></td>
<td style="text-align: right;"><p>0x80 … 0xFF</p></td>
<td><p>I2C Adresse im Type 0 … 127 + 0x80, Value gibt Timing und PWM Wert.</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="8" style="text-align: center;"><p>Auf-/Ab Blendzeit (10mS Unit!!)</p></td>
<td colspan="8" style="text-align: center;"><p>PWM</p></td>
</tr>
</tbody>
</table></td>
</tr>
</tbody>
</table>

StEin Anzeige Logik.

Mit Pin 0x01, Type 0x00 können die beiden Anzeige Digits vom StEin für ‚externe‘ Anzeigen verwendet werden. Jede Digitbyte ist dazu in 3 High Bits und 5 Low Bits unterteilt.

Die 5 Low Bits ergeben das gewünschte Zeichen: 0 = ‚0‘, 1 = ‚1‘, …. 9 = ‚9‘, 10 = ‚A‘, 11=‘b‘, 12=‘C‘, 13=‘d‘, 14=‘E‘, 15=‘F‘, 16=‘H‘, 17=‘h‘, 18=‘I‘, 19=‘L‘, 20=‘n‘, 21=‘P‘, 22=‘S‘, 23=‘U‘, 24=‘u‘, 25=‘\_‘, 26=‘-‚, 27=‘-‚

Wenn Bit ‚7‘ bei einem der beiden Digit Bytes gesetzt ist, so wird die ‚remote‘ Anzeigefunktion beendet (Gilt immer für beide Digits!!!), wenn Bit ‚6‘ gesetzt ist, blinkt das jeweilige Digit, Bit ‚5‘ zeigt den Dezimalpunkt an.

##### Hinweis, StEin, I2C eXtensions, Lichtplatine:

Befehle zur Ansteuerung der StEin ICA Platinen

| Pin | Type | Verwendung |
|----:|-----:|------------|
|     |      |            |
|     |      |            |
|     |      |            |
|     |      |            |

#####  Hinweis, StEin, Servo Erweiterungsplatinen:

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 13%" />
<col style="width: 12%" />
<col style="width: 74%" />
</colgroup>
<thead>
<tr>
<th colspan="3" style="text-align: center;"><p>Bedeutung von Pin und Value für StEin Erweiterungsports</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>Pin</p></td>
<td style="text-align: center;"><p>Type</p></td>
<td style="text-align: center;"><p>Verwendung und Bedeutung von Value</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x1F</p>
<p>0x20 … 0x2F</p></td>
<td style="text-align: center;"><p>0x10</p></td>
<td style="text-align: center;"><p>Siehe StEin On-Board Ausgänge</p>
<p>Output Pins:</p>
<p>Value = 0x0000 🡺 Unbekannt</p>
<p>Value = 0x0002 🡺 Masse</p>
<p>Value = 0x0004 🡺 VCC</p>
<p><span style="color:#00B0F0">Value = 0x10nn 🡺 Mehrfach Stellungen 1 …. Bis Anzahl Mode Command</span></p>
<p><span style="color:#00B0F0">Derzeit noch nicht implementiert.</span></p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x18</p>
<p>0x20 … 0x28</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>Einfachster Fall: Servo fährt an Position 1 … 32 gem. Config</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="5" style="text-align: center;"><p>Position</p></td>
</tr>
</tbody>
</table></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x18</p>
<p>0x20 … 0x28</p></td>
<td style="text-align: center;"><p>0x13</p></td>
<td style="text-align: center;"><p>Servo fährt an Position ‚x‘ (1..32) mit Geschwindigkeit ‚y‘:</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="8" style="text-align: center;"><p>Geschwindigkeit [100mS]</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="5" style="text-align: center;"><p>Position</p></td>
</tr>
</tbody>
</table></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x18</p>
<p>0x20 … 0x28</p></td>
<td style="text-align: center;"><p>0x14</p></td>
<td style="text-align: center;"><p>Servo fährt an Position ‚x‘:</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="16" style="text-align: center;"><p>Servo Impulsbreite [µS]</p></td>
</tr>
</tbody>
</table></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x18</p>
<p>0x20 … 0x28</p></td>
<td style="text-align: center;"><p>0x15</p></td>
<td style="text-align: center;"><p>Servo fährt an Position ‚x‘:</p>
<table class="zspec" style="width:61%;">
<colgroup>
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
<col style="width: 3%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>15</p></th>
<th style="text-align: center;"><p>14</p></th>
<th style="text-align: center;"><p>13</p></th>
<th style="text-align: center;"><p>12</p></th>
<th style="text-align: center;"><p>11</p></th>
<th style="text-align: center;"><p>10</p></th>
<th style="text-align: center;"><p>9</p></th>
<th style="text-align: center;"><p>8</p></th>
<th style="text-align: center;"><p>7</p></th>
<th style="text-align: center;"><p>6</p></th>
<th style="text-align: center;"><p>5</p></th>
<th style="text-align: center;"><p>4</p></th>
<th style="text-align: center;"><p>3</p></th>
<th style="text-align: center;"><p>2</p></th>
<th style="text-align: center;"><p>1</p></th>
<th style="text-align: center;"><p>0</p></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="8" style="text-align: center;"><p>Geschwindigkeit [100mS]</p></td>
<td colspan="8" style="text-align: center;"><p>Pulsbreite in 4µS,<br />
Offset 1000µS</p></td>
</tr>
</tbody>
</table>
<p>Die Servo Pulsbreite hat bei diesem Command die gleiche Bedeutung wie bei Type 0x14,</p>
<p>jedoch mit ‚nur‘ 4µS Auflösung und einem fixen Offset vo 1000µS</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x10 … 0x1F</p>
<p>0x20 … 0x2F</p></td>
<td style="text-align: center;"><p>0x20</p></td>
<td style="text-align: center;"><p>Input Pins:</p>
<p>Value = 0x0000 🡺 Unbekannt (Z.B. Wechselspannung, Pulse, …)</p>
<p>Value = 0x0002 🡺 Masse</p>
<p>Value = 0x0004 🡺 Positiv (&gt; 3V3)</p></td>
</tr>
</tbody>
</table>

Accessory LocoReq \[0x01.0x07\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">0</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Dieses Datagramm existiert nur als Abfrage.

Es wird der Stein mit ZubehörNId, Pin gefragt ob er das Fahrzeug LocoNId ‚kennt‘

Wird als ZubehörNId 0xD000 und Pin 0xFF gesendet, so ist dies eine Broadcast Frage an alle StEin Module und alle

Gleisanschlüsse.

Sollte das Fahrzeug in mehreren Abschnitten erkannt sein, so werden alle Abschnitt gemeldet.

Die Antwort erfolgt über die 0x01.0x05 Datagramme.

Hinweis:

Jenes Gerät, welches diesen Request sendet, muss ein Timeout von 500mS implementieren, sollte in dieser Zeit kein Accessory Data Ack empfangen werden, so ist die aktuelle Position des Fahrzeuges unbekannt.

####  Accessory Pin8 \[0x01.0x08\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td colspan="4"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Data</td>
</tr>
</tbody>
</table>

Mit Mode 0b00 können 4 Byte Daten von einem Ein/Ausgang (Pin) abgefragt werden.

Mit Mode 0b10 liefert ein Anschluss (Pin) ungefragt neue Daten bzw. mit 0b11 bestätigt er gewünschte Änderungen.

RF Tags werden mit Type = 0x10 für 4 Byte Tags und mit 0x11/0x12 für 7 Byte Tags geliefert.

Die Verwendung der Tags obliegt dem jewiligen Empfänger.

####  Accessory Track MultiLimit \[0x01.0x09\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 10%" />
<col style="width: 12%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">7</td>
<td colspan="2" style="text-align: center;">AccessoryNId</td>
<td style="text-align: center;">Track</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">AccessoryNId</td>
<td style="text-align: center;">Track</td>
<td style="text-align: center;">HLU-Code</td>
<td style="text-align: center;">O/W-Code</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">AccessoryNId</td>
<td style="text-align: center;">Track</td>
<td style="text-align: center;">HLU-Code</td>
<td style="text-align: center;">O/W-Code</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

<table class="zspec">
<colgroup>
<col style="width: 35%" />
<col style="width: 64%" />
</colgroup>
<thead>
<tr>
<th><img src="_static/spec/media/image1.png" style="width:1.91458in;height:6.91458in" /></th>
<th><p>Diese Datagramme arbeiten ähnlich dem Pin6 Datagramm, jedoch können bis zu 2 Folge HLU Stufen (Zusätzlich zur ‚Basis‘ HLU Stufe) und der Ost/West Code an einem Gleisabschnitt gesendet werden.</p>
<p>Die HLU Codes bitte nebenstehender Tabelle entnehmen.</p>
<p>Per Datagramm mit Mode ‚0b00‘ kann der aktuelle HLU und O/W Code für den jeweiligen Gleisabschnitt (Track) abgefragt werden.</p>
<p>Per Mode ‚0b01‘ wird ein neuer HLU und O/W Code an das Modul (StEin) gesendet. Dieser wird per Ack (0b10) bestätigt, ebenso Abfragen.</p>
<p>Sobald der StEin im ‚Betrieb‘ autonom (eben aufgrund der Balisen Meldungen) die HLU Stufen wechselt, erfolgt die Meldung per Event (0b11).</p>
<p>Hinweis:</p>
<p>Wenn der StEin per Multilimit Datagramm [0x01.0x09] gesteuert wird, so:</p>
<ul>
<li><p>Erfolgen die Rückmeldungen ebenfalls durch dieses Datagramm</p></li>
<li><p>Balisen Meldungen sind in dem Falle NICHT mehr vorhanden,<br />
da ja intern schon abgearbeitet.</p></li>
</ul></th>
</tr>
</thead>
<tbody>
</tbody>
</table>

####  Accessory Signal Control \[0x01.0x0A\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#FF0000">0x01</span></td>
<td style="text-align: center;"><span style="color:#FF0000">0x0A</span></td>
<td style="text-align: center;"><span style="color:#FF0000">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#FF0000">4</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#FF0000">ZubehörNID</span></td>
<td style="text-align: center;"><span style="color:#FF0000">I2C-Adr.</span></td>
<td style="text-align: center;"><span style="color:#FF0000">An.Pkt.</span></td>
<td colspan="4" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">I2C-Adr.</td>
<td style="text-align: center;">An.Pkt.</td>
<td colspan="4" style="text-align: center;">Begriff (Bild, Aspect) Code</td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">I2C-Adr.</td>
<td style="text-align: center;">An.Pkt.</td>
<td colspan="4" style="text-align: center;">Begriff (Bild, Aspect) Code</td>
</tr>
<tr>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZubehörNID</td>
<td style="text-align: center;">I2C-Adr.</td>
<td style="text-align: center;">An.Pkt.</td>
<td colspan="4" style="text-align: center;">Begriff (Bild, Aspect) Code</td>
</tr>
</tbody>
</table>

<span style="color:#FF0000">HINWEIS 2:</span>

<span style="color:#FF0000">Eine Abfrage ist derzeit nicht implementiert.</span>

Hinweis 1:

Derzeit gilt dieser Befehl für die StEin ICA Signal Platinen.

Hinweis 3:

Typischerweise kommt bei Lichtsignale nur ein Ack als Bestätigung aber keine Ablauf Events.

Durch dieses Command können Signale an den StEin ICA Platinen per ‚Bild‘ (Begriff/Aspecht) Kürzel (Code) gestellt werden.

Die jeweiligen Codes kann man den StEin Excel Sheets entnehmen bzw. aus der Accessory Parts Library einlesen.

(In der Accessory Parts Library sind auch passende Bilder und Lang Bezeichnungen enthalten)

Durch M = 0b01, DLC = 6 wird das Signal des Zubehörs (NID) auf den angegeben ‚Begriff‘ gestellt.

I2C-Adr. 🡺 Adresse des I2C Chips, an welchem sich der erste Anschluss Punkt des Signales befindet

An.Pkt. 🡺 Anschlusspunkt, Erste ‚rote‘ Lampe des Signals lt. Excel Config Sheet

Bild Code 🡺 Ist der StEin Dokumentation zu entnehmen.

###  Fahrzeug Control Group \[0x02\]

Die Command Group 0x02 fasst alle Fahrzeugsteuerbefehle zusammen und muss von allen Boostern und Fahrpulten implementiert werden. Diese Gruppe enthält jedoch KEINE Programmierbefehle.

#### Fahrzeug State \[0x02.0x00\]

Mit diesen Datagrammen kann ein Gerät (Fahrpult, PC-Software, …) den aktuellen Status eines Fahrzeuges abfragen. Dies ist insbesondere sinnvoll um Steuer-Konflikte zu erkennen.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">StateFlags (*)</td>
<td colspan="2" style="text-align: center;">CtrlNID</td>
<td colspan="2" style="text-align: center;">CtrlTick</td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Speed</td>
<td colspan="2" style="text-align: center;">F0 … 15</td>
<td colspan="2" style="text-align: center;">F16 ... 32</td>
</tr>
</tbody>
</table>

Wenn M = 0b00, DLC = 2, dann wird der Status des Fahrzeuges mit 'NID' angefragt.

Wenn M = 0b11, DLC = 8, dann sendet die Zentrale die Status Antwort für das jeweilige Fahrzeug.

In der Antwort gibt die CtrlNID an welches Gerät das jeweilige Fahrzeug zuletzt gesteuert hat, der Wert CtrlTick enthält dabei die Anzahl der vergangenen ms seit dem letzten Steuerbefehl des CtrlNID Gerätes.

Hinweis:

Sollte ein Steuergerät für mehr als 65 Sec. (65536ms) keinen Steuerbefehl senden, so wird es zu einem nicht aktiven Steuergerät. In dem Falle sendet die Zentrale nur mehr die CtrlNID und als CtrlTick 0xFFFF.

Die Status Flags sind im Anhang aufgelistet.

Hinweis:

Wenn das Fahrzeug dem MX10 unbekannt ist, so sendet es:

Status Flags=0xFFFF, CtrlNId=0xFFFF, CtrlTick=0x0000.

In diesem Falle muss das Steuernde Gerät (PC Programm, Fahrpult, …) die Fahreigenschaften per Mode Command festlegen.

##### State Flags

| **Bit** | **Info Command**                        |
|--------:|-----------------------------------------|
|  0 .. 7 | Consist NId & 0xFF                      |
|       8 | BiDi                                    |
|       9 | ZACK                                    |
|      10 | Richtungs Anweisung (Client an MX10)    |
|      11 | Aktuelle Gleisrichtung (MX10 an Client) |
|      12 |                                         |
|      13 |                                         |
|      14 |                                         |
|      15 | E-Stopp                                 |

#### Fahrzeug Mode \[0x02.0x01\]

Diese Datagramme dienen der Abfrage bzw. dem Einstellen der Fahrzeug-Betriebsart.

Damit das MX10 ein Fahrzeug steuern kann, müssen Ihm die Betriebsparameter bekannt sein.

Eine PC-Software kann/muss die Fahrzeug Betriebs-Parameter festlegen!!!

Dazu kann sie entweder diese zuerst abfragen und nur ‚unbekannte‘ Parameter ergänzen, oder schlicht und einfach ‚Ihre‘ Parameter rücksichtslos als Command senden.

In jedem Falle arbeitet das MX10 mit den zuletzt definierten (empfangenen) Fahrzeugparametern und speichert diese bei Betriebsende.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">5</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">M1</td>
<td style="text-align: center;">M2</td>
<td style="text-align: center;">M3</td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">5</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">M1</td>
<td style="text-align: center;">M2</td>
<td style="text-align: center;">M3</td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch Mode=0b00 kann das Steuergerät die aktuellen Betriebsparameter für ein Fahrzeug abfragen. Bei einer Antwort mit M1=0x00 und M2=0x00 ist dem MX10 das jeweilige Fahrzeug unbekannt.

##### Mode 1 Flags

<table class="zspec">
<colgroup>
<col style="width: 12%" />
<col style="width: 87%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Bit</strong></th>
<th style="text-align: center;"><strong>Bedeutung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0 .. 3</td>
<td><p>Speed Steps:</p>
<p>0: ‘unbekannt’</p>
<p>1: 14FS</p>
<p>2: 27FS</p>
<p>3: 28FS</p>
<p>4: 128FS</p>
<p>5: 1024FS</p>
<p>6 - 7: nicht definiert</p></td>
</tr>
<tr>
<td style="text-align: right;">4 .. 7</td>
<td><p>Schienen Format:</p>
<p>0: unbekannt</p>
<p>1: DCC</p>
<p>2: MM2</p>
<p>3: nicht definiert</p>
<p>4: mfx</p>
<p>7: System Use</p></td>
</tr>
</tbody>
</table>

##### Mode 2 Flags

| **Bit** | **Bedeutung**                                            |
|--------:|----------------------------------------------------------|
|  0 .. 7 | Max. Anzahl an Funktionen: Keine (0) bis derzeit max. 32 |

##### Mode 3 Flags

<table class="zspec">
<colgroup>
<col style="width: 12%" />
<col style="width: 87%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Bit</strong></th>
<th style="text-align: center;"><strong>Info Command</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0</td>
<td>Puls Fx (Funktionen werden also Pulskette gesendet, LGB)</td>
</tr>
<tr>
<td style="text-align: right;">1</td>
<td>Analog Fx (Analog Funktionen)</td>
</tr>
<tr>
<td style="text-align: right;">2 .. 3</td>
<td><p>Speed Limit ZIMO / Speed Limit NMRA</p>
<p>0b00 = Kein Speed Limit aussenden,</p>
<p>0b01 = NMRA Speed Limit senden</p>
<p>0b10 = ZIMO Speed Limit senden</p></td>
</tr>
<tr>
<td style="text-align: right;">4</td>
<td>nicht definiert</td>
</tr>
<tr>
<td style="text-align: right;">5</td>
<td>nicht definiert</td>
</tr>
<tr>
<td style="text-align: right;">6</td>
<td>nicht definiert</td>
</tr>
<tr>
<td style="text-align: right;">7</td>
<td>nicht definiert</td>
</tr>
</tbody>
</table>

#### Fahrzeug Speed \[0x02.0x02\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Speed</td>
<td style="text-align: center;">Div</td>
<td style="text-align: center;">0</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Speed</td>
<td style="text-align: center;">Div</td>
<td style="text-align: center;">0</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Wenn M = 0b00, DLC = 2, dann wird die Geschwindigkeit der Lok mit 'NID' angefragt.\
Wenn M = 0b01, DLC = 6, dann wird die Geschwindigkeit der Lok mit 'NID' auf den übergeben Wert gesetzt.\
Wenn M = 0b11, DLC = 6, dann Antwortet die Lok mit 'NID' auf die Abfrage nach Ihrer Geschwindigkeit.

Geschwindigkeiten werden immer mit 10Bit gesendet, in den obersten 6Bit werden zusätzliche Flags gesendet (siehe Anhang Fahrzeug Status Flags). Die jeweilige Umrechnung ins Schienenformat erfolgt im TSE.

Der ‚Div‘ (Byte 5) Wert gibt einen Rangier Divisor an (Z.B.: /2 oder /4) für eine feinere Rangier Auflösung.

##### Speed & Flags

<table class="zspec">
<colgroup>
<col style="width: 12%" />
<col style="width: 87%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Bit</strong></th>
<th style="text-align: center;"><strong>Bedeutung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0 .. 9</td>
<td><p>Fahrzeug Geschwindigkeit.</p>
<p>Hinweis: Für alle Schienenformaten ist der ZIMO Wert 1008 die Max. Fahrstufe, Werte &gt; 1008 werden automatisch auf 1008 skaliert.</p></td>
</tr>
<tr>
<td style="text-align: right;">10</td>
<td><p>Richtungs Anweisung (Client an MX10)</p>
<p>‚0‘ 🡺 Vorwärts, ‚1‘ 🡺 Rückwärts</p></td>
</tr>
<tr>
<td style="text-align: right;">11</td>
<td><p>Aktuelle Gleisrichtung (MX10 an Client)</p>
<p>‚0‘ 🡺 Vorwärts, ‚1‘ 🡺 Rückwärts</p></td>
</tr>
<tr>
<td style="text-align: right;">12</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">13</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">14</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">15</td>
<td>Fahrzeug E-Stopp</td>
</tr>
</tbody>
</table>

####  Fahrzeug Basis Funktion Abfragen \[0x02.0x03\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="4" style="text-align: center;">Status für Fx0 bis Fx31</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Wenn M = 0b00, DLC = 2, dann wird der Funktionsstatus der Lok mit 'NID' abgefragt\
Wenn M = 0b11, DLC = 6, dann antwortet die Lok auf eine Statusabfrage.

Dieses Datagramm dient nur der ‚schnellen‘ Abfrage des aktuellen Fahrzeug Funktionszustandes.

Ein ‚Cmd‘ (Befehl) ist NICHT vorgesehen!!

Die 32 Bits enthalten in den Datenbytes 3 bis 6 den jeweiligen Status der Lok-Funktionen 0 bis 31. Wobei das höchste Bit im DB3 die Funktion 0 enthält und das niedrigste Bit in DB6 die Funktion 31 darstellt.

#### Fahrzeug Funktion Schalten \[0x02.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x04</td>
<td>0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">FxNr</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x04</td>
<td>0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">FxNr</td>
<td colspan="2" style="text-align: center;">FxVal</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x04</td>
<td>0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">FxNr</td>
<td colspan="2" style="text-align: center;">FxVal</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Wenn M = 0b00, DLC = 4, dann wird die Funktion der Lok mit 'NID' und der Funktion 'Nr.' abgefragt.\
Wenn M = 0b01, DLC = 6, dann wird die Lokfunktion 'FxNr' der Lok 'NID' auf den angegebenen Wert gesetzt.\
Wenn M = 0b11, DLC = 6, dann antwortet die Lok auf eine Funktionswert Abfrage.\
Wobei FxVal = 0x00 immer 'Aus' bedeutet, FxVal ungleich 0x00 sind vom jeweiligen Lok-Decoder abhängig, für 'normale' DCC und MM Lok Decoder werden diese als Funktion 'Ein' interpretiert.

Die ‚FxNr‘ ist für diesen Befehl in mehrere Bereiche aufgeteilt:

| Von FxNr | Bis FxNr | Beschreibung | Gültige Werte |
|---:|---:|----|---:|
| 0 | 31 | Die bekannten ‚normalen‘ Funktionen, die maximal Fx Nummer ist dabei vom jeweiligen Format abhängig. | Ein/Aus |
|  |  |  |  |
| 256 | 512 | 256 Analog Funktionen | 0 … 255 |
|  |  |  |  |
| 32768 | 65536 | Binäry States (siehe NMRA 9.2.1) | Ein/Aus |
|  |  |  |  |

####  Fahrzeug Sonder-Funktion Schalten \[0x02.0x05\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x05</td>
<td>0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">SxNr</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x05</td>
<td>0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">SxNr</td>
<td colspan="2" style="text-align: center;">SxVal</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x05</td>
<td>0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">SxNr</td>
<td colspan="2" style="text-align: center;">SxVal</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 10%" />
<col style="width: 53%" />
<col style="width: 24%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Von SxNr</p></th>
<th style="text-align: center;"><p>Bis SxNr</p></th>
<th style="text-align: center;"><p>Beschreibung</p></th>
<th style="text-align: center;"><p>Gültige Werte</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>1</p></td>
<td style="text-align: right;"></td>
<td><p>Manual</p></td>
<td><p>0 = ‚AUS‘</p>
<p>1 = ‚EIN‘</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>2</p></td>
<td style="text-align: right;"></td>
<td><p>Rangierfunktion</p></td>
<td><p>0 = ‚AUS‘</p>
<p>1 = ‚AzBz‘</p>
<p>2 = ‚Half‘</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>3</p></td>
<td style="text-align: right;"></td>
<td><p>ZIMO Ost/West Vorgabe</p></td>
<td><p>0 = Keine Änderung</p>
<p>1 = Richtung ‚Ost‘</p>
<p>2 = Richtung ‚West‘</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

#### Fahrzeug Aktiv \[0x02.0x10\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">Fahrzeug-NID</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">Fahrzeug-NID</td>
<td colspan="2" style="text-align: center;">Mode</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Jedes Steuergerät (Fahrpult/Computer) sollte diesen Befehl für ‚aktive‘ Fahrzeug etwa alle 500 … 1000ms aussenden. Dieses Kommando bewirkt, dass dieses Fahrzeug zumindest in Priorität 1 im MX10 verbleibt.

Wenn ein Steuergerät ein Fahrzeug aktiv steuern will, so muss es zuerst abfragen, ob das Fahrzeug nicht schon von einem anderen Gerät gesteuert wird. Wenn die Abfrage NICHT innerhalb von 500mS beantwortet wird, so wird das Fahrzeug von keinem anderen Gerät gesteuert und kann aktiviert werden.

Wenn die Abfrage beantwortet wird (Mode = 1), so ist das Fahrzeug auf einem anderen Gerät aktiv. Dies ist an sich eine reine Absicherung, da jedes Steuergerät sowieso periodisch für die von Ihm gesteuerten Fahrzeuge eine ‚Aktiv‘ Meldungen senden muss.

Wenn ein Steuergerät ein ‚aktives‘ Fahrzeug übernehmen will, so muss es das ‚Übernahme‘ Kommando senden (Mode = 0x10).

| **Mode** | **Controller**                                                   |
|---------:|------------------------------------------------------------------|
|     0x00 | Abfrage                                                          |
|     0x01 | Aktiv Meldung (Ablocken anderer Fahrpult, Vordergrund Priorität) |
|     0x10 | Übernahme Anforderung                                            |
|     0xAA | Refresh                                                          |
|     0xD1 | Set Priority 1 (Vordergund)                                      |

##### ACHTUNG!!! Unterscheidung Stellwerk/Fahrpult

Dieser Befehl ist die WESENTLICHSTE Unterscheidung zwischen einer Stellwerks- und einer Fahrpult-Anwendung (egal ob am PC oder Tab, …).

Eine Fahrpult Anwendung MUSS die Übernahme/Übergabe Prozedur implementieren, da sonst andere Fahrpulte kommentarlos gegensteuern können.

Eine Stellwerk Software muss Fahrzeuge nicht zwangsweise ‚aktiv‘ melden, sofern sie mit manuellen Eingriffen umgehen kann.

Unter Anwendung der Übergabe/Übernahme Technik, kann immer nur jenes Fahrpult ein Fahrzeug steuern, für welches den ‚aktiv Focus‘ hat.

Ohne der Übergabe/Übernahme Logik, inkl. der aktiv Meldung, kann jederzeit ein anderes Steuergerät Fahrstufen und/oder Funktionen ändern. Es ist dann Aufgabe der jeweiligen Software mit solchen Änderungen umzugehen. Abweichungen zwischen eigenen ‚SOLL‘ Zustand und gemeldeten ‚IST‘ Zustand müssen entsprechend abgebildet werden bzw. im weiteren Ablauf der Software berücksichtigt werden.

#### Fahrzeug im Rückholspeicher \[0x02.0x11\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Fahrzeug1NId</td>
<td colspan="2" style="text-align: center;">Fahrzeug2NId</td>
<td colspan="2" style="text-align: center;">Fahrzeug3NId</td>
<td colspan="2" style="text-align: center;">Fahrzeug4NId</td>
</tr>
</tbody>
</table>

Durch dieses Kommando können Geräte dem MX10 mitteilen, welche Fahrzeuge sie im Rückholspeicher haben.

Alle angeführten Fahrzeuge werden vom MX10 in die Prioritätsstufe ‚1‘ gesetzt und verbleiben dort bis alle

Fahrzeug Befehle (Geschwindigkeit, Funktionen, …) zumindest 3x ausgesendet wurden. Danach werden sie im normalen Prioritätsschema (siehe MX10 Prioritätslogik) weiter ausgesendet.

#### Fahrzeug Last Controller \[0x02.0x12\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x12</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x12</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">ControllerNId</td>
<td colspan="2" style="text-align: center;">Sekunden</td>
</tr>
</tbody>
</table>

Mit diesem Befehl kann ein Gerät abfragen, welches andere Gerät das Fahrzeug zuletzt gesteuert hat.

##### Type

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 92%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Controller</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">1</td>
<td><p>Es wird der ‚aktuellste‘ Controller gemeldet (Egal ob MX32 oder Computer)</p>
<p>ControllerNId ist die NId des jeweiligen Controllers bzw. ‚0‘ wenn das Fahrzeug bisher nicht gesteuert wurde.</p></td>
</tr>
<tr>
<td style="text-align: right;">2</td>
<td><p>Es wird das ‘letzte’ System Gerät gemeldet (MX10, MX32, StEin)</p>
<p>Die ControllerNId ist die NetworkNId jenes MX10, MX32, StEin, welches das Fahrzeug zuletzt gesteuert wurde.</p></td>
</tr>
<tr>
<td style="text-align: right;">3</td>
<td><p>Es wird der ‘letzte’ Computer gemeldet.</p>
<p>Die ControllerNId ist die NetworkNId jenes Computers, welches das Fahrzeug zuletzt gesteuert wurde.</p></td>
</tr>
</tbody>
</table>

In der Antwort wird auch die Zeitspanne seit dem letzten Steuerkommando gemeldet. Diese Zeitspanne in Sekunden ist ‘0’, sofern noch kein Gerät das Fahrzeug gesteuert hat.

#### Fahrzeug löschen \[0x02.0x14\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">Mode</td>
<td colspan="2" style="text-align: center;">CheckSum</td>
</tr>
<tr>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">State</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesen Datagrammen kann ein Fahrzeug in der Zentrale gelöscht werden.

Dabei gilt:

ObjectNId ist die NId jener Zentrale, in welcher das Objekt zu löschen ist. Wenn 0xC000 angegeben wird, so gilt dies für alle Zentralen im System.

FahrzeugNId ist die NId jenes Fahrzeuges, welches zu löschen ist.

CheckSum = ObjectNId XOR (NOT FahrzeugNId).

Dieser Befehl wird per ACK NACH Abschluss der Operation in der angegebenen Zentrale bestätigt.

State bedeutet:

- 0x0001 🡺 Gelöscht

- 0xFFFF 🡺 Löschen nicht möglich

### Free Group \[0x03\]

Derzeit frei für Protokoll Erweiterungen

### Train Control Group \[0x05\]

Diese Datagramm Gruppe dient der Verwaltung von Zügen (Verbund Objekten).

So wie bei allen anderen Gruppen kann die Anzahl der im System gespeicherten Züge über den Group Count

(Data Group Datagramm \[0x07.00\]) abgefragt werden. Ebenso können die NId’s der vorhandenen Züge mit den Datagrammen Item List bei Index/NId abgefragt werden.

Züge bestehen aus zumindest 2 Dekodern (typischerweise Fahrzeug Dekoder, keine Funktionsdekoder sind jedoch ebenso möglich). Jeder Zug hat einen ‚Eigentümer‘, dies kann ein bestimmtes MX32 sein, ein PC oder eine andere Steuereinheit, welche Zugriff auf Fahrzeuge hat.

Das MX10 kann bis zu 256 solcher Züge verwalten und speichern. Jeder Zug darf im Grunde aus allen im MX10 vorhandenen Fahrzeug/Funktionsdekodern bestehen. Sinnvoll sind jedoch nur Züge mit bis zu maximal 16 FAHR Dekodern, da sonst schon alleine die im Gleissignal (DCC) vorhandene (besser nicht vorhandene) Bandbreite zu einem sichtbaren ruckeln der Fahrzeuge führt.

#### Train Part List \[0x05.0x01\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td style="text-align: center;">Idx</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">7</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">OwnerNId</td>
<td style="text-align: center;">Flag</td>
<td style="text-align: center;">Idx</td>
</tr>
</tbody>
</table>

<a href="#x05.0x01-type-definition-für-zug-fahrzeug-suche">\[0x05.0x01\], Type Definition für Zug Fahrzeug Suche</a>

Mit diesem Datagramm können die ‚Teile‘ eines Zuges abgefragt werden.

Die Antwort enthält die ‚DecoderNId‘ (Fahrzeug/Funktionsdecoder Adresse) und wer den jeweiligen Zug angelegt hat.

#### Train Part Find \[0x05.0x02\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">OwnerNId</td>
<td colspan="2" style="text-align: center;">State</td>
</tr>
</tbody>
</table>

<a href="#x05.0x02-type-definition-für-fahrzeug-zug-suche">\[0x05.0x02\], Type Definition für Fahrzeug Zug Suche</a>

Mit diesen Datagrammen kann abgefragt werden, ob ein Fahrzeug zu einem Zug (Traktion) gehört.

Wenn das Fahrzeug zu keinem Zug gehört, so ist im ACK die ZugNId = 0xFFFF.

Unter Decoder sind sowohl Fahrzeug Decoder als auch reine Funktionsdecoder zu verstehen.

Die jeweilige NId ist entsprechend der schon definierten Regeln anzugeben.

#### Train Create \[0x05.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">ZugNum</td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZugNum</td>
<td colspan="2" style="text-align: center;">OwnerNId</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch diese Datagramme kann ein ‚neuer‘ Zug angelegt werden.

Damit kann ein Bediengerät einen neuen Zug anlegen.

Die ZugNum ist dabei jene Nummer, welche das Endgerät nutzen will, die ZugNId ist Systemweit eindeutig.

Hinweis: Es sind nur ‚CMD‘ und ‚ACK‘ erlaubt.

#### Train Owner Change \[0x05.0x03\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">NewOwnerNId</td>
<td colspan="2" style="text-align: center;">ZugNumFlag</td>
<td colspan="2" style="text-align: center;">Flag’s</td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">NewOwnerNId</td>
<td colspan="2" style="text-align: center;">ZugNumFlag</td>
<td colspan="2" style="text-align: center;">Flag’s</td>
</tr>
</tbody>
</table>

<a href="#x05.0x03-type-definition-für-zug-eigentümer">\[0x05.0x03\], Type Definition für Zug ‘Eigentümer’</a>

#### Train Part Head \[0x05.0x05\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch diese Datagramme kann:

- Abgefragt werden, welches Fahrzeug den ‚Kopf‘ des Zuges bildet

- Oder dieser gesetzt bzw. gelöscht werden.

#### Train Part Set \[0x05.0x08\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">State</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Durch dieses Datagramm wird ein Decoder (Fahrzeug, Funktionsdecoder) einem Zug hinzugefügt.

(Es sind nur ‚CMD‘ und ‚ACK‘ erlaubt).

Hinweise:

- Wenn das MX10 den Zug nicht kennt, so wird dieser automatisch angelegt.

- Wenn das MX10 den Decoder nicht kennt, so wird das hinzufügen abgelehnt (State = 0xFFFF)

#### Train Part Data \[0x05.0x09\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
</tbody>
</table>

Mit diesem Datagramm können die Eigenschaften für ein Fahrzeug im Zug abgefragt bzw. geändert werden.

Fahrzeug Eigenschaften (Type):

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 53%" />
<col style="width: 37%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Type</p></th>
<th style="text-align: center;"><p>Beschreibung</p></th>
<th style="text-align: center;"><p>Werte</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x0001</p></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x0002</p></td>
<td><p>‚Eigentümer‘ des Zuges ist</p></td>
<td><p>NId des Eigentümers</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x0003</p></td>
<td><p>Zug Nummer des ‚Eigentümers‘</p></td>
<td><p>Zug Nummer</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x0010</p></td>
<td><p>Richtungsverhalten</p></td>
<td><p>0 = Richtung 1:1</p>
<p>1 = Richtung ‚verdreht‘</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x0011</p></td>
<td><p>Relative Geschwindigkeit in Prozent</p></td>
<td><p>100 = 100% 🡺 Keine Änderung</p>
<p>110 = 110% 🡺Fahrstufe +10%</p>
<p>90 = 90% 🡺 Fahrstufe -10%</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p><span style="color:#FF0000">0x10nn</span></p></td>
<td><p><span style="color:#FF0000">Einstellungen für Funktionen</span></p>
<p><span style="color:#FF0000">NICHT Implementiert</span></p></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

#### Train Part Del \[0x05.0x0F\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">D</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x0F</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">0</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0x0F</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ZugNId</td>
<td colspan="2" style="text-align: center;">DecoderNId</td>
<td colspan="2" style="text-align: center;">State</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesen Datagrammen wird ein Fahrzeug aus der Traktion entfernt.

#### Train Status Bits

Diverse Train Datagramme haben ein Status Feld. Dieses ist wie folgt aufgebaut:

<table class="zspec">
<colgroup>
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 3%" />
<col style="width: 4%" />
<col style="width: 19%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 3%" />
<col style="width: 4%" />
<col style="width: 4%" />
<col style="width: 6%" />
</colgroup>
<thead>
<tr>
<th colspan="16" style="text-align: center;">Status Bits</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">15</td>
<td style="text-align: center;">14</td>
<td style="text-align: center;">13</td>
<td style="text-align: center;">12</td>
<td style="text-align: center;">11</td>
<td style="text-align: center;">10</td>
<td style="text-align: center;">9</td>
<td style="text-align: center;">8</td>
<td style="text-align: center;">7</td>
<td style="text-align: center;">6</td>
<td style="text-align: center;">5</td>
<td style="text-align: center;">4</td>
<td style="text-align: center;">3</td>
<td style="text-align: center;">2</td>
<td style="text-align: center;">1</td>
<td style="text-align: center;">0</td>
</tr>
<tr>
<td colspan="8" style="text-align: center;">Zugnummer des Eigentümers</td>
<td style="text-align: center;">Richtungsumkehr</td>
<td colspan="7" style="text-align: center;">Geschwindigkeitskorrektur: 1 – 100%</td>
</tr>
</tbody>
</table>

Eine Status 0xFFFF bedeutet in jedem Falle eine negative Antwort.

### Track Signal Engine Group \[0x06\]

In dieser Gruppe sind alle Schienensignal-Funktionen zusammengefasst.

Insbesondere sind dies die verschiedenen Methoden um Decoder zu programmieren, Firmwareupdates durchzuführen und Soundprojekte zu laden.

Hinweis: unter UDP Group 0x16 befinden sich einige erweiterte TSE Datagramme für die LAN Schnittstelle.

##### Definition für ‚Cfg Num‘:

Für die CfgNum wird ein 24Bit Wert verwendet, damit können theoretisch 16777215 unterschiedliche Konfigurationswerte adressiert werden.

Die Interpretation dieser Adresse ist vom jeweiligen Schienenformat abhängig.

Bei DCC werden die ersten 1024 Adressen gemäß NMRA in CV#1 (bzw. CV#17, CV#18 bei langen Adressen) verwendet.

Bei DCC Config Adressen \> 1024 werden diese als indexierte CV interpretiert. Dazu werden die CV’s \#31, \#32 auf den Wert der übergeben Adresse Modulo 256 gesetzt.

#### TSE Track Mode \[0x06.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Pin</td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Mode</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Mode</td>
<td colspan="2" style="text-align: center;">Voltage</td>
<td colspan="2" style="text-align: center;">Current</td>
</tr>
</tbody>
</table>

Durch M=0b00 kann der aktuelle Status der Track Signal Engine abgefragt werden.

Der Pin gibt an welcher MX10 Anschluss in den gewünschten Mode geschalten werden soll.

ACHTUNG:

Nicht jeder Pin kann alle Betriebsmodi ausführen.

Durch Mode wird der jeweilige Betriebsmode festgelegt.

Im Acknowledgement ist die jeweilige Spannung (in mV) und der Maximal Strom (in mA) enthalten.

##### Track Modi

| **Mode** | **Controller**          |
|---------:|-------------------------|
|        0 | Service Mode beenden    |
|        1 | Service Mode aktivieren |

#### TSE Control \[0x06.0x01\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;"></th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Per Request kann der ‚letzte‘ TSE Fehler abgefragt werden.

Eventuelle Fehler meldet die TSE Logik per Event.

ObjNId gibt an welcher TSE gemeint ist, typischerweise ist dies die ObjNId vom Master MX10.

#### TSE Info/Error \[0x06.0x02\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 15%" />
<col style="width: 18%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5/DB6</th>
<th style="text-align: center;"></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;">Info Code</td>
<td style="text-align: center;">Info Data</td>
</tr>
</tbody>
</table>

##### Track Modi

| **Info Code** | **Bedeutung** |
|---:|----|
| 0x0000 | No Info/Error |
| 0x0001 | Prog Init, insbsondere Umschalten Normal Betrieb / Service Mode |
| 0x1001 | Strom/Spannung anpassen |
| 0x1002 | Strom/Spannung angepaßt |
| 0x1003 | Programming Idle |
| 0x1004 |  |
|  |  |
| 0x2000 |  |
| 0x2100 |  |
| 0x2200 |  |
|  |  |
| 0x3000 |  |
| 0x3100 |  |
| 0x3200 |  |
|  |  |
| 0x4000 |  |
| 0x8100 | Programming Engine Busy, weitere Programmieraufträge werden abgelehnt |
| 0x8200 |  |
| 0x8300 |  |
| 0x8400 |  |
| 0x9000 |  |
|  |  |
| 0xF000 | Fehler: Strom Spannung einstellen |
| 0xF100 | Fehler: Ungültiges Fahrzeug |
| 0xF101 | Fehler: Ungültige CV Nummer |
| 0xF110 | Fehler: Kein Ack nach allen Retries |
| 0xF200 | Fehler: Service Mode Illegales Gerät |
| 0xF201 | Fehler: Service Mode Read Error 1 |
| 0xF203 | Fehler: Service Mode Read Error 2 |
| 0xF204 | Fehler: Service Mode Write Error 1 |
| 0xF205 | Fehler: Service Mode Write Error 2 |
|  |  |
| 0xF300 | Fehler: Op Mode Write 16, Falsche Ziel Adresse |

#### TSE Prog Clear \[0x06.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">Options</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNId</td>
<td colspan="2" style="text-align: center;">Options</td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Mit diesem Befehl (M=0b01) werden die im MX10 gespeicherten CV Werte des entsprechenden Fahrzeuges (FahrzeugNID) gelöscht.

Options = 0x1000: Lösche alle CV Werte, alle anderen ohne Wirkung

#### TSE Prog Write Bit \[0x06.0x06\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Bit Code:

Bit 0: Wert des zu schreibenden Bits (0/1)

Bit 1..3: Bit Nummer

#### TSE Prog Read Byte \[0x16.0x08\]

Mit den TSE Read Befehlen können CV’s aus einem Decoder gelesen werden.

Ob dies per POM (Default) oder Service Mode Befehlen geschehen soll entscheidet der gewählte TSE Mode (Cmd=0x00).

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 21%" />
<col style="width: 14%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9..DB10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">10</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
</tbody>
</table>

Das Kommando (0b01) veranlasst, dass die Zentrale (NID) einen ‚Config Read‘ Befehl an den Schienendecoder (FahrzeugNID) sendet.

Solange der Lesebefehl ‚aktiv‘ ist, wird durch ‚TSE Info’s der Fortschritt gemeldet.

Sobald die Zentrale den gewünschten Config Wert hat wird dies durch ein ‚TSE Read ACK‘ Telegramm gemeldet.

#### TSE Prog Write Byte \[0x16.0x09\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
</tbody>
</table>

Das Kommando (0b01) veranlasst, dass die Zentrale (NID) einen ‚Config Write‘ Befehl an den Schienendecoder (FahrzeugNID) sendet.

Solange der Schreibbefehl ‚aktiv‘ ist, wird durch ‚TSE Info’s der Fortschritt gemeldet.

Sobald die Zentrale den gewünschten Config Wert geschrieben wird dies durch ein ‚TSE Write ACK‘ Telegramm gemeldet.

ACHTUNG:

Nach Read/Write Befehlen sollte das jeweilige Steuergerät (MX32, PC, …) eine Pause von ca. 200mS einhalten. Dies dient dazu, dass andere Schienenbefehle abgearbeitet werden können.

#### TSE Write 16 Bit \[0x06.0x0E\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x0D</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x0D</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Befehl um Adresse eines Fahrzeuges zu ändern.

Dieser Befehl darf nur genutzt werden um zwischen langen (CV17/CV18) Adressen zu wechseln.

sämtliche anderen Adress Änderungen sind durch normale CV Operationen abgedeckt und werden daher von diesem

Befehl nicht unterstützt

#### TSE Find \[0x06.0x10\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Abkippsuche

##### Sub Commands

| **SubCmd** | **Bedeutung**                       |
|-----------:|-------------------------------------|
|     0x0010 | Sende ‚alte‘ Suchbefehle            |
|     0x1000 | Sende ‚neue‘ Suchbefehle            |
|     0x1001 | Such Time Stamp                     |
|     0x1100 | Gefundenes Fahrzeug                 |
|     0x1FFF | Fahrzeug Suche beenden/beendet      |
|            |                                     |
|     0x0100 | Bestandssuche: Starten              |
|     0x0101 | Bestandssuche: Rückmeldung          |
|     0x0102 | Bestandssuche: Adresse Ändern(XF 5) |
|     0x010F | Bestandssuche: beenden              |
|            |                                     |
|     0x0180 | ZACK Scan                           |
|     0x0181 | ZACK Found                          |
|            |                                     |

#### TSE BiDi Logon Control \[0x06.0x11\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4/6</td>
<td colspan="2" style="text-align: center;">Action</td>
<td colspan="2" style="text-align: center;">Count</td>
<td colspan="2" style="text-align: center;">[Intervall]</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">Action</td>
<td colspan="2" style="text-align: center;">Count</td>
<td colspan="2" style="text-align: center;">Intervall</td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">Action</td>
<td colspan="2" style="text-align: center;">Count</td>
<td colspan="2" style="text-align: center;">Intervall</td>
</tr>
</tbody>
</table>

| **Action** | **Funktion** |
|:--:|----|
| 0x0100 | Start, Fortlaufend, mit System Default Settings |
| 0x0101 | Start, Fortlaufend, mit System Default Settings, SessionId + 5 |
| 0x0102 | Start, Count: Anzahl der Aussendungen, Intervall \[x100mS\] Zeitabstand zwischen Aussendung |
| 0x0000 | Stop |

Count gibt an wie viele Versuche gemacht werden sollen (Anzahl der zu sendenten DCC Pakete ‚Such‘ Pakete).

Sofern Count = 0 werden defaultmäßig 64 Suchbefehle ans Gleis gesendet

#### TSE BiDi Logon Result \[0x06.0x12\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x12</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Ctrl[4] Vendor[12]</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td colspan="4" style="text-align: center;">Decoder UId</td>
</tr>
</tbody>
</table>

In DB1, 2 ist ein Control Code und der Hersteller hinterlegt.

Die Hersteller Nummer wird in den unteren 12 Bits gesendet, der Control Code in den obersten 4 Bit.

Control Code ‚0‘: RailCom Logon erkannt (LocoNId = 0)

Control Code ‚1‘: RailCom Short Info empfangen (LocoNId = Wunschadresse)

#### TSE BiDi Logon Assign \[0x06.0x13\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x12</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="4" style="text-align: center;"></td>
</tr>
</tbody>
</table>

#### TSE BiDi Decoder GUI \[0x06.0x14\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td colspan="2" style="text-align: center;">Action</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0x11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td colspan="2" style="text-align: center;">Action/Error</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0x10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4..</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td colspan="2" style="text-align: center;">Error</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit dem Befehl (Mode=0b10) startet das MX10 die Decoder GUI Abfrage.

Sofern der Befehl im MX10 implementiert ist und der angesprochene Decoder über RailCom verfügt, antwortet das MX10

mit einem ACK und der gewünschten Action, ansonsten mit einem Error Code.

Während dem Transfer sendet das MX10 eventuell Events mit einem Error Code, sofern ein Fehler vorkommt.

Hinweis:

Die Fehler Code Liste kann ergänzt werden, sofern in der Praxis weitere Fehlersituationen auftauchen.

Alle Fehler Codes starten mit 0xFnnn, somit kann eine Anwendung diese auch einfach erkennen.

| **Action** | **Funktion** |
|:--:|----|
| 0x0100 | Abfrage ZIMO GUI Version 1 (Dont Use) |
| 0x0101 | Abfrage ZIMO GUI Version 2 |
| 0x0201 | Abfrage RCN 218 Decoder GUI |
| **Error** |  |
| 0xF000 | Anforderung aktuell nicht ausführbar, z.B.: MX10 führt schon mehrere abfragen aus, RailCom Empfang erfordert aktuell zu viel Prozessorleistung, … |
| 0xF001 | No Decoder RailCom |
| 0xF010 | Timeout für Init (Decoder reagiert nicht auf Abfrage Befehl) |
| 0xF011 | Timeout für ‚Daten‘ (Entweder RailCom Empfangsproblem, oder Decoder sendet ‚Unsinn‘) |

#### TSE BiDi Decoder GUI Progress \[0x06.0x15\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x14</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">LocoNId</td>
<td style="text-align: center;">Type</td>
<td colspan="5" style="text-align: center;">Progress</td>
</tr>
</tbody>
</table>

Mit diesem Datagramm vermeldet das MX10 den Fortschritt bei der Decoder GUI Abfrage.

Diese Datagramm wird vom MX10 ‚regelmäßig‘ versendet. Sofern der Transfer ‚normal‘ verläuft erfolgt dies etwa alle

16 DCC Datagramme, welche an den jeweiligen Decoder gesendet werden.

<table class="zspec">
<colgroup>
<col style="width: 15%" />
<col style="width: 84%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><strong>Progress</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><strong>Bit</strong></td>
<td style="text-align: center;"><strong>Inhalt</strong></td>
</tr>
<tr>
<td style="text-align: center;">0..11</td>
<td style="text-align: center;">Anzahl Tx Pakete (Gesendete DCC Pakete an die angegebene Adresse)</td>
</tr>
<tr>
<td style="text-align: center;">12..23</td>
<td style="text-align: center;">Anzahl Rx Pakete (Anzahl der empfangenen RailCom Pakete von der angegeben Adresse)</td>
</tr>
<tr>
<td style="text-align: center;">24..31</td>
<td style="text-align: center;">CRC lt. Decoder</td>
</tr>
<tr>
<td style="text-align: center;">32..39</td>
<td style="text-align: center;">CRC lt. Berechnung</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

#### TSE BiDi Decoder GUI Log \[0x06.0x16\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Num</td>
<td style="text-align: center;">State</td>
<td colspan="2" style="text-align: center;">Quadrupel 1</td>
<td colspan="2" style="text-align: center;">Quadrupel 2</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Sofern aktiviert, versendet das MX10 die GUI Rohdaten Information mit diesem Datagramm.

HINWEIS:!

Dieses Datagramm muss bei der Abfrage ‚Aktiviert‘ werden, da es zu einer relativ hohen CAN Bus Auslastung führt!!

(ca. 50 Datagramme/Sekunde)

 

LocoNId: Betroffenes Fahrzeug

State: Muss noch festgelegt werden

Num: Nummer des Quadrupels

Q-Data1/2: Dateninhalt der beiden Quadrupels

Der State ist derzeit nicht festgelegt, da ich in diesem Byte je nach Testfall andere Informationen hinterlege.

NORMALERWEISE!!

enthält der State die Anzahl an Wiederholungen die notwendig waren um ein gültiges Quadrupel zu empfangen.

BZW. 0xFF wenn die Versuche abgebrochen worden sind

(Derzeit nach 16 Versuchen, wobei diese immer längere Zeitabstände haben, ähnlich der Festlegung für CV lesen)

#### TSE Prog Read-X \[0x06.0x18\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 21%" />
<col style="width: 14%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9..DB10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Führt einen ‚erweiterten‘ CV Read aus

#### TSE Prog Write-X \[0x06.0x19\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Führt einen ‚erweiterten‘ CV Write aus

#### TSE BiDi Raw Data, Broadcast \[0x06.0x1D\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x1D</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">5</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td style="text-align: center;">Pin</td>
<td colspan="2" style="text-align: center;">Data</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesem Datagramm meldet das MX10 BiDi Roh Daten, welche sich im Broadcast Channel befinden.

Die AbsendeNId im Header gibt an, welches Modul die Daten empfangen hat.

Bei Modulen mit mehreren Pins, ist im Feld Pin anzugeben, welches der Pins die Daten empfangen hat.

#### TSE BiDi Raw Data, Data Channel \[0x06.0x1E\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 6%" />
<col style="width: 13%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1/DB2</th>
<th style="text-align: center;">DB3</th>
<th colspan="2" style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x1E</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td style="text-align: center;">Loco/AccNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">L</td>
<td style="text-align: center;">N1</td>
<td colspan="4" style="text-align: center;">Data</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">1 .. 4</td>
<td colspan="4" style="text-align: center;">5, 6, 7, 8, …. 36</td>
</tr>
</tbody>
</table>

Mit diesem Datagramm meldet das System (MX10, StEin, …) RailCom Roh Daten, welche sich im Data Channel befinden.

Die AbsendeNId im Header gibt an, welches Modul die Daten empfangen hat.

Loco/Acc NId gibt an wer die RailCom Daten gesendet hat (Fahrzeug bzw. Zubehör Dekoder)

Bei Modulen mit mehreren Pins, ist im Feld Pin anzugeben, welches der Pins die Daten empfangen hat.

Im oberen Nibbel von DB4 (L) befindet sich die Anzahl GÜLTIGER 6 Bit Gruppen,

Diese ergeben sich aus der RailCom Bit Anzahl / 6 (abgerundet).

Somit sind folgende Werte gültig:

12 Bit RailCom Datagramm 🡺 2

18 Bit RailCom Datagramm 🡺 3

24 Bit RailCom Datagramm 🡺 4

36 Bit RailCom Datagramm 🡺 6

12+12 Bit RailCom Datagramm 🡺 4

12+18 Bit RailCom Datagramm 🡺 5

12+24 Bit RailCom Datagramm 🡺 6

18+18 Bit RailCom Datagramm 🡺 6

12+12 +12 Bit RailCom Datagramm 🡺 6

Das untere Nibbel von DB4 (N1) enthält das erste RailCom Roh Daten Nibbel, welches die erste RailCom Id darstellt.

Alle weiteren RailCom Roh Daten Bits werden von links nach rechts in den Datenbytes 5, 6, 7, 8 eingefügt.

Alle von RailCom nicht benutzten Bits sind mit ‚0‘ zu senden.

Beispiele:

12 Bit Datagramm:

L=2, N1 enthält die Id, DB5 die 8 Datenbits (N1 + DB5 🡺 12 Bit).

DB6, DB7, DB8 sind mit 0 aufzufüllen.

36 Bit Datagramm:

L=6, N1 enthält die Id, DB5…8 die restlichen 32 Bit der gesamten 36 Bit Meldung (N1+DB5, 6, 7, 8)

####  TSE BiDi Raw Data, ACK/NACK \[0x06.0x1F\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0x1F</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">[N]ACK</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesem Datagramm meldet das MX10 BiDi ACK’s bzw. NACK’s.

Allerdings sind reine ACK’s bzw. NACK’s gemäß der aktuellen RailCom Spezifikation praktisch irrrelevant.

Wenn ein Decoder RailCom Datagramme sendet, so hat der damit schon implizit auch ein ‚ACK‘ gesendet.

Ein dezidiertes NACK wurde per 2015.03.19 aus der Spezifikation entfernt.

### Data Group \[0x07\]

#### Group Count \[0x07.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">ObjType</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjType</td>
<td colspan="2" style="text-align: center;">Count</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät abfragen ob das MX10 eine bestimmte Geräte Gruppe (ObjType) kennt. Das MX10 antwortet (M = 0b11) mit Gruppe und der ihm bekannten Anzahl an Geräten in der jeweiligen Gruppe.

Anmerkung: ScrNID ist die Sourcequellen-NID.

Group Count für MX8, MX9 Module liefert bei unbekannter Anzahl (z.B. weil die Anfrage zu früh, Autoscan off, Rückmeldefehler liegt vor,…) das Ergebnis 0xFFFF.

##### ObjType Codes:

| ObjType |  |
|---:|----|
| 0x0000 | Fahrzeuge |
| 0x2F00 | Züge |
| 0x3000 | Zubehör, DCC ‚simpel‘ |
| 0x3200 | DCC ‚eXtended‘ Zubehördecoder |
| 0x5040 | MX8 Module |
| 0x5080 | MX9 Module |
|  |  |
| 0xD000 | ZCan 2.x Module |
|  |  |
|  |  |
| <span style="color:#70AD47">*0x480n*</span> | <span style="color:#70AD47">*Anzahl I2C Adressen am I2C Bus ‘n’ (n=1 … 16max)*</span> |
|  |  |

####  Item List by Index \[0x07.0x01\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">SrcNId</td>
<td colspan="2" style="text-align: center;">GroupNId</td>
<td colspan="2" style="text-align: center;">Index</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">ItemState</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">ItemState</td>
<td colspan="2" style="text-align: center;">LastTick</td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät die Objekt Liste über den Objekt Index im MX10 abfragen.\
Das MX10 antwortet (M = 0b11) mit dem Objekt Index und der NID des Objektes. Dadurch kann ein Gerät eine Liste der dem MX10 bekannten Objekte aufbauen.

Die SrcNId ist jene NId, welche Antworten soll, typischerweise ist das die Zentrale (MX10), könnte aber auch ein

Booster, Fahrpult sein.

Fall 1: Gerät vorhanden

Wenn unter dem abgefragten Index ein Objekt im MX10 vorhanden ist, so liefert es in der Antwort

den Index, die NId des Gerätes und die Anzahl der mS seit der letzten Kommunikation mit dem Gerät.

Fall 2: Gerät nicht vorhanden/unbekannt

Wenn das MX10 unter dem angegeben Index kein Gerät kennt, so liefert es in der Antwort den abgefragten Index, als NId=0xFFFF und ebenso als letzten Kommunikation-Tick 0xFFFF.

Ebenso, wenn der Index außerhalb der ‚Objektgruppe‘ liegt (z.B.: Bei MX8/MX9 sind nur Indexe von 0 … 63) erlaubt), oder die ‚Objektgruppe‘ als solches unbekannt ist.

Hinweis:

Diese Abfrage ist besonders geeignet für Objekte, welche den vorhanden Platz im MX10 aufsteigend belegen. Somit besonders geeignet um sämtliche Fahrzeuge abzufragen.

Diese Abfrage ist schlecht geeignet für Objekte, welche reservierte Plätze im MX10 Speicher belegen, somit generell für Zubehör Artikel (egal ob DCC, StEin, MX8/MX9). Für diese Objekte ist die Abfrage nach NId besser geeignet.

##### StEin Erweiterungen:

<span style="color:#70AD47">*Um die Adressen der StEin Erweiterungen (I2C) zu finden gilt:*</span>

<span style="color:#70AD47">*SrcNId=StEin NId, GroupNId= 0x4800, Index=1 … 128.*</span>

<span style="color:#70AD47">*Ansonsten arbeitet dieser Befehl wie im MX10, die Antworten erfolgen vom jeweiligen StEin Modul*</span>

#### Item List by NId \[0x07.0x02\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;">ItemState</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;">ItemState</td>
<td colspan="2" style="text-align: center;">LastTick</td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät jene NId abfragen, welche nach der angegeben NId gespeichert ist.

Dieser Befehl ist insbesondere für Zubehör Module/Decoder hilfreich.

Die Antwort (M = 0b11) enthält die ‚nächste‘ NId, den jeweiligen Index und sofern vorhanden den letzten ‚Kommunikationstick‘.

Die SrcNId ist jene NId, welche Antworten soll, typischerweise ist das die Zentrale (MX10), könnte aber auch ein

Booster, Fahrpult sein.

Ähnlich wie bei ‚Item List by Index‘ \[0x07.0x01\] gibt es auch hier 2 Antwortmöglichkeiten:

1.  Das MX10 findet ein ‚nächstes‘ Gerät nach der angegeben NId in der gleichen\
    Objektgruppe. In dem Falle liefert es die gefundene NId, den Index und die letzten Kommunikationstick.

2.  Dem MX10 sind keine weiteren Geräte in der Objektgruppe bekannt, die NId verweist auf eine unbekannte Objektgruppe, … In dem Falle antwortet das MX10 mit NId=0xFFFF, Index=0xFFFF und LastTick=0xFFFF.

##### Hinweis zu Verwendung von 0x07.0x01/0x07.0x02:

Beide Befehle erfüllen sehr ähnliche Aufgaben und liefern auch ähnliche Antworten.

Mit ‚Item List by Index‘ wird jedoch ein ‚direkter‘ Speicher Zugriff ausgeführt. An der jeweiligen Speicherstelle können sich Daten (ein Objekt) befinden oder auch nicht. Wenn eine Abfrage auf Index z.B.: Index 10 ‚keine Daten‘ liefert, so können bei Index 11 durchaus noch welche vorhanden sein.

Mit ‚Item List by NId‘, liefert das MX10 solange ‚positive‘ Antworten, wie es weitere Daten findet. ‚Leere‘ Speicherplätze werden dabei übersprungen.

Die Antwort (M = 0b11) enthält die ‚nächste‘ NId, den jeweiligen Index und sofern vorhanden den letzten ‚Kommunikationstick‘.

##### Item State:

|  **Bit** |               |     |
|---------:|---------------|-----|
|   0 .. 3 | Track Format  |     |
|   4 .. 7 | Track Steps   |     |
|        8 | Direction Cmd |     |
|        9 | Direction Ack |     |
| 10 .. 19 | Speed         |     |
| 20 .. 21 | East/West     |     |
|       22 | BiDi          |     |
|       23 | ZACK          |     |
|       24 | E-Stop        |     |
|       25 | Cab E/W       |     |
|       26 | Train         |     |
| 27 .. 30 | Free          |     |
|       31 | Deleted       |     |
|          |               |     |

####  Sub-Item List by NId \[0x07.0x03\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;">Sub-Part</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;">Sub-Part</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;">Data1</td>
<td style="text-align: center;">Data2</td>
</tr>
</tbody>
</table>

Durch M = 0b00 können ‚Teil‘ Funktionen eines Gerätes abgefragt werden.

Dies ist z.B.: Sinnvoll um die I2C Platinen eines StEin Modules abzufragen, oder um die Teilnehmer (Dekoder) eines Verbundes abzufragen.

NId ist die Network Id des abgefragten Moduls (z.B.: StEin)

Sub-Part ist der ‚Unter‘ Modul/Teil (z.B.: I2C Platine)

Für die StEin Module gilt:

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p><strong>Bus</strong></p></th>
<th style="text-align: center;"><p><strong>15</strong></p></th>
<th style="text-align: center;"><p><strong>14</strong></p></th>
<th style="text-align: center;"><p><strong>13</strong></p></th>
<th style="text-align: center;"><p><strong>12</strong></p></th>
<th style="text-align: center;"><p><strong>11</strong></p></th>
<th style="text-align: center;"><p><strong>10</strong></p></th>
<th style="text-align: center;"><p><strong>9</strong></p></th>
<th style="text-align: center;"><p><strong>8</strong></p></th>
<th style="text-align: center;"><p><strong>7</strong></p></th>
<th style="text-align: center;"><p><strong>6</strong></p></th>
<th style="text-align: center;"><p><strong>5</strong></p></th>
<th style="text-align: center;"><p><strong>4</strong></p></th>
<th style="text-align: center;"><p><strong>3</strong></p></th>
<th style="text-align: center;"><p><strong>2</strong></p></th>
<th style="text-align: center;"><p><strong>1</strong></p></th>
<th style="text-align: center;"><p><strong>0</strong></p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>Intern</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="8" style="text-align: center;"><p>I2C Adresse</p></td>
</tr>
<tr>
<td style="text-align: center;"><p>Extern 1</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>1</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="8" style="text-align: center;"><p>I2C Adresse</p></td>
</tr>
<tr>
<td style="text-align: center;"><p>Buchse 1</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>1</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="8" style="text-align: center;"><p>I2C Adresse</p></td>
</tr>
<tr>
<td style="text-align: center;"><p>Buchse 2</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>1</p></td>
<td style="text-align: center;"><p>1</p></td>
<td style="text-align: center;"><p>0</p></td>
<td style="text-align: center;"><p>0</p></td>
<td colspan="8" style="text-align: center;"><p>I2C Adresse</p></td>
</tr>
</tbody>
</table>

####  Data Control \[0x07.0x06\]

Dieses Datagramm dient der Steuerung der (anschließenden) Daten Transfers

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Action</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x06</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Action</td>
<td colspan="2" style="text-align: center;">Status</td>
</tr>
</tbody>
</table>

Der ‚Absender‘ legt per Command fest, welche Datenoperation er ausführen möchte.

Diese Operation bezieht sich immer auf ein Objekt (NID) in der Datenbank eines bestimmten Gerätes (SrcNID).

In erster Linie handelt es sich dabei um die Daten, welche ein MX10 verwaltet, allerdings erlaubt dieses Datagramm auch den direkten Zugriff auf Daten in den MX32ern oder anderen Geräten mit eigener Datenverwaltung (App’s).

Das angesprochene Gerät beantwortet (ACKed) mit einem Status Code.

##### Data Control Actions

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 44%" />
<col style="width: 46%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Action</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Status</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x1000</td>
<td>Data Transfer Open</td>
<td><p>0x0000: Ok</p>
<p>0xFFFF: Abgelehnt</p></td>
</tr>
<tr>
<td style="text-align: right;">0x1F00</td>
<td>Data Transfer Close</td>
<td><p>0x0000: Ok</p>
<p>0xFFFF: Abgelehnt</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x2000</td>
<td><p>Data Group 1 Item</p>
<p>Bitflags für die vorhandenen Daten in Gruppe 1</p></td>
<td>Siehe Data Group 1</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

##### Data Group 1 Item

| **Bit** | **Beschreibung**                            |
|--------:|---------------------------------------------|
|       0 | Name vorhanden                              |
|       1 | Gruppe vorhanden                            |
|       2 | Fahrzeug Bild vorhanden                     |
|       3 | Fahrzeug Tacho vorhanden                    |
|       4 |                                             |
|       5 |                                             |
|       6 |                                             |
|       7 | Fahrzeug Geschwindigkeit (V-Max.) vorhanden |
|       8 | Fahrzeug Geschwindigkeitstabelle vorhanden  |
|       9 |                                             |
|      10 |                                             |
|      11 |                                             |
|      12 |                                             |
|      13 |                                             |
|      14 |                                             |
|      15 |                                             |

####  Data Flags \[0x07.0x07\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">Flags</td>
</tr>
</tbody>
</table>

#### Data Value \[0x07.0x08\]

Mit den ‚Data Value‘ Datagrammen können Objekt (Data) Werte abgefragt bzw. gesetzt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Value</td>
</tr>
</tbody>
</table>

Die ‚SrcNID‘ (Source/Quell Net ID) gibt an welches Gerät die Frage beantworten soll. Typischerweise ist die die NID jener Zentrale, mit welcher der PC verbunden ist. Kann aber vor allem in einem Netzwerk auch ein anderes Gerät (z.B.: Tab, anderer PC) sein.

Mit der ‚NID‘ und dem ‚Type‘ wird angegeben, für welches Gerät und welche Art von Daten abgefragt werden.

##### Data Value Types für Fahrzeuge

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 44%" />
<col style="width: 46%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x0010</td>
<td>Gruppe</td>
<td>Value: 0 … 15, Festlegung in Pult Conf</td>
</tr>
<tr>
<td style="text-align: right;">0x0011</td>
<td>Epoche</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x0012</td>
<td>Antrieb</td>
<td><p>Value=0b00000000: unbekannt</p>
<p>Value=0b00000001: Dampf</p>
<p>Value=0b00000010: Diesel<br />
Value=0b00000100: Elektro<br />
Value=0b00010000: Getriebe Mechanisch</p>
<p>Value=0b00100000: Getriebe Hydraulisch</p>
<p>Value=0b00110000: Getriebe Elektrisch</p></td>
</tr>
<tr>
<td style="text-align: right;">0x0013</td>
<td>Land</td>
<td><p>Value: 2 Zeichen ISO Code<br />
z.B.: Österreich = ‚AT‘ 🡺 0x41540000</p>
<p>Deutschland = ‚DE‘ 🡺 0x44450000</p></td>
</tr>
<tr>
<td style="text-align: right;">0x0014</td>
<td>Gesellschaft</td>
<td>Value: CRC32 über Name</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

##### Data Value Types für Zubehör

| **Type** | **Beschreibung** |
|---------:|------------------|
|          |                  |
|   0x0010 | Gruppe           |
|          |                  |
|          |                  |
|          |                  |
|          |                  |
|          |                  |

#### Data Name (0x10)

Mit den ‚Data Name‘ Datagrammen kann für jedes Fahrzeug, Zubehör, Gerät im System ein Name abgefragt bzw. festgelegt werden.

<span style="color:#FF0000">Dieser Befehl dient nur der CAN internen Kommunikation.</span>

<span style="color:#FF0000">Für die PC Kommunikation ist der Befehl ‚Data Name eXtended‘ zu verwenden.</span>

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Pos</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Pos</td>
<td style="text-align: center;">Z1</td>
<td style="text-align: center;">Z2</td>
<td style="text-align: center;">Z3</td>
<td style="text-align: center;">Z4</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Pos</td>
<td style="text-align: center;">Z1</td>
<td style="text-align: center;">Z2</td>
<td style="text-align: center;">Z3</td>
<td style="text-align: center;">Z4</td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät vom Gerät ‚SrcNID‘ den Namen vom Gerät ‚NID‘ abfragen. Mit ‚Pos‘ gibt es an ab welcher Position es die nächste Zeichengruppe haben will.

Durch M = 0b01 kann ein Gerät einen neuen Namen für das Gerät ‚NID‘ festlegen, dieser wird dann gesendet.

Eine Abfrage (M=0b00) oder Namensänderung (M=0b01) wird durch M=0b11 beantwortet.

#### Item Image Config (0x12)

Mit den ‚Data Image Config‘ Datagrammen können für jedes Fahrzeug, Zubehör, Gerät im System die Bilder übertragen werden.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>0x07</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>0b00</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><p>6</p></td>
<td colspan="2" style="text-align: center;"><p>Src-NId</p></td>
<td colspan="2" style="text-align: center;"><p>Ziel-NID</p></td>
<td colspan="2" style="text-align: center;"><p>Type</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>0x07</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>0b01</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><p>6</p></td>
<td colspan="2" style="text-align: center;"><p>Ziel-NID</p></td>
<td colspan="2" style="text-align: center;"><p>Type</p></td>
<td colspan="2" style="text-align: center;"><p>ImageID</p></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>0x07</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>0b11</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><p>6</p></td>
<td colspan="2" style="text-align: center;"><p>Ziel-NID</p></td>
<td colspan="2" style="text-align: center;"><p>Type</p></td>
<td colspan="2" style="text-align: center;"><p>ImageID</p></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>0x07</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>0b01</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><p>8</p></td>
<td colspan="2" style="text-align: center;"><p>Ziel-NID</p></td>
<td colspan="2" style="text-align: center;"><p>Type</p></td>
<td colspan="4" style="text-align: center;"><p>ImageCRC32</p></td>
</tr>
<tr>
<td style="text-align: center;"><p>0x07</p></td>
<td style="text-align: center;"><p>0x12</p></td>
<td style="text-align: center;"><p>0b11</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><p>8</p></td>
<td colspan="2" style="text-align: center;"><p>Ziel-NID</p></td>
<td colspan="2" style="text-align: center;"><p>Type</p></td>
<td colspan="4" style="text-align: center;"><p>ImageCRC32</p></td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät von dem unter ‚Src-NId‘ angegebenen Gerät die der

‚Ziel-NID‘ zugeordneten Images abrufen.

Durch M = 0b01 wird der ‚Ziel-NID‘ ein Image vom jeweiligen Typ zugeordnet.

Mit M = 0b11 beantwortet das Gerät eine ImageID Abfrage.

Hinweis:

Fahrzeug Bilder können auch per ImageCRC32 abgerufen bzw. festgelegt werden, die Umsetzung auf die ImageID muss im jeweiligen Gerät berechnet werden. Die ‚Quelle‘ für die ImageCRC32 ist dabei immer das ‚große‘ Fahrzeugbild (279x92 Pixel, 16 (wenn MX32/FU berechnet) bzw 24 (wenn PC berechnet) Bit Farben).

##### Image Types

| **Type** | **Beschreibung** |
|---:|----|
| 0x01 | Fahrzeug Bild: Image ID |
| 0x02 | Fahrzeug Bild: Image CRC32 |
| 0x03 | Fahrzeug Tacho: ImageID |
| 0x04 |  |
| 0x10 | Fahrzeug Instrument: Bremsbalken |
| <span style="color:#C00000">0x1F</span> | <span style="color:#C00000">Fahrzeug Instrument:</span> |
|  |  |

#### (Fahrzeug) Funktion Modes \[0x07.0x14\]

Mit diesem Datagramm können die Modi der Funktionstasten blockweise abgefragt und gesetzt werden.

Für die typischen 28 Funktionen reichen somit 4 Transfers (2x Req/Cmd + 2xAck).

Sollten zusätzliche Parameter erforderlich sein (z.B.: Zeit) müssen die per Detail Req/Cmd Angefragt bzw. Gesetzt werden.

Ebenso muss im Falle des Modes 0b11 der exakte Mode und eventuell nötige Parameter transferiert werden.

Hinweis:

Per UDP Protokoll können alle 64 Funktionen inkl. des 1. Parameters mit dem Datagramm 0x17.0x14 übertragen werden.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th style="text-align: right;"><p>Grp</p></th>
<th style="text-align: right;"><p>Cmd</p></th>
<th style="text-align: right;"><p>M</p></th>
<th><p>ID</p></th>
<th style="text-align: right;"><p>DLC</p></th>
<th style="text-align: center;"><p>DB1</p></th>
<th style="text-align: center;"><p>DB2</p></th>
<th style="text-align: center;"><p>DB3</p></th>
<th><p>DB4</p></th>
<th><p>DB5</p></th>
<th><p>DB6</p></th>
<th><p>DB7</p></th>
<th><p>DB8</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x07</p></td>
<td style="text-align: right;"><p>0x14</p></td>
<td style="text-align: right;"><p>0b00</p></td>
<td></td>
<td style="text-align: right;"><p>3</p></td>
<td colspan="2" style="text-align: center;"><p>FahrzeugNID</p></td>
<td style="text-align: center;"><p>Grp</p></td>
<td></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x07</p></td>
<td style="text-align: right;"><p>0x14</p></td>
<td style="text-align: right;"><p>0b01</p></td>
<td></td>
<td style="text-align: right;"><p>8</p></td>
<td colspan="2" style="text-align: center;"><p>FahrzeugNID</p></td>
<td style="text-align: center;"><p>Grp</p></td>
<td style="text-align: right;"><p>0</p></td>
<td style="text-align: right;"><p>0 … 3<br />
16 ... 19</p></td>
<td style="text-align: right;"><p>4 … 7<br />
20 … 23</p></td>
<td style="text-align: right;"><p>8 … 11<br />
24 … 27</p></td>
<td style="text-align: right;"><p>12 … 15<br />
28 … 31</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x07</p></td>
<td style="text-align: right;"><p>0x14</p></td>
<td style="text-align: right;"><p>0b11</p></td>
<td></td>
<td style="text-align: right;"><p>8</p></td>
<td colspan="2" style="text-align: center;"><p>FahrzeugNID</p></td>
<td style="text-align: center;"><p>Grp</p></td>
<td style="text-align: right;"><p>0</p></td>
<td style="text-align: right;"><p>0 … 3<br />
16 ... 19</p></td>
<td style="text-align: right;"><p>4 … 7<br />
20 … 23</p></td>
<td style="text-align: right;"><p>8 … 11<br />
24 … 27</p></td>
<td style="text-align: right;"><p>12 … 15<br />
28 … 31</p></td>
</tr>
</tbody>
</table>

Durch das Datagramm M = 0b00, DLC = 3, wird der Funktionsmode für das Fahrzeug ‚FahrzeugNId‘ und der Gruppe ‚Grp‘ abgefragt. Mit dem Datagramm M = 0b00, DLC = 8, werden die Funktionsmodi für das für die Tastengruppe ‚Grp‘ festgelegt.

Eine Abfrage wird per Datagramm M=0b11, DLC=8 beantwortet.

Funktionstasten Gruppe:

0 = Tasten 0 … 15

1 = Tasten 16 ... 31

2 = Tasten 32 … 47

3 = Tasten 48 … 63

Die Datenbyte’s 4 … 8 enthalten für jede Taste jeweils 2 Bit der den Funktionsmode darstellt. Dabei bedeutet:

0b00: Einfache Schaltfunktion (Ein/Aus)

0b01: Moment Taste

0b10: Auto Timeout, Zeit muss über Datagramm 0x02.0x09 Abgerufen werden.

0b11: eXtended Function, Details müssen über Datagramme 0x02.0x09 Abgerufen werden.

####  (Fahrzeug) Fx Config \[0x07.0x15\]

Detail Einstellungen je Funktionstaste

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">(Fahrzeug)NId</td>
<td colspan="2" style="text-align: center;">FxNum</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;">SrcNId</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">(Fahrzeug)NId</td>
<td colspan="2" style="text-align: center;">FxNum</td>
<td colspan="2" style="text-align: center;">Item</td>
<td colspan="2" style="text-align: center;">Data</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">(Fahrzeug)NId</td>
<td colspan="2" style="text-align: center;">FxNum</td>
<td colspan="2" style="text-align: center;">Item</td>
<td colspan="2" style="text-align: center;">Data</td>
</tr>
</tbody>
</table>

##### Config Item/Element

| **Type** | **Beschreibung**                                     |
|---------:|------------------------------------------------------|
|     0x01 | Redirect Adress                                      |
|     0x02 | Mode (Dauer, Moment, Timeout, …)                     |
|     0x03 | Free                                                 |
|     0x04 | Time/Value 1 (Std. Timeout ist Bestandteil von Mode) |
|     0x05 | Time/Value 2                                         |
|     0x10 | Function Symbol                                      |
|     0x11 | Sound                                                |
|          |                                                      |

#### Data Speed Max \[0x07.0x18\]

Mit den ‚Data Speed‘ Datagrammen können für jedes Fahrzeug, Zubehörteil, Gerät im System die Geschwindigkeiten festgelegt werden. Wobei dies natürlich für Fahrzeuge wesentlich ist, bei Zubehör- oder Systemgeräten wird dies eher keinen Sinn machen.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td colspan="2" style="text-align: center;">Value</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td colspan="2" style="text-align: center;">Value</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät von der Quelle (SrcNID, typischerweise die NID der jeweiligen Zentrale) die für Ziel-NID gespeicherten Speed Daten abfragen.

Mit M = 0b01 werden die ‚Speed Daten‘ gesendet, jeder Empfänger muss selbständig entscheiden ob die jeweiligen Daten für Ihn relevant sind.

Mit M=0b11 wird jede Anfrage beantwortet.

##### Speed Types

| **Type** | **Beschreibung**                  |
|---------:|-----------------------------------|
|   0x0010 | V.max für normale Fahrt Vorwärts  |
|   0x0020 | V.max für normale Fahrt Rückwärts |
|   0x0030 | V.max für Rangierfahrt            |
|   0x0080 | System Beschleunigung             |
|   0x0081 | System Verzögerung                |

####  Data Speed Tab \[0x07.0x19\]

Diese Datagramme dienen dem abbilden einer Geschwindigkeitkurve.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td colspan="2" style="text-align: center;">Step</td>
<td colspan="2" style="text-align: center;">Speed</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Entry</td>
<td colspan="2" style="text-align: center;">Step</td>
<td colspan="2" style="text-align: center;">Speed</td>
</tr>
</tbody>
</table>

Durch M = 0b00 kann ein Gerät von der Quelle (SrcNID, typischerweise die NID der jeweiligen Zentrale) die für Ziel-NID gespeicherten Speed Daten abfragen.

Mit M = 0b01 werden die ‚Speed Daten‘ gesendet, jeder Empfänger muss selbständig entscheiden ob die jeweiligen Daten für Ihn relevant sind.

Mit M=0b11 wird jede Anfrage beantwortet.

##### Speed Types

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 13%" />
<col style="width: 75%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Entry</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x01</td>
<td>0x00 … 0x0F</td>
<td><p>normale Fahrt Vorwärts: Jeder Entry enthält ein Step/Speed Pärchen</p>
<p>Dabei bedeutet ‚Step‘ die jeweilige Fahrstufe im 1024 (ZIMO) Format, Speed der jeweils dazu passende Wert für kmh oder mph. Die Interpretation ob kmh oder mph muss das jeweilige GUI Gerät vornehmen.</p></td>
</tr>
<tr>
<td style="text-align: right;">0x02</td>
<td></td>
<td>normale Fahrt Rückwärts</td>
</tr>
<tr>
<td style="text-align: right;">0x03</td>
<td></td>
<td>Rangierfahrt</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x08</td>
<td>0x00 … 0x0F</td>
<td>RailCom Tabelle Vorwärts</td>
</tr>
<tr>
<td style="text-align: right;">0x09</td>
<td>0x00 … 0x0F</td>
<td>RailCom Tabelle Vorwärts</td>
</tr>
</tbody>
</table>

####  Data SAVE \[0x07.0x1A\]

Diese Datagramme speichert die aktuellen GUI/Speed Tab Daten.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

NId: Object NId, normaly a Loco

Option: 0x01🡺 Save to System Memory

Option: 0x02🡺 Save to Lan Memory

####  Data Blaue Nadel \[0x07.0x20\]

Diese Datagramme dienen dem abbilden einer Geschwindigkeitkurve.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x20</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">5</span></td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">Loco-NId</td>
<td style="text-align: center;">Idx</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x20</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Idx</td>
<td style="text-align: center;">W1</td>
<td style="text-align: center;">W2</td>
<td style="text-align: center;">W3</td>
<td style="text-align: center;">W4</td>
<td style="text-align: center;">W5</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x20</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">Idx</td>
<td style="text-align: center;">W1</td>
<td style="text-align: center;">W2</td>
<td style="text-align: center;">W3</td>
<td style="text-align: center;">W4</td>
<td style="text-align: center;">W5</td>
</tr>
</tbody>
</table>

Neues Datagramm für ‚Blaue‘ Nadel Tabelle.

Damit kann ein Gerät die 16 Werte für die Blaue Nadel Tabelle abfragen bzw. festlegen.

Idx = 1: Werte 1, 2, 3, 4, 5

Idx = 2: Werte 6, 7, 8, 9, 10

Idx = 3: Werte 11, 12, 13, 14, 15

Idx = 4: Wert 16

Die Werte sind gemäß der ‚alten‘ LENZ kmh Logik kodiert

####  Data Clear \[0x07.0x1F\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x1F</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x1F</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="2" style="text-align: center;">State</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Durch M = 0b01 kann ein Gerät Daten im angegeben Gerät löschen.

Die ‚SrcNId‘ gibt an welches Gerät das Object löschen soll.

Dieser Befehl setzt unmittelbar das Löschkennzeichen, dies arbeitet vergleichbar mit dem File Löschen bei einem PC.

### Info / Config Group \[0x08\]

In der Info Group sind diverse Informationsabfragen und -meldungen zusammengefasst.

#### Modul Power Info \[0x08.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">0</td>
<td colspan="2" style="text-align: center;">Status</td>
<td colspan="2" style="text-align: center;">Track U</td>
<td colspan="2" style="text-align: center;">Track I</td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">0</td>
<td colspan="2" style="text-align: center;">Status</td>
<td colspan="2" style="text-align: center;">Track U</td>
<td colspan="2" style="text-align: center;">Track I</td>
</tr>
</tbody>
</table>

Pin:

| **Wert** | Schiene / Booster |
|---------:|-------------------|
|        1 | Schiene 1         |
|        2 | Schiene 2         |
|      3 … | Booster 1 …       |

Status:

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 88%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Bit</strong></th>
<th></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0</td>
<td>‚1‘ = AUS</td>
</tr>
<tr>
<td style="text-align: right;">1</td>
<td>‚1‘ = Unterspannung</td>
</tr>
<tr>
<td style="text-align: right;">2</td>
<td>‚1‘ = Überstrom</td>
</tr>
<tr>
<td style="text-align: right;">3</td>
<td>‚1‘ = Netzteil Spannung/Strom</td>
</tr>
<tr>
<td style="text-align: right;">4 … 7</td>
<td>‚0‘ = Run‚<br />
‚1‘ = SSP,<br />
‚2‘ = Service Mode<br />
‚3‘ = frei<br />
‚4‘ = Decoder Update<br />
‚5‘ = Sound Laden</td>
</tr>
<tr>
<td style="text-align: right;">8 … 9</td>
<td>Frei</td>
</tr>
<tr>
<td style="text-align: right;">10</td>
<td>Zugnummern Impulse</td>
</tr>
<tr>
<td style="text-align: right;">11</td>
<td>RailCom®</td>
</tr>
<tr>
<td style="text-align: right;">12</td>
<td>mfx®</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

#### Loco Info \[0x08.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td colspan="2" style="text-align: center;">Cmd Count</td>
<td colspan="2" style="text-align: center;">BiDi Count</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td colspan="2" style="text-align: center;">Cmd Count</td>
<td colspan="2" style="text-align: center;">BiDi Count</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesen Datagrammen können die aktuellen Fahrzeug Statistik Werte abgefragt werden.

Ebenso wird jede Fahrzeug Aktiv Meldung (Grp=0x02, Cmd=0x10) mit dem Loco Info ACK beantwortet.

#### BiDi Info \[0x08.0x05\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 6%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;"></th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">SrcNId</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Data</td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Data</td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">DataH</td>
<td colspan="2" style="text-align: center;">DataL</td>
</tr>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Loco/AccNId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">DataH</td>
<td colspan="2" style="text-align: center;">DataL</td>
</tr>
</tbody>
</table>

Mit diesem Datagramm meldet das MX10 BiDi Informationen

Die ‚SrcNID‘ (Source/Quell Net ID) gibt an welches Gerät die Frage beantworten soll. Typischerweise ist die die NID jener Zentrale, mit welcher der PC verbunden ist. Kann aber vor allem in einem Netzwerk auch ein anderes Gerät (z.B.: Tab, anderer PC) sein.

Type:

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 23%" />
<col style="width: 66%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Name</strong></th>
<th style="text-align: center;"><strong>Data</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x0100</td>
<td>BiDi Speed</td>
<td>DataH 🡺 Geschwindigkeit in kmh</td>
</tr>
<tr>
<td style="text-align: right;">0x0101</td>
<td>Tilt/Curve</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x0200</td>
<td>BiDi CV</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x0300</td>
<td>BiDi QoS</td>
<td>DataH 🡺 Quality of Service</td>
</tr>
<tr>
<td style="text-align: right;">0x0400</td>
<td>BiDi Füllstand</td>
<td>DataH 🡺 Füllstand in %</td>
</tr>
<tr>
<td style="text-align: right;">0x0800</td>
<td>BiDi Direction</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x1000</td>
<td>BiDi Track Voltage</td>
<td>DataH 🡺 Schienenspannung in 100mV Einheit</td>
</tr>
<tr>
<td style="text-align: right;">0x1100</td>
<td>BiDi Alarms</td>
<td><p>Bit 0: Alarm Motor</p>
<p>Bit 1: Alarm Ausgänge</p>
<p>Bit 2: Alarm Temperatur</p>
<p>Bit 3 … 15: Unbekannt/Ungenutzt</p></td>
</tr>
</tbody>
</table>

####  ZACK Info \[0x08.0x06\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="2" style="text-align: center;">Value</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesem Datagramm meldet das MX10 ZACK Informationen

####  Modul Info \[0x08.0x08\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Info</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Info</td>
</tr>
</tbody>
</table>

Über die Modul Info Datagramme können diverse Informationen abgefragt werden.

ACHTUNG:

Die meisten Informationen sind ‚Read Only‘ Informationen, können also NICHT per Command geändert werden. In der nachfolgenden Tabelle ist angegeben, welche Informationen Read Only/Write sind und das jeweilige Format.

##### Info Types

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 34%" />
<col style="width: 7%" />
<col style="width: 49%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
<th style="text-align: center;"><strong>R/W</strong></th>
<th style="text-align: center;"><strong>Format</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">1</td>
<td>Hardware Version</td>
<td style="text-align: center;">RO</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">2</td>
<td>Software Version</td>
<td style="text-align: center;">RO</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">3</td>
<td>Software Build Date</td>
<td style="text-align: center;">RO</td>
<td>Info Byte 1 = Tag<br />
Info Byte 2 = Monat<br />
Info Byte 3/4 = Jahr</td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#C00000">4</span></td>
<td><span style="color:#C00000">Software Build Time</span></td>
<td style="text-align: center;"><span style="color:#C00000">RO</span></td>
<td><span style="color:#C00000">Info Byte 1 = ‚0‘<br />
Info Byte 2 = Sekunde<br />
Info Byte 3 = Minute<br />
Info Byte 4 = Stunde</span></td>
</tr>
<tr>
<td style="text-align: right;">5</td>
<td>Realtime Clock Date</td>
<td style="text-align: center;">RW</td>
<td>Info Byte 1 = Tag<br />
Info Byte 2 = Monat<br />
Info Byte 3/4 = Jahr</td>
</tr>
<tr>
<td style="text-align: right;">6</td>
<td>Realtime Clock Time</td>
<td style="text-align: center;">RW</td>
<td>Info Byte 1 = ‚0‘<br />
Info Byte 2 = Sekunde<br />
Info Byte 3 = Minute<br />
Info Byte 4 = Stunde</td>
</tr>
<tr>
<td style="text-align: right;">7</td>
<td>Frei</td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">8</td>
<td>MiWi Hardware Version</td>
<td style="text-align: center;">RO</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">9</td>
<td>MiWi Software Version</td>
<td style="text-align: center;">RO</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">10</td>
<td>MiWi Channel Zentrale</td>
<td style="text-align: center;">RO</td>
<td>Aktueller MiWi Kanal der Zentrale<br />
Kommt auch ungefragt als ‚ACK‘, wenn an der Zentrale geändert</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">12</td>
<td>Master RF Rx Count</td>
<td style="text-align: center;">RO</td>
<td><span style="color:#C00000">Info Byte 1/2 = Master Tick (Low Int16U)<br />
Info Byte 3/4 = Master RF Tx Count</span></td>
</tr>
<tr>
<td style="text-align: right;">13</td>
<td>Master RF Tx Count</td>
<td style="text-align: center;">RO</td>
<td><span style="color:#C00000">Info Byte 1/2 = Master Tick (Low Int16U)<br />
Info Byte 3/4 = Master RF Rx Count</span></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">20</td>
<td>Modul Nummer</td>
<td style="text-align: center;">RO</td>
<td>‚Logische‘ Nummer des Moduls</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">100</td>
<td>Modul Art</td>
<td style="text-align: center;">RW</td>
<td><p>Info Byte 1/2: 0x2105 🡺 Booster 10806</p>
<p>Info Byte 1/2: 0x2106 🡺 Booster 10807</p>
<p>Info Byte 1/2: 0x9001 🡺 Stein, Version 1<br />
Info Byte 1/2: 0x9002 🡺 Stein, Version 2</p>
<p>Info Byte 1/2: 0x9201 🡺 RoCo Detector</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: center;"></td>
<td></td>
</tr>
</tbody>
</table>

##### <span style="color:#243F60"> </span>Info Types, StEin

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 34%" />
<col style="width: 7%" />
<col style="width: 49%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
<th style="text-align: center;"><strong>R/W</strong></th>
<th style="text-align: center;"><strong>Format</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="4" style="text-align: center;"><p><span style="color:#70AD47"><em>StEin</em></span></p></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#70AD47"><em>0x0201</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Aktive Config: Gleisabschnitte</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p><span style="color:#70AD47"><em>Nummer der aktiven Config im StEin für Gleisabschnitte</em></span></p>
<p><span style="color:#EE0000"><em>Default Wert unklar, Ohne Auswahl einer Fertig Konfig kommt Wert ‚0‘ als Antwort, nur eine Config ‚0‘ ist nicht Dokumentiert!!</em></span></p></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#70AD47"><em>0x0202</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Aktive Config: Weichen</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p><em><span style="color:#70AD47">Nummer der aktiven Config im StEin für Weichen<br />
</span><span style="color:#EE0000">Default Wert unklar, Ohne Auswahl einer Fertig Konfig kommt Wert ‚0‘ als Antwort, nur eine Config ‚0‘ ist nicht Dokumentiert!!</span></em></p></td>
</tr>
<tr>
<td style="text-align: right;">0x0203</td>
<td style="text-align: center;">Aktive Config: Signale</td>
<td style="text-align: center;">RO</td>
<td style="text-align: center;"><p>Nummer der aktiven Config im StEin für Signale</p>
<p>Default Wert = 61</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x021x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Vorhandene Add Ons an Anschluss 1</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Info Byte 1: Anzahl Erweiterungsplatinen<br />
Info Byte 2: Aktuelle Erweiterungsplatine (Sollte =’X’)<br />
Info Byte 3/4: 0x9100: Servo Platine Typ 1</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x022x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Vorhandene Add Ons an Anschluss 2</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Info Byte 1: Anzahl Erweiterungsplatinen</p>
<p>Info Byte 2: Aktuelle Erweiterungsplatine (Sollte =’X’)</p>
<p>Info Byte 3/4: 0x9100: Servo Platine Typ 1</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x0300</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Anzahl externe I2C Erweiterungen</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p><span style="color:#70AD47"><em>Damit ist die Anzahl der am ‘externen’ I2C Bus gefundenen Adressen gemeint.</em></span></p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x0301<br />
-<br />
0x031F</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>I2C Adresse für Platine 1…127</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p><span style="color:#70AD47"><em>Andressen der I2C Platinen</em></span></p>
<p><span style="color:#70AD47"><em>Info Byte 1 … 4: Jeweils 4 aufeinanderfolgende Adressen</em></span></p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x04aa – 0x04aa</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>I2C Platinen Info</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p><span style="color:#70AD47"><em>‘aa’ gibt die I2C Adresse an (Siehe Abfrage 0x03..)</em></span></p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x200x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 1: Hardware Version</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Hardware Version</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x201x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 1: Software Version</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Version</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x202x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 1: Software Date</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Date</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x203x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 1: Software Time</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Time</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x280x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 2: Hardware Version</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Hardware Version</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x281x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 2: Software Version</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Version</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x282x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 2: Software Date</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Date</p></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47"><em>0x283x</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>Add On 2: Software Time</em></span></td>
<td style="text-align: center;"><span style="color:#70AD47"><em>RO</em></span></td>
<td style="text-align: center;"><p>Siehe Definition Modul Software Time</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Hinweis 1:

StEin Config Antwort auf ‚Gleisabschnitte‘ und ‚Weichen‘ ist für Software Drittanbieter unbrauchbar, da keiner weiß, was eine Config ‚0‘ bedeutet.

Hinweis 2:

Gibt es schon mehr als die Servo Erweiterungsplatinen (Weichen, Eingänge, Balisen, …)

Hinweis 3 Externer I2C Bus:

Gibt’s da einen Plan für mehr als nur die ICA Platinen??

Hinweis 4:

Irgendwie ist die Abfrage der eigentlichen Signalbilder noch offen.

<span style="color:#243F60">\
</span>

##### Info Types, StEin, Signale

Die vorhandenen StEin Signale können über Modul Info \[0x08.0x08\] und Type 0x4aa abgefragt werden.

Dabei ist ‚aa‘ die jeweilige Nummer der Erweiterungsplatine.

| **Info Code** | **Txt** | **Verwendung**                           |     |
|--------------:|:-------:|------------------------------------------|-----|
|     0x4454853 |  DEHS   | Hauptsperrsignal mit ZS1/8 und Kennlicht |     |
|     0x4455653 |  DEVS   | Vorsignal am Mast                        |     |
|               | DEHS P  | Hauptsperrsignal mit ZS1/8 und Kennlicht |     |
|               |  DESP   |                                          |     |
|               |  DEBL   |                                          |     |

####  System Modul Config

Die Grundidee der System Modul Config besteht darin, das ein ‚Nutzer‘ gar nicht wissen muss, welche Einstelloptionen das jeweilige Gerät hat. Per 0x08.0x0C Datagramm\[en\] kann der ‚Nutzer‘ alle Einstellmöglichkeiten des jeweiligen Gerätes abrufen und sich so seine ‚eigene‘ Liste an Optionen und Einstellungen aufbauen.

Ein PC per LAN Anbindung bekommt dazu nicht nur den Einstell Code (Schlüssel) sondern auch:

- Min./Max. Werte

- Einheit

- Namen / Bezeichnung

Natürlich sind eine Reihe von Einstellwerten ‚fix‘ definiert und können auch ohne Abfrage der Schlüssel Codes genutzt werden. Aufgrund der stetigen Weiterentwicklung SOLLTE!! Eine PC-Software trotzdem immer den aktuellen Katalog (Liste) aus dem System abfragen.

Folgendes sollte in der ZCan Doku ergänzt werden.

#### Modul Config \[0x08.0x0A\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="4" style="text-align: center;">Tag</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="4" style="text-align: center;">Tag</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NId</td>
<td colspan="4" style="text-align: center;">Tag</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
</tbody>
</table>

Per Modul Config Datagramm können die Parameter der ZIMO Module abgefragt (Req) und geändert (Cmd) werden.

Jeder Parameter besteht aus einem Pärchen mit 32 Bit Schlüssel (Tag) und einem 16 Bit Wert.

Die Tags können per Tag List abgefragt werden. Die Tag List liefert für jeden Tag eine Bezeichnung, den Minimal / Maximal Wert und die passende Einheit.

Insbesondere ist zu beachten, dass der Wert die passende Einheit hat.

Hinweis:

Aktuell sind noch nicht alle Parameter Werte implementiert, dies ist bei Verwendung der Tag Liste unerheblich, weil diese dort als ‚N.A.‘ gekennzeichnet sind. Spricht man diese trotzdem an, so antwortet das MX10 mit dem Tag ‚0xFFFFFFFF‘ und dem Wert ‚0xFFFF‘.

####  Signal Type Config \[0x08.0x10\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4<br />
3..7</th>
<th style="text-align: center;">DB4 0..2</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">3</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Anz.Asp.</td>
<td style="text-align: center;">0..4</td>
<td colspan="4" style="text-align: center;">SigTyp (Bezeichnung)</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Anz.Asp.</td>
<td style="text-align: center;">0..4</td>
<td colspan="4" style="text-align: center;">SigTyp (Bezeichnung)</td>
</tr>
</tbody>
</table>

Mit diesem Datagramm kann ein (neuer) Signal Typ festgelegt werden.

Für ‚individual‘ Signale sind SigTypNum zwischen 128 und 255 zu nutzen.

Mit Aspects ist anzugeben wie viele Signal Bilder dieser Typ ‚enthält‘. Der Code dient der Identifizierung per Zeichenkette.

Z.B.: SigType aus Stein Fertig Config:

DEHV69BL 🡺 SigTypNum=1, Anz.Asp.=2, Bezeichnung 0=DEHV, 1=69BL

DEHV69HSPE 🡺 SigTypNum=6, Anz.Asp.=7, Bezeichnung 0=DEHV, 1=69BL, 2=HSPE

#### Signal Type Optionen \[0x08.0x11\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">3</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Option</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Option</td>
<td colspan="4" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Option</td>
<td colspan="4" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Durch dieses Datagramm können Optionen für diesen Signal Typ festgelegt werden

Dabei gilt:

| **Option** | **Verwendung**        |
|-----------:|-----------------------|
|        0x0 |                       |
|        0x1 | Auf/Abglimmzeit       |
|        0x2 | Ein-/Aus- Verzögerung |
|        0x3 | Tag/Nacht Helligkeit  |
|        0x4 |                       |

#### Signal Bild Config \[0x08.0x12\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4<br />
3..7</th>
<th style="text-align: center;">DB4 0..2</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">3</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Aspect</td>
<td style="text-align: center;">0</td>
<td colspan="4" style="text-align: center;">SigBild</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Aspect</td>
<td style="text-align: center;">0</td>
<td colspan="4" style="text-align: center;">SigBild</td>
</tr>
</tbody>
</table>

Durch dieses Datagramm wird der ‚SigBild ‘ für jeden Aspect festgelegt (z.B.: Hp0, Hp1, … Sh0)

####  Signal Bild ‘Lampen’ Config \[0x08.0x13\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4<br />
3..7</th>
<th style="text-align: center;">DB4 0..2</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">3</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Aspect</td>
<td style="text-align: center;">Ctrl</td>
<td colspan="4" style="text-align: center;">Lampen Zustand</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;">Aspect</td>
<td style="text-align: center;">Ctrl</td>
<td colspan="4" style="text-align: center;">Lampen Zustand</td>
</tr>
</tbody>
</table>

Durch dieses Datagramm wird festgelegt, welche und wie die Lampen je Aspect zu schalten sind.

Dabei gilt:

| **Ctrl** | **Verwendung** |
|---:|----|
| 0x0 | Lampen Maske |
| 0x1 | Lampen: legt fest welche Lampen für den jeweiligen Aspect zu schalten sind |
| 0x2 | Blinken: Legt fest welche Lampen für diesen Aspect blinken |
| 0x3 | Lauflicht: Left fest welche Lampen als Lauflicht agieren |
| 0x4 |  |

#### Signal Anschluss Zuweisung \[0x08.0x14\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">3</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td colspan="2" style="text-align: center;">Wire-Adresse</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td style="text-align: center;">SigTypNum</td>
<td colspan="2" style="text-align: center;">Wire-Adresse</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Wire Adresse 1 … 128: ICA-Platinen

Wire Adresse 256…511: Erweiterungsplatine 1

Wire Adresse 512…767: Erweiterungsplatine 2

### Network Group \[0x0A\]

In der Network Group sind all jene Telegramme zusammengefasst, welche sich mit dem Networkmanagement befassen.

####  Ping \[0x0A.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">NID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x00</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">2</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">NId/GrpId</span></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x00</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="4" style="text-align: center;"><span style="color:#548DD4">Master-UID</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">Type</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">Session</span></td>
</tr>
</tbody>
</table>

Durch einen Ping Request können Geräte andere Geräte am CAN Bus auffordern mit einem Ping Ack zu antworten.

Dadurch kann jedes Gerät prüfen ob das / die andere(n) Gerät(e) vorhanden ist.

Beim Request kann die NId eines bestimmten Gerätes angegeben werden. In dem Falle antwortet das Gerät unmittelbar,

der Sender kann daher nach ca. 100mS davon ausgehen, das das Gerät antwortet oder eben zur Zeit nicht verfügbar ist.

Wenn statt einer konkreten NId jedoch eine Gruppen NId (z.B.: 0xD000 für neue Module) abgefragt wird, so antworten alle Geräte dieser Gruppe mit einer zufälligen Verzögerung von bis zu 1000mS.

Alle Geräte sollten regelmäßig einen Ping senden!

Dabei sollten folgende Kriterien eingehalten werden:

- Nach dem Start des Gerätes zumindest ein Ping innerhalb der ersten Sekunde

- Die Zeitintervalle sollten durch einen Zufallswert einen bewussten Jitter aufweisen.

- Bei geringer CAN Bus Auslastung sollte jedes Modul zwischen 500 und 1000mS\
  zumindest einen Ping senden.

- Ausnahmen (langsameres Ping senden):

  - Bei hoher CAN Bus Auslastung (\> 500 Nachrichten/Sekunde) sollten\
    Pings ausgelassen werden, In jedem Falle muss einer alle 5000mS gesendet werden.

  - Wenn das Gerät selber viele Nachrichten zu senden hat, kann der Ping ebenfalls\
    ausgelassen werden.

  - In jedem Falle jedoch MUSS jedes Gerät zumindest EINE Nachricht alle\
    5000mS am CAN Bus GÜLTIG senden!!

Die primäre Zentrale versendet diesen Befehl etwa alle 500ms, zumindest jedoch jede Sekunde.

Master-UID: UID der Zentrale\
Type: Art der Zentrale, siehe Tabelle\
Session: Session Nummer

Anhand dieses Befehls sollen die angeschlossenen Module erkennen, dass sie immer noch mit der Ihnen bekannten Zentrale verbunden sind. Dabei muss auch die Session Nummer geprüft werden. Diese Session Nummer wird von der Zentrale bei jeder UID Änderung inkrementiert. Dies erfolgt z.B.: wenn die Zentrale ein neues Objekt in Ihre Objektliste aufnimmt oder wenn ein vorhandenes aus dieser Liste gelöscht wird.\
Erkennt ein Modul, dass es mit einer ‚unbekannten‘ Zentrale verbunden ist, so muss es einen Anmeldevorgang initiieren.

#### Test \[0x0A.0x02\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">NID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x02</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">ZielNId</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">Counter</span></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">TimeStamp</span></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x02</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">ZielNId</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">Counter</span></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">TimeStamp</span></td>
</tr>
</tbody>
</table>

Kommunikation/Latenzzeit Test.

Ein Gerät kann dieses Datagramm an das Gerät mit der ZielNId senden.

Dieses Antwortet per ACK.

Dadurch kann die Durchlaufzeit von Datagrammen geprüft werden.

#### Error Infos \[0x0A.0x0F\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 13%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">NID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x02</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;"><span style="color:#548DD4">ObjNId</span></td>
<td style="text-align: center;"><span style="color:#548DD4">Grp</span></td>
<td style="text-align: center;"><span style="color:#548DD4">Cmd Mode</span></td>
<td colspan="4" style="text-align: center;"><span style="color:#548DD4">Error Code</span></td>
</tr>
</tbody>
</table>

Mit diesem Evt meldet das System Fehler.

Dabei gilt:

- ObjNId: NId jenes Objektes das den Fehler meldet

- Grp, Cmd, Mode: ZCan 2.xx Gruppe, Command und Mode auf den sich der Fehler bezieht

- Error Code: Code des Fehlers

| **Error Code** | **Beschreibung**    | **Gilt Für** |
|---------------:|---------------------|--------------|
|         0XFFFF | Nicht Implementiert | StEin        |
|         0XFFFE | Parameter Falsch    | StEin        |
|         0XFFFD | Parameter Read Only | StEin        |
|         0xFFFC | Derzeit Busy        | StEin        |
|         0xFFFB | Object Busy         | StEin        |
|         0xFFFA | Object Inactiv      | StEin        |
|         0xFFF9 | Object Activ        | StEin        |
|         0xFFF8 | Table not loaded    | StEin        |
|         0xFFF7 | Kein EOF            | StEin        |
|         0xFFF6 | Erase Error         | StEin        |
|         0xFFF5 | CRC Error           | StEin        |
|                |                     | StEin        |

### Railway Control System

Die Datagramme des ReailWay Control Systems benutzen 2 Datagramm Gruppen.

In der ersten Gruppe sind alle nötigen Datagramme hinterlegt, welche für die Ausführung von Fahrwegen erforderlich sind\
(Starten, Ablauf Verfolgung, beenden, Pause??)

In der zweiten Gruppe befinden sich alle Datagramme, welche für die Definition von Fahrwegen erforderlich sind.

### Railway Control System, Execute \[0x0B\]

Die Datagramme dieser Gruppe dienen der Durchführung von Fahrwegen.

Ab Command 0x08 befinden sich ebenso Abfragen/Events für den Lokführer (MX32/MX33).

#### RCS-E Status \[0x0B.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Status</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Status</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

#### RCS-E Options \[0x0B.0x01\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 15%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1/DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Option</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3 .. 8</td>
<td style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;">Value</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">3 .. 8</td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch dieses Datagramm kann eine Stellwerks-Software diverse Optionen setzen.

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 89%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Option</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td>0x01nn</td>
<td><p>RGB Wert für Ausleuchtung, nn=Stellung</p>
<p>0x0100: Ausleuchtung ‚Gerade‘</p>
<p>0x0101: Ausleuchtung ‚Abzweig‘</p>
<p>DB3= Helligkeit für Rot, DB4= Helligkeit für Grün, DB5= Helligkeit für Blau</p></td>
</tr>
<tr>
<td></td>
<td></td>
</tr>
<tr>
<td></td>
<td></td>
</tr>
</tbody>
</table>

####  RCS-E Routing \[0x0B.0x04\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Action</td>
<td colspan="2" style="text-align: center;">Src/Route</td>
<td colspan="2" style="text-align: center;">[Destination]</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Source</td>
<td colspan="2" style="text-align: center;">Destination</td>
<td colspan="2" style="text-align: center;">RouteNId</td>
<td colspan="2" style="text-align: center;">Step/Error</td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Source</td>
<td colspan="2" style="text-align: center;">Destination</td>
<td colspan="2" style="text-align: center;">RouteNId</td>
<td colspan="2" style="text-align: center;">Step/Error</td>
</tr>
</tbody>
</table>

Dieses Datagramm dient dem Abrufen und bestätigen von Fahrstraßen (Route).

Ein Gerät kann mit dem ‚Route‘ Command einer Stellwerkssoftware die ‚Start-/Ziel- Codes‘ senden.

Ablauf:

Das System (MX10/MX32) sendet das Route Command an die jeweilige Stellwerkssoftware.

Dabei hat ‚Action‘ folgende Bedeutungen:

Action=0x0000: Rangierstraßen: Src/Route ist die Nummer, Destination ist in dem Falle 0.

Action=0x0001: Rangierstraßen: Src/Route ist der ‚Start Code Taste‘, Destination ist der ‚Ziel Code/Taste‘.

Action=0x0002: Fahrstraßen: Src/Route ist die Fahrstraßen Nummer, Destination ist in dem Falle 0.

Action=0x0003: Fahrstraßen: Src/Route ist der ‚Start Code Taste‘, Destination ist der ‚Ziel Code/Taste‘.

Action=0x8FF0: Auflösen der Rangier-/Fahrstraße mit der Nummer lt. Src/Route

Action=0x8FF1: Auflösen der Rangier-/Fahrstraße mit den Source/Destination Codes

Die Stellwerkssoftware beantwortet das Command durch ein ACK mit RouteNId und Step/Error.

Dabei bedeutet RouteNId=0 das die Stellwerkssoftware die Fahrstraße nicht kennt (Also schichtweg ‚keine Ahnung hat‘). Wenn die gewünschte Fahrstraße prinzipiell möglich ist, so muss die Stellwerkssoftware dieser Fahrstraße eine NId im Bereich 0x6100 … 0x61FF vergeben. Die konkrete NId ist dabei egal, allerdings DARF sich diese während EINER Session (Also von System Power On bis System Power Off) nicht ändern.

Im weiteren Ablauf kann die Stellwerkssoftware den Aufbau der Fahrstraße als Event ans System melden.

Hier gilt prinzipiell das ein Step/Error = 0xFxxx einen Fehler kennzeichnet.

####  RCS-E Lock \[0x0B.0x05\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">PinTyp</td>
<td style="text-align: center;">PinNum</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">PinTyp</td>
<td style="text-align: center;">PinNum</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;">Prio</td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x03</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">ObjectNId</td>
<td style="text-align: center;">PinTyp</td>
<td style="text-align: center;">PinNum</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td>Action</td>
<td style="text-align: center;">Prio</td>
</tr>
</tbody>
</table>

Durch diese Datagramme können Objekte ‚gesperrt‘ werden. Dies dient in erster Linie um bessere Betriebsabläufe\
zwischen der manuellen Steuerung und PC Programmen zu ermöglichen.

PinTyp, PinNum: siehe Pin6 Command

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 91%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><p>Action</p></th>
<th style="text-align: center;"><p>Verwendung</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x01</p></td>
<td><p>Sperre für gesamtes Objekt (Zubehör Decoder, MX8, MX9, …),</p>
<p>Pin wird ignoriert</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x02</p></td>
<td><p>Sperre für gesamtes Objekt aufheben</p>
<p>Pin wird ignoriert</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x11</p></td>
<td><p>Sperre für Objekt ‚Ausgang‘ setzen</p>
<p>Hinweis: Funktion vom jeweiligen Modul abhängig, für Zubehör Decoder, MX8/MX9 NICHT möglich</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0x12</p></td>
<td><p>Sperre für Objekt ‚Ausgang‘ aufheben</p>
<p>Hinweis: Funktion vom jeweiligen Modul abhängig, für Zubehör Decoder, MX8/MX9 NICHT möglich</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

RCS-NId dient als ‚Sperr‘ Referenz, darf NICHT ‚0‘ sein!!!

Sperren können nur aufgehoben werden, wenn ‚ RCS-NId‘ exakt gleich mit dem Wert beim setzten ist.

Prio: Priorität, Verhandlung bei ‚Reservierung‘ wer am Ende ‚Recht‘ hat.

####  RCS-E Block \[0x0B.0x06\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4/6</td>
<td colspan="2" style="text-align: center;">Ziel Block NId</td>
<td colspan="2" style="text-align: center;">Aktion/Cmd</td>
<td colspan="2" style="text-align: center;">[Sende Block NId]</td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4/6</td>
<td colspan="2" style="text-align: center;">Ziel Block NId</td>
<td colspan="2" style="text-align: center;">Aktion/Cmd</td>
<td colspan="2" style="text-align: center;">[Sende Block NId]</td>
<td colspan="2" style="text-align: center;">Zug</td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Ziel Block NId</td>
<td colspan="2" style="text-align: center;">Aktion/Cmd</td>
<td colspan="2" style="text-align: center;">Sende Block NId</td>
<td colspan="2" style="text-align: center;">Step/Error</td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Ziel Block NId</td>
<td colspan="2" style="text-align: center;">Aktion/Cmd</td>
<td colspan="2" style="text-align: center;">Sende Block NId</td>
<td colspan="2" style="text-align: center;">Step/Error</td>
</tr>
</tbody>
</table>

Diese Datagramme dienen der Stellwerk-Stellwerk Kommunikation.

Primär gedacht ist die Erlaubnis Abgabe/Annahme zwischen Stellwerken.

DB1/2 enthält hierzu den ‚Zielblock‘, darunter ist jener zu verstehen, welcher auf dieses Datagramm zu reagieren hat.

DB5/6 enthält dazu den ‚Absendeblock‘, also jenen, welcher die jeweilige Aktion veranlässt.

DB3/4 legt die jeweilige Funktion fest.

Anfrage (Request) Command ‚1‘ 🡺 Zustandsabfrage

Bei Inbetriebnahme der Anlage nötig, um den aktuellen Ist Zustand der Anlage zu ermitteln.

Je nach Implementierung auch im laufenden Betrieb, zwecks Überwachung ob Blockstelle noch betriebsbereit, vorhanden, etc. Alternativ könnte eine Blockstelle dies auch per ‚Ping‘ fortlaufend selbständig melden.

Anfrage (Request) Command ‚2‘ 🡺 Vor-Block

Der ‚Zielblock‘ antwortet mit seinem jeweiligen Vor-Block, ist an sich nicht zwingend, da dieser ja im Stellwerk eigentlich bekannt sein sollte.

Anfrage (Request) Command ‚3‘ 🡺 Rückblock

Der ‚Zielblock‘ antwortet mit seinem jeweiligen Rück-Block, ist an sich nicht zwingend, da dieser ja im Stellwerk eigentlich bekannt sein sollte.

Command ‚0x12‘: Erlaubnisabgabe vom ‚Vor‘ Block

Command ‚0x13‘: Erlaubnisabgabe vom ‚Rück‘ Block

Command ‚0x22‘: Erlaubniserhalt vom ‚Vor‘ Block

Command ‚0x23‘: Erlaubniserhalt vom ‚Rück‘ Block

####  RCS-E Position \[0x0B.0x08\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">RCS PosNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Speed</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">RCS PosNID</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Speed</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit diesen Datagrammen kann die Fahrzeugposition abgefragt bzw. gesetzt werden.

Üblicherweise wird ein Fahrpult (MX32), welches ja keine Ahnung vom Stellwerk hat, die Position von der Stellwerkssoftware abfragen. Eine Stellwerks Software kann die jeweilige Fahrzeugposition auch ungefragt an das System (MX10) senden. In jedem Falle sollte eine Stellwerks Software jede Änderung der Fahrzeugposition an das System melden.

<span style="color:#FF0000">Hinweis:</span>

<span style="color:#FF0000">Beschreibung RCS PosNID ergänzen</span>

Die Geschwindigkeit ist in Schritten zu je 5km/h anzugeben.

#### RCS-E Speed Limit \[0x0B.0x09\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">??</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

#### RCS-E Look Ahead \[0x0B.0x0A\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2 [4]</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Signal/Stellung</td>
<td colspan="2" style="text-align: center;">Distanz</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x05</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Signal/Stellung</td>
<td colspan="2" style="text-align: center;">Distanz</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Über die Abfrage kann ein Fahrpult das Stellwerk Fragen, auf welches Signal das Fahrzeug zufährt.

Die Stellwerks Software kann diese Information entweder ‚ungefragt‘ als Event melden, oder per ACK eine entsprechende Abfrage beantworten.

Sofern eine Stellwerks Software diese Funktion implementiert, besteht die typische Anwendung darin, dass die PC-Software mithilfe dieses Kommandos dem Lokführer (=System/MX32) das nächste Signal anzeigt.

Im Feld ‚Tab‘ befindet sich die Stellwerks Kennung (Max. 7 Bit bzw. 0 … 128).

Im Feld ‚StType‘ befindet sich der Stellwerks Type (Max. 0 … 11).

Im Feld ‚ Signal/Stellung‘ wird die Signal Art und Stellung an das System übermittelt.

Von den 16 verfügbaren Bits, werden die höchsten 10 Bit für die Signal Art verwendet und verbleibende 6 Bit dienen der Stellungsinformation.

Die Entfernung sind einfach die aktuellen Meter zum Signal (14 Bit, 0 … 16383).

####  RCS-E Shunting \[0x0B.0x0B\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2 [4]</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">[Stellwerk]</td>
<td></td>
<td></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Stellwerk</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td colspan="2" style="text-align: center;">Stellwerk</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Diese Datagramme sind für einen ‚vorbildgerechten‘ Rangierbetrieb vorgesehen.

<span style="color:#FF0000">Der genaue Ablauf ist jedoch noch in Definitions-Phase.</span>

### Panel (Railway Control System), Definition \[0x0C\]

Die Panel Group erlaubt dass festlegen von Panels, Fahrwegen, Stellwerken.

#### Panel Header \[0x0C.0x00\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;">Modul-NId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;">Modul-NId</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Der Panel Header legt fest in welchem Modul das jeweilige Panel gespeichert werden soll.

Aktuell wird dies vom MX10 selbst und den StEin Modulen unterstützt.

#### Panel Options \[0x0C.0x01\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;">Option Code</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;">Option Code</td>
<td colspan="2" style="text-align: center;">Option Value</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">Panel-NId</td>
<td colspan="2" style="text-align: center;">Option Code</td>
<td colspan="2" style="text-align: center;">Option Value</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

####  RCS-D Options \[0x0C.0x06\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;">Value</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x04</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td colspan="2" style="text-align: center;">Option</td>
<td colspan="2" style="text-align: center;">Value</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Mit Hilfe dieser Datagramme können diverse Einstellungen für Abläufe abgefragt bzw. Festgelegt werden.

Option = 0x0001: Zeitbasis Multiplikator.

#### RCS-D Item: Command Switch \[0x0C.0x08\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">Wait</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Pos</td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">Wait</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Pin</td>
<td style="text-align: center;">Pos</td>
</tr>
</tbody>
</table>

Dieses Datagramm dient zum simplen modifizieren von Schaltfolgen/Weichenstraßen.

‚ScriptNId‘ ist der jeweilige Task, dieser MUSS zuvor angelegt werden!! Sollte er nicht vorhanden sein, antwortet das Zs100 mit Step = 0xFFFF, ObjNId=0xFFFF, Pin = 0xFF, Pos=0xFF.

‚Step‘ gibt an, welcher Schritt der Schaltfolge zu ändern ist.

‚Wait‘ gibt an wie viele Ticks zum ‚vorigen‘ Schritt abzuwarten sind.

‚ObjNId‘ ist jene NetworkId, welche den Befehl auszuführen hat (z.B.: DCC Dekoder, MX8, StEin, …).

‚Pin‘ ist der jeweilige Anschlusspin, welcher in den Zustand ‚Pos‘ zu schalten ist.

#### RCS-D Item: Command ‚A‘ \[0x0C.0x0A\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">Wait</td>
<td colspan="2" style="text-align: center;">Cmd</td>
<td colspan="2" style="text-align: center;">Object-NId</td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0A</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">Wait</td>
<td colspan="2" style="text-align: center;">Cmd</td>
<td colspan="2" style="text-align: center;">Object-NId</td>
</tr>
</tbody>
</table>

Diese Datagramme dienen dem Zugriff auf den Command Teil ‚A‘.

Bei Abfrage (Req=0b00) erhält man das Command Objekt und den Befehl, den das Objekt ausführen soll.

Dies kann per Command Datagramm (Cmd=0b10) geändert werden.

Wenn im Command als Step Nummer 0xFFFF angegeben wird, so wird das Task-Command an den genannten Task angefügt.

#### RCS-D Item: Command ‚B‘ \[0x0C.0x0B\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">0</td>
<td colspan="2" style="text-align: center;">Item</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">0</td>
<td colspan="2" style="text-align: center;">Item</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b10</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Pin</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0x0B</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">RCS-NId</td>
<td style="text-align: center;">Step</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Pin</td>
<td colspan="2" style="text-align: center;">Value</td>
</tr>
</tbody>
</table>

Dieses Datagramm ‚Verlängert‘ das Datagramm 0x0C.0x0A um weitere Angaben für den jeweiligen Schritt.

Je nach ‚Cmd‘ im Teil ‚A‘ befinden sich unter DB5/6 entweder ein 16 Bit Wert oder Typ und Pin wie in den Zubehörbefehl Pin6 (0x01.0x06) vorgesehen.

### Interface Option \[0x0A.0x0A\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Value</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">NID</td>
<td colspan="2" style="text-align: center;">Type</td>
<td colspan="4" style="text-align: center;">Value</td>
</tr>
</tbody>
</table>

Durch diese Datagramme kann eine PC Software diverse Kommunikationsoptionen abfragen bzw. einstellen.

Derzeit ist nur Type=0x0000 und 0x0001 verwendet/definiert.

##### Info Values für Type 0x0000

| **Type** | **Value Bits** | **Verwendung** |
|:--:|---:|----|
| 0x0000 | 0 | ‚Lange‘ Datagramme Ein/Aus (0/1) |
|  | 1 | Sperr Logik Ein/Aus |
|  | 2 | Fahrstraßen (PC Software stellt Fahrstraßeninformationen zur Verfügung) |
|  | 3 |  |
|  | 4 |  |
|  | 5 |  |
|  | 6 |  |
|  | 7 |  |
|  | 8 |  |
|  | 9 |  |
|  | 10 |  |
|  | 11 |  |
|  | 12 |  |
|  | 13 |  |
|  | 14 |  |
|  | 15 |  |
|  | 16 | MX9 ‚0‘ Zugnummern senden |
|  | 17 | Full Power Message siehe \[0x00.0x00\] |
|  |  |  |
|  |  |  |
|  |  |  |
|  |  |  |
|  |  |  |
|  |  |  |

#####  Info Values für Type 0x0001

| **Type** | **Value** | **Verwendung**              |
|:--------:|----------:|-----------------------------|
|  0x0001  |    0x0000 | ZIMO Intern                 |
|          |    0x0010 | Kennung für ESTWGJ          |
|          |    0x0018 | RocRail                     |
|          |           |                             |
|          |    0x0020 | Kennung für STP             |
|          |    0x0021 | Kennung für Pfusch          |
|          |           |                             |
|          |    0x0030 | Kennung für TrainController |
|          |    0x0031 | Kennung für TrainProgrammer |
|          |           |                             |
|          |    0x0040 | RailManager                 |
|          |           |                             |
|          |    0x0050 | Win-Digipet                 |
|          |           |                             |
|          |    0x0070 | iTrain                      |

#### RF Connect Make/Kill \[0x0A.0x10\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">Task</td>
<td style="text-align: center;">Chn.</td>
<td colspan="2" style="text-align: center;">Cu-NID</td>
<td colspan="4" style="text-align: center;">Cu-UID</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">Task</td>
<td style="text-align: center;">Chn.</td>
<td colspan="2" style="text-align: center;">Cu-NID</td>
<td colspan="4" style="text-align: center;">Cu-UID</td>
</tr>
</tbody>
</table>

Durch das Command wird eine Funkverbindung zu der durch ‚CU-NID‘ angegebene Zentrale aufgebaut bzw. wieder abgebaut. Das Funkmodul bestätigt den Empfang der Nachricht durch ‚ACK‘.

##### RF Control Tasks

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 48%" />
<col style="width: 39%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Task</strong></th>
<th></th>
<th>Chn.</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><p>0x1x</p></td>
<td><p>Verbindungsaufbau: x‘ gibt das Land an:<br />
‚1‘ : Amerika<br />
‚2‘: Europa</p>
<p>‚F‘ : Alle restlichen Länder</p></td>
<td><p>Funk Kanalnummer</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x80</td>
<td>Funk Fehler Meldungen</td>
<td><p>Fehler Meldungen</p>
<p>0x00 🡺 Kein Fehler, Error Clear</p>
<p>0x01 🡺 Funkmodul Fehler</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0xFx</td>
<td>Verbindung abbauen</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

####  RF State \[0x11\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">Task</td>
<td colspan="2" style="text-align: center;">Wert</td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0A</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b1x</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">Task</td>
<td colspan="2" style="text-align: center;">Wert</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Statusabfrage und -meldungen des Funkmodules.

Während des Auf-/Abbaus meldet das Funkmodul periodisch den jeweiligen Schritt/Zustand des Auf- und Abbaus der Funkverbindung (zumindest. alle 500mS).

Während des aktiven Betriebes meldet es die jeweilige Feldstärke.

Wenn die periodischen Meldungen ausbleiben, sendet das Fahrpult eine Abfrage, wird diese auch nicht beantwortet, so geht das Fahrpult von einem Defekt des Funkmodules aus.

##### RF State Tasks

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 58%" />
<col style="width: 30%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Task</strong></th>
<th><strong>Beschreibung</strong></th>
<th><strong>Wert</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x0001</td>
<td>Zwischen Meldungen während dem Verbindungsaufbau</td>
<td>0 … 255</td>
</tr>
<tr>
<td style="text-align: right;">0x0002</td>
<td>Feldstärke</td>
<td>0 … 255</td>
</tr>
<tr>
<td style="text-align: right;">0x0003</td>
<td>Akku Spannung in mV</td>
<td>0 (Entladen)<br />
3600 … 4200mV</td>
</tr>
<tr>
<td style="text-align: right;">0x0010</td>
<td>Buffer State</td>
<td>0x0000 = Buffer verfügbar<br />
0xFFFF = Voll</td>
</tr>
<tr>
<td style="text-align: right;">0x0011</td>
<td>Buffer Clear</td>
<td>0 = Alle Buffer löschen<br />
NId = Alle Buffer für NId löschen</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

### File Control \[0x0E\]

Mit Hilfe der ‘File Control \[0x0E\]’ Group wird der File Transfer gesteuert.

##### File Types

| **File Type** | **Beschreibung**               |
|--------------:|--------------------------------|
|        0x010x | GUI Sprache 0 … F              |
|        0x011x | Bezeichnungen in Sprache 0 … F |
|               |                                |
|        0x1501 | MX10 Firmware                  |
|        0x1502 | MX10 XILINX                    |
|        0x1503 | MX10 Funkprozessor             |
|        0x3001 | MX32, Rev. 5 Firmware          |
|        0x3301 | MX32, Rev. 7 Firmware          |
|        0x3303 | MX32, Rev. 7 Funkprozessor     |
|        0x9001 | StEin Firmware                 |
|        0x9002 | StEin XILINX                   |
|        0x9004 | StEin Config                   |
|        0x9005 | StEin Sound                    |
|        0x9201 | Roco Melder 10808 Firmware     |
|        0x9204 | Roco Melder 10808 Config       |
|        0x9206 | Roco Booster 10806/10807       |
|               |                                |
|               |                                |

<span style="color:#5B9BD5">***Hinweis:***</span>

<span style="color:#5B9BD5">***Diese Liste wird nach Bedarf ergänzt!!!***</span>

#### File Control, State \[0x0E.0x00\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x00</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x00</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b1x</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Abfrage für Datentransfer Zustand

<span style="color:#FF0000">*Derzeit noch nicht implementiert*</span>

#### File Control, List \[0x0E.0x01\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x01</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x01</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">Index</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
</tr>
</tbody>
</table>

File Liste für File Type Abfragen.

####  File Control, Open \[0x0E.0x04\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x04</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">DestNId</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x04</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">SrcNId</td>
<td colspan="2" style="text-align: center;">State</td>
</tr>
</tbody>
</table>

Mit dem File Open Command wird ein File Transfer Stream geöffnet.

Der File Absender sendet ein Open Command \[0b01\] an das Gerät mit der ‚DestNId‘, dem File Type und einer Stream/File Id.

Das Betroffene Modul antwortet mit ‚ACK‘. Die ‚SrcNId‘ ist die NId des Absenders (Aus dem CAN des Commands Identifier). Im ACK müssen FileType und FileId mit dem Command übereinstimmen, mit ‚State‘ gibt der Empänger des Streams seinen Status an.

|        **State** | **Beschreibung**                               |
|-----------------:|------------------------------------------------|
|           0x0000 | Ungültig, Modul unterstützt die Funktion nicht |
| 0x0001 …. 0xFFFE | Statusmeldung, nach Bedarf zu ergänzen         |
|           0xFFFF | Open abgelehnt / Cancel                        |
|                  |                                                |

#### File Control, Info \[0x0E.0x05\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">InfoType</td>
<td colspan="4" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">InfoType</td>
<td colspan="4" style="text-align: center;">InfoData</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">InfoType</td>
<td colspan="4" style="text-align: center;">InfoData</td>
</tr>
</tbody>
</table>

Das File Control Info Req, Cmd, Ack dient dem Austausch von File Informationen.

##### File Control Info Types

| **Info Type** | **Beschreibung**                       |           |
|--------------:|----------------------------------------|-----------|
|        0x0001 | Gesamt Länge der Daten                 | Mandatory |
|        0x0002 | File CRC32                             | Mandatory |
|        0x0003 | Block Size (Für CAN typisch 2048Bytes) | Mandatory |
|        0x0011 | File Version                           | Optional  |
|        0x0011 | File Date                              | Optional  |
|        0x0012 | File Time                              | Optional  |
|        0xFFFF | Negativ Response                       | Optional  |

Sollte der Empfänger Infos ablehnen, so kann er dies entweder durch Angabe seiner Grenzen machen, oder durch Antworten mit einer negativen Response.

Beispiel:

Sender möchte 5Mbyte übertragen, der Empfänger hat aber nur für 4Mbyte Platz 🡺 ACK mit Data = 4Mbyte

Sender will File Version 1.2.3, welche der Empfänger nicht hat/kennt 🡺 ACK mit negativ Response.

<span style="color:#5B9BD5">***Hinweis:***</span>

<span style="color:#5B9BD5">***Diese Liste wird nach Bedarf ergänzt!!!***</span>

####  File Control, Close \[0x0E.0x07\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">DestNId</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b1x</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">FileType</td>
<td colspan="2" style="text-align: center;">SrcNId</td>
<td colspan="2" style="text-align: center;">State</td>
</tr>
</tbody>
</table>

Durch diesen Befehl wird ein File Transfer beendet.

Wenn der Empfänger zur Verarbeitung der Daten mehr als 100mS benötigt, so muss er dies per Event etwa alle 500mS wiederholen.

Dabei gilt ‚State = 0x0000‘ endgültig abgeschlossen, State 0x0001 … 0xFFFE Close läuft, 0xFFFF Cancel.

Wenn der Empfänger das Close ‚verzögern‘ will (Weil er noch Verarbeitungszeit benötigt), so sollte er im State die Restlaufzeit in mS angeben.

Erst EIN ACK beendet den Transfer endgültig.

#### File Control, Data Init \[0x0E.0x11\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">Block Size</td>
<td colspan="4" style="text-align: center;">File Pos</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">Block Size</td>
<td colspan="4" style="text-align: center;">File Pos</td>
</tr>
</tbody>
</table>

Mit diesem Command legt der Absender fest ab welchem Byte der folgende Stream startet.

Ebenso wie viele Bytes in dem folgenden Stream übertragen werden.

BEVOR der Absender den Stream senden darf, muss er das ACK des Empfängers abwarten.

Dieser muss klarerweise mit der gleichen FileId und File Pos antworten.

Sobald dieses Handshake abgeschlossen ist, überträgt der Sender die Daten mit der Gruppe 0x0F (siehe dort).

Am CAN Bus beträgt die maximale Block Size 2048Byte.

Sollte die vom Absender angegebene Block Size grösser sein, als jene, welche der Empfänger verarbeiten kann,

so muss der Empfänger mit seiner Maximal Block Size antworten.

In diesem Falle hat der Absender zu entscheiden, ob er die kleinere Block Size verwenden will (Sollte im Normalfall kein Problem sein) und das Data Init erneut mit der angepassten Block Size zu senden.

Oder, wenn dies nicht möglich ist, muss er den Transfer beenden.

Ähnliches gilt für die File Pos, wenn diese außerhalb des gültigen Bereiches liegt, so muss der Empfänger mit

File Pos = 0xFFFFFFFF antworten. Der Sender kann erst nach erneuten senden mit korrekter File Pos weiterarbeiten.

<span style="color:#FF0000">**ERST wenn der Data Init Handshake von Sender und Empfänger gültig abgeschlossen ist, dürfen tatsächlich Daten gesendet werden.**</span>

#### File Control, Data Ack \[0x0E.0x12\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">Reserved</td>
<td colspan="4" style="text-align: center;">CRC32</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">2</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="4" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">Reserved</td>
<td colspan="4" style="text-align: center;">CRC32</td>
</tr>
</tbody>
</table>

Sobald der Empfänger die Daten Empfangen/Verarbeitet hat meldet er dies durch ein ACK an den Absender.

Eine Abfrage ist daher im Normalfall nicht notwendig!!!

HINWEIS:

Der Empfänger kann/darf das ACK bis zu einer Sekunde verzögert senden, wenn er den Block länger offenhalten will, so muss er zumindest 1x/Sekunde ein Evt senden.

#### File Control, Data NAck \[0x0E.0x13\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0E</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x13</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4</span></td>
<td colspan="2" style="text-align: center;">FileId</td>
<td colspan="2" style="text-align: center;">Error Code</td>
<td colspan="4" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Sollte beim Datentransfer ein Fehlerzustand auftreten, so kann der Empfänger dies JEDERZEIT per Data NACK Event melden.

Error Code = 0x0000 🡺 Fehlerzustand beendet

Error Code = 0x0001 🡺 Datagramm out of Sequenz

Error Code = 0x0002 🡺 Pause (Empfänger wünscht Pause),

Muss durch ein Event mit Code = 0x0000 beendet werden.

<span style="color:#5B9BD5">***Hinweis:***</span>

<span style="color:#5B9BD5">***Diese Liste wird nach Bedarf ergänzt!!!***</span>

### File Transfer \[0x0F\]

#### File Transfer \[0x0F.nn\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 16%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Counter</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x0F</span></td>
<td style="text-align: center;"><span style="color:#548DD4">Counter</span></td>
<td style="text-align: center;"><span style="color:#548DD4">FileId</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0 .. 8</span></td>
<td colspan="8" style="text-align: center;"></td>
</tr>
</tbody>
</table>

Nach dem Data Init wird der eigentliche Daten Stream mit diesem Datagramm übertragen.

Der Absender überträgt im Counter die Datagramm Nummer INNERHALB des jeweiligen Blockes.

Startet also nach dem Block Init mit Counter=0 und zählt bei jedem Datagramm hoch.

Somit kann ein Block maximal 256x8=2048 Bytes übertragen.

Sollte der Empfänger einen Fehler erkennen (z.B.: Counter out of Sequenz), die Daten nicht mit der Sendegeschwindigkeit verarbeiten können, oder aus sonstigen Gründen den Transfer unterbrechen wollen, so kann er dies jederzeit durch das Data NACK Command machen.

## Zusatz Befehle für PC Anbindung über LAN:

Um die PC Kommunikation zu optimieren, stehen einige Datagramme in einer lang-Form zur Verfügung.

Damit kann ein PC mehr Informationen in einem Datagramm abfragen und senden.

Die Ausgangsbasis dieser ‚Lang’ Datagramme sind die jeweiligen CAN Datagramme in den Gruppe 0x00 bis 0x0F.

Beispiel Modul Power Info:

Das CAN Datagramme hat die Gruppe 0x08, Command 0x00.

Die PC (lang) Form hat die Gruppe 0x18, Command 0x00.

Auch Inhalts mäßig sind diese Datagramme extrem ähnlich. Da am CAN nur 8 Datenbytes zur Verfügung stehen, werden der Zustand und die aktuellen Strom/Spannungswerte abwechselnd je Schiene übertragen. Da UDP jedoch 1536 Nutzdatenbytes haben (genutzt werden jedoch maximal 1024) können beide Schienen Zustände und die beide Strom/Spannungswerte in einem Datagramm gesendet werden (lang Form).

Ähnliches gilt auch für das Übertragen von Namen, Zugnummern, usw. letztendlich transportieren die lang Datagramme den gleichen Inhalt wie die CAN Datagramme, fassen diese jedoch sinnvoll zusammen und reduzieren damit den Trafik.

### UDP ONLY: Data Group \[0x11\]

#### PC ONLY: Accessory Data eXtended \[0x11.0x05\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Damit kann der Gleiszustand von einem MX9 oder StEin abgefragt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 12%" />
<col style="width: 3%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 31%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7..10</th>
<th style="text-align: center;">Objekt Data<br />
DB 11…</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">10</span></td>
<td style="text-align: center;">SrcNId</td>
<td style="text-align: center;">ObjNId</td>
<td style="text-align: center;">SubId</td>
<td style="text-align: center;">Pin‘s</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x05</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10/0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">(52)</span></td>
<td style="text-align: center;">SrcNId</td>
<td style="text-align: center;">ObjNId</td>
<td style="text-align: center;">SubId</td>
<td style="text-align: center;">Pin‘s</td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Die ‚SrcNID‘ (Source/Quell Net ID) gibt an welches Gerät die Frage beantworten soll. Typischerweise ist die die NID jener Zentrale, mit welcher der PC verbunden ist. Kann aber vor allem in einem Netzwerk auch ein anderes Gerät (z.B.: Tab, anderer PC) sein.

Gleisabschnittsdaten (SubId = 0x00):

| **DB** | **Len** | **Inhalt**                                       |
|-------:|--------:|--------------------------------------------------|
|   5..8 |       4 | 8x Gleis Stati gem. ‚Simpel‘ Datagramm 0x01.0x02 |
|  9..12 |       4 | HLU Info                                         |
| 13..16 |       4 | 16x Eingang                                      |
| 17..20 |       4 | 16x Ausgang                                      |
| 21..52 |      32 | Je 2 Byte für die Erkannte Zugnummern            |
|        |         |                                                  |
|        |         |                                                  |
|        |         |                                                  |
|        |         |                                                  |

### UDP ONLY: Data Group \[0x12\]

#### UDP ONLY: Loco State eXtended \[0x12.0x00\]

<table class="zspec" style="width:97%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 11%" />
<col style="width: 39%" />
</colgroup>
<thead>
<tr>
<th><span style="color:#70AD47">Grp</span></th>
<th><span style="color:#70AD47">Cmd</span></th>
<th><span style="color:#70AD47">M</span></th>
<th><span style="color:#70AD47">ID</span></th>
<th><span style="color:#70AD47">DLC</span></th>
<th><span style="color:#70AD47">DB<br />
1 .. 2</span></th>
<th><span style="color:#70AD47">DB<br />
3 .. 4</span></th>
<th><span style="color:#70AD47">DB<br />
5 ..</span></th>
</tr>
</thead>
<tbody>
<tr>
<td><span style="color:#70AD47">0x12</span></td>
<td><span style="color:#70AD47">0x00</span></td>
<td><span style="color:#70AD47">0b01</span></td>
<td></td>
<td><span style="color:#70AD47">4</span></td>
<td><span style="color:#70AD47">LocoNId</span></td>
<td><span style="color:#70AD47">Type</span></td>
<td></td>
</tr>
<tr>
<td><span style="color:#70AD47">0x12</span></td>
<td><span style="color:#70AD47">0x00</span></td>
<td><span style="color:#70AD47">0b10</span></td>
<td></td>
<td><span style="color:#70AD47">4…</span></td>
<td><span style="color:#70AD47">LocoNId</span></td>
<td><span style="color:#70AD47">Type</span></td>
<td><span style="color:#70AD47">State</span></td>
</tr>
<tr>
<td><span style="color:#70AD47">0x12</span></td>
<td><span style="color:#70AD47">0x00</span></td>
<td><span style="color:#70AD47">0b11</span></td>
<td></td>
<td><span style="color:#70AD47">4…</span></td>
<td><span style="color:#70AD47">LocoNId</span></td>
<td><span style="color:#70AD47">Type</span></td>
<td><span style="color:#70AD47">State</span></td>
</tr>
</tbody>
</table>

<span style="color:#70AD47">Erweiterte Fahrzeug Status Meldung.</span>

<span style="color:#70AD47">Jedes ‘Loco Activ’ Command wird vom Zs100 per Status Ack ‘bestätigt’. Je nach LAN Client erfolgt dies entweder mit dem Standard 8 Byte CAN Datagram moder durch dieses erweiterte Datagramm.</span>

<span style="color:#70AD47">Wenn der Wert für Type = 0xFFFF, so kann das System die Anfrage nicht beantworten</span>

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 6%" />
<col style="width: 81%" />
</colgroup>
<thead>
<tr>
<th style="text-align: right;"><span style="color:#70AD47">DB</span></th>
<th style="text-align: right;"><span style="color:#70AD47">Len</span></th>
<th><span style="color:#70AD47">Inhalt</span></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">5 .. 6</span></td>
<td style="text-align: right;"><span style="color:#70AD47">2</span></td>
<td><span style="color:#70AD47">Loco OwnerNId: Jenes Gerät, welches dieses Fahrzeug derzeit steuert.<br />
Sollte seit einschalten niemand das Fahrzeug gesteuert haben, ist dieser Wert ‚0‘</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">7 .. 8</span></td>
<td style="text-align: right;"><span style="color:#70AD47">2</span></td>
<td><span style="color:#70AD47">Loco TrainNId: Identifikation für Zug, sofern dieses Fahrzeug einem Zug zugeordnet ist.<br />
Ist dieser Wert ‚0‘, so gehört das Fahrzeug zu keinem Zug</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">9 .. 12</span></td>
<td style="text-align: right;"><span style="color:#70AD47">4</span></td>
<td><span style="color:#70AD47">Zeitpunkt des letzten Steuerbefehls (mS seit System Start)</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">13 .. 16</span></td>
<td style="text-align: right;"><span style="color:#70AD47">4</span></td>
<td><span style="color:#70AD47">Fahrzeug Geschwindigkeit inkl. Stopp, RailCom Richtung, Schienen Format, Fahrstufen, …</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">17 .. 24</span></td>
<td style="text-align: right;"><span style="color:#70AD47">8</span></td>
<td><span style="color:#70AD47">Fahrzeug Funktions Zustand (je 1 Bit für alle 64 Funktionen)</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">25 .. 28</span></td>
<td style="text-align: right;"><span style="color:#70AD47">4</span></td>
<td><span style="color:#70AD47">Anzahl ausgesendeter DCC Befehle (für dieses Fahrzeug)</span></td>
</tr>
<tr>
<td style="text-align: right;"><span style="color:#70AD47">29 .. 32</span></td>
<td style="text-align: right;"><span style="color:#70AD47">4</span></td>
<td><span style="color:#70AD47">Anzahl empfangener RailCom Datagramme (für dieses Fahrzeug)</span></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">2</td>
<td>NId jenes Moduls (MX9, StEin, R10808, ..) welches die letzte Position gemeldet aht</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">2</td>
<td>Pin (Anschluss) jenes Moduls, welche die letzte Positionsmeldung gesendet hat.</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">4</td>
<td>Zeitpunkt der letzten Positionsmeldung</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">4</td>
<td>ZIMO Decoder Nummer (CV 250…)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">4</td>
<td>RCN 218 UId</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">2</td>
<td>Decoder Vendor Num</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">2</td>
<td>Flags</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">2</td>
<td>RailCom Geschwindigkeit</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">1</td>
<td>Schienen Spannung</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">1</td>
<td>Quality of Service</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">51 .. 63</td>
<td style="text-align: right;">12</td>
<td>Dummy</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

### UDP ONLY: eXtended TSE Group \[0x16\]

#### TSE Info \[0x16.0x02\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 21%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
<th style="text-align: center;">DB10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b1x</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">State</td>
<td style="text-align: center;">Code</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td colspan="2" style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Durch diese Datagramme meldet die Zentrale (MX10) die diversen Programmierzustände.

Während dem Lesen bzw. Schreiben enthält ‚State‘ den aktuellen Status und Count einen Zähler für den jeweiligen Status.

Wenn die jeweilige CV gelesen bzw. geschrieben ist, wird dies entweder durch das jeweilige ACK Datagramm gemeldet, bzw. bei einem Nichterfolg durch ein ‚Info ACK‘ mit Angabe des Fehlercodes beendet.

Hinweis: Bitte CAN Datagramm Doku beachten

#### TSE Prog Write Bit \[0x16.0x06\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Bit Code:

Bit 0: Wert des zu schreibenden Bits (0/1)

Bit 1..3: Bit Nummer

#### UDP TSE Prog Read \[0x16.0x08\]

Mit den TSE Read Befehlen können CV’s aus einem Decoder gelesen werden.

Ob dies per POM (Default) oder Service Mode Befehlen geschehen soll entscheidet der gewählte TSE Mode (Cmd=0x00).

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 21%" />
<col style="width: 14%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9..DB10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">10</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
</tbody>
</table>

Das Kommando (0b01) veranlasst, dass die Zentrale (NID) einen ‚Config Read‘ Befehl an den Schienendecoder (FahrzeugNID) sendet.

Solange der Lesebefehl ‚aktiv‘ ist, wird durch ‚TSE Info’s der Fortschritt gemeldet.

Sobald die Zentrale den gewünschten Config Wert hat wird dies durch ein ‚TSE Read ACK‘ Telegramm gemeldet.

#### UDP TSE Prog Write \[0x16.0x09\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Val</td>
</tr>
</tbody>
</table>

Das Kommando (0b01) veranlasst, dass die Zentrale (NID) einen ‚Config Write‘ Befehl an den Schienendecoder (FahrzeugNID) sendet.

Solange der Schreibbefehl ‚aktiv‘ ist, wird durch ‚TSE Info’s der Fortschritt gemeldet.

Sobald die Zentrale den gewünschten Config Wert geschrieben wird dies durch ein ‚TSE Write ACK‘ Telegramm gemeldet.

ACHTUNG:

Nach Read/Write Befehlen sollte das jeweilige Steuergerät (MX32, PC, …) eine Pause von ca. 200mS einhalten. Dies dient dazu, dass andere Schienenbefehle abgearbeitet werden können.

#### UDP TSE Prog Write Bit \[0x16.0x0B\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 20%" />
<col style="width: 17%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 .. DB8</th>
<th style="text-align: center;">DB9</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b01</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Bit Code</td>
</tr>
<tr>
<td style="text-align: center;">0x16</td>
<td style="text-align: center;">0x09</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">9</td>
<td colspan="2" style="text-align: center;">SysNId</td>
<td colspan="2" style="text-align: center;">FahrzeugNID</td>
<td style="text-align: center;">Cfg Num</td>
<td style="text-align: center;">Bit Code</td>
</tr>
</tbody>
</table>

Bit Code:

Bit 0: Wert des zu schreibenden Bits (0/1)

Bit 1..3: Bit Nummer

#### UDP ONLY: 16 Bit Write (CV 17/18, 32/32) \[0x16.0x0D\]

<span style="color:#2E74B5">Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).</span>

<span style="color:#2E74B5">Damit können die Doppel CV’s 17/18 (lange Adresse) und CV 31/32 (Page Index) mit einem Befehl geändert werden.</span>

<table class="zspec" style="width:97%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 11%" />
<col style="width: 15%" />
<col style="width: 23%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7..8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0D</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">SysNId</td>
<td style="text-align: center;">LocoNId</td>
<td style="text-align: center;">DualNum</td>
<td style="text-align: center;">CV-Wert</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x0D</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">SysNId</td>
<td style="text-align: center;">LocoNId</td>
<td style="text-align: center;">DualNum</td>
<td style="text-align: center;">CV-Wert</td>
</tr>
</tbody>
</table>

<span style="color:#2E74B5">Unter SysNId ist die NId jenes Sysems anzugben, welches die Schreiboperation durchzuführen hat.</span>

<span style="color:#2E74B5">Typischerweise ist es jene des MX10 mit welchem die aktuelle Verbindung besteht.</span>

<span style="color:#2E74B5">Die LocoNId (wie immer) ist die NId (Bei DCC = Adresse) des jeweiligen Fahrzeuges.</span>

<span style="color:#2E74B5">Als ‚DualNum‘ ist das jeweils zu schreibende CV-Paar anzugeben, dabei gilt:</span>

<span style="color:#2E74B5">1718: Schreiben in die CV’s 17 und 18, entspricht der langen Fahrzeug Adresse</span>

<span style="color:#2E74B5">3132: Schreiben in die CV’s 31 und 32, entspricht dem jeweiligen Page Index für Indexierte CV’s.</span>

<span style="color:#2E74B5">Bitte Hinweise im Anhang beachten.</span>

#### UDP ONLY: Loco SignUp Control \[0x16.0x11\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Steuerung der Fahrzeug Anmeldung Fahrzeug Anmeldung gesteuert werden (RCN218 + ZIMO Eränzungen)

<table class="zspec" style="width:97%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 11%" />
<col style="width: 15%" />
<col style="width: 23%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7..10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;">Repeat</td>
<td style="text-align: center;">Intervall</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;">Repeat</td>
<td style="text-align: center;">Intervall</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x11</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;">Repeat</td>
<td style="text-align: center;">Intervall</td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Action=0x0000: Anmeldung beenden

Action=0x0001: Anmeldung starten

Wenn ‚Anmeldung starten‘, dann geben Repeat die Anzahl der ‚Logon Enable‘ Aussendungen an und Intervall das Zeitintervall der Aussendungen.

Hinweis: das Intervall hat eine Zeitbasis von 100mS, sprich Intervall ‚1‘ bedeutet alle 100mS wird ein Logon Enable gesendet (Etwa jeder 10. DCC Befehl, bzw. ca. 10x je Sekunde)

Der jeweilige ‚Repeat‘ wird per Event (0b10) gemeldet.

#### UDP ONLY: Loco SignUp Info \[0x16.0x12\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Mit dem folgenden Datagrammen erfolgt die Anmeldung:

<table class="zspec">
<colgroup>
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 8%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 8%" />
<col style="width: 10%" />
<col style="width: 10%" />
<col style="width: 14%" />
<col style="width: 21%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1</th>
<th style="text-align: center;">DB<br />
2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7..10</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">10</span></td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;">Flags</td>
<td style="text-align: center;">LocoNId</td>
<td style="text-align: center;">Vendor</td>
<td style="text-align: center;">DecoderUId</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x12</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">Action</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">LocoNId</td>
<td style="text-align: center;">Vendor</td>
<td style="text-align: center;">DecoderUId</td>
</tr>
</tbody>
</table>

Sobald ein Decoder auf Logon Enable reagiert, wird der Hersteller und die Decoder UId gemeldet (Action = 0x01).

Wenn der Decoder auf ‚ShortInfoGet‘ Antwortet wird unter LocoNId die von Ihm gewünschte Adresse (Wunschadresse) als Event gemeldet (0x02).

Ein PC sollte auf Action 0x02 warten, in den Flags meldet das MX10 was es über den Decoder ‚weiß‘:

0x08 🡺 Unbekannter Decoder (Hersteller+DecoderUID), Ebenso die Wunschadresse

0x09 🡺 Unbekannter Decoder (Hersteller+DecoderUID), Wunschadresse jedoch vorhanden

0x0A 🡺 Hersteller+Decoder UId sind in der MX10 Datenbank mit der Wunschadresse vorhanden

0x0B 🡺 Hersteller+Decoder UId sind in der MX10 Datenbank aber mit unterschiedlicher Wunschadresse

Hinweis: Die Flags könnten mehr werden, das sind mal die absolut offensichtlichen.

Per Command kann der PC dann das Logon Assign durchführen.

Action 0x8A 🡺 Simple Bestätigung das eh alles passt.

Action 0x8B 🡺 Änderung der Adresse für den Deocoder (inkl. Anpassung der MX10 Datenbank).

####  UDP ONLY: Decoder GUI Control \[0x16.0x14\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Durch das Decoder GUI Control Command kann ein Gerät (Fahrpult, App, …) die im Decoder gespeicherte GUI abrufen.

<table class="zspec" style="width:97%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 12%" />
<col style="width: 11%" />
<col style="width: 14%" />
<col style="width: 22%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 8</th>
<th style="text-align: center;">DB<br />
8 ..</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x14</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">DecoderNId</td>
<td style="text-align: center;">Control</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">0x0100</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">0x0201</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x14</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b10</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">DecoderNId</td>
<td style="text-align: center;">Control</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x16</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x14</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td style="text-align: center;">DecoderNId</td>
<td style="text-align: center;">Control</td>
<td style="text-align: center;">Data</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">0x0100</td>
<td style="text-align: center;">0/0xFFFFeee</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">0x0201</td>
<td style="text-align: center;">0/0xFFFFeee</td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Decoder GUI Abruf Start:

- Command (M=0b01): Angabe der Decoder NId (Fahrzeugadresse),\
  Control = 0x0100 🡺 ZIMO GUI

> Control = 0x0201 🡺 RCN218 Data Block ‚a‘

Antwort (ACK) vom System:

- Decoder NId, Control 0x0100/0x0201,\
  Data=0x00000000 wenn Abfrage gestartet wurde,\
  Data=0xFFFFeeee wenn Abfrage aktuell nicht machbar, Ursache in ‚eeee‘ codiert

Events vom System während Prozess läuft:

### UDP ONLY: Data Group \[0x17\]

#### Item List by Index \[0x17.0x01\]

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 8%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
<th style="text-align: center;">DB9…</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">SrcNId</td>
<td colspan="2" style="text-align: center;">GroupNId</td>
<td colspan="2" style="text-align: center;">Index</td>
<td>Max</td>
<td>Flags</td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x07</td>
<td style="text-align: center;">0x01</td>
<td style="text-align: center;">0b11</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Idx1</td>
<td colspan="2" style="text-align: center;">NId1</td>
<td colspan="5" style="text-align: center;">Object State &amp; Info</td>
</tr>
</tbody>
</table>

Details siehe \[0x07.0x01\], Abruf von gespeicherten Objekten im MX10.

Allerdings mit zusätzlichen Informationen zum Objekt.

#### Item List by NId \[0x17.0x02\]

| Grp  | Cmd  |  M   | ID  | DLC | DB 1, 2 | DB 3, 4 | DB 5 …..            |
|:----:|:----:|:----:|:---:|:---:|:-------:|:-------:|---------------------|
| 0x17 | 0x02 | 0b00 |     |  4  | SrcNID  |   NId   |                     |
| 0x17 | 0x02 | 0b11 |     | xx  |   NId   |  Index  | Object State & Info |

##### Object State & Info, wenn die Listenabfrage ein Fahrzeugobjekt betrifft

| **DB** | **Bit** | **Inhalt** |
|---:|---:|----|
| 5 … 8 | 00 ... 03 | Schienen Format |
|  | 04 … 07 | Fahrstufen |
|  | 08 | Richtung ‚Soll‘ (Vorgabe von Bediengerät) |
|  | 09 | Richtung ‚Track‘ (Aktuell an die Schiene gesendete Richtung) |
|  | 10 .. 19 | Fahrstufe im 1024 Format |
|  | 20 .. 22 | Ost/West |
|  | 23 | RailCom Vorhanden |
|  | 24 | ZIMO Ack |
|  | 25 | E-Stop |
|  | 26 | Object gehört zu Zug |
|  | 27 .. 30 | Unused |
|  | 31 | Delete Mark |
|  |  |  |
| 9, 10 | 00 .. 15 | Last Controller |
|  |  |  |

<span style="color:#C00000">Hinweis:</span>

<span style="color:#C00000">Dieser Befehl wird weitere Informationen bekommen!</span>

####  UDP ONLY: Data Value eXtended \[0x17.0x08\]

Dieser Befehl steht nur am PC Interface zur Verfügung (Z20-LAN).

Damit können die Fahrzeug Fahr Daten abgefragt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 40%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
9 .. n</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">SrcID</td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">SubID</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x08</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">12 ..</span></td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">SubID</td>
<td colspan="2" style="text-align: center;">Object Daten</td>
</tr>
</tbody>
</table>

Sofern NId ein Fahrzeug darstellt und SubId = ‚0‘, enthalten die Daten Bytes folgende Objekt Daten:

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 5%" />
<col style="width: 81%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>DB</strong></th>
<th style="text-align: center;"><strong>Len</strong></th>
<th style="text-align: center;"><strong>Inhalt</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">5..6</td>
<td style="text-align: right;">2</td>
<td>Vendor Id (gem. RCN218)</td>
</tr>
<tr>
<td style="text-align: right;">7..10</td>
<td style="text-align: right;">4</td>
<td>Decoder UId (gem. RCN218)</td>
</tr>
<tr>
<td style="text-align: right;">11..12</td>
<td style="text-align: right;">2</td>
<td>ZIMO Decoder Type</td>
</tr>
<tr>
<td style="text-align: right;">13..16</td>
<td style="text-align: right;">4</td>
<td>ZIMO Sound Project</td>
</tr>
<tr>
<td style="text-align: right;">17</td>
<td style="text-align: right;">1</td>
<td>Track Format</td>
</tr>
<tr>
<td style="text-align: right;">18</td>
<td style="text-align: right;">1</td>
<td>Track Function</td>
</tr>
<tr>
<td style="text-align: right;">19..20</td>
<td style="text-align: right;">2</td>
<td>Track Sende Counter</td>
</tr>
<tr>
<td style="text-align: right;">21..22</td>
<td style="text-align: right;">2</td>
<td>Track Empfangs Counter</td>
</tr>
<tr>
<td style="text-align: right;">23..24</td>
<td style="text-align: right;">2</td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">25..26</td>
<td style="text-align: right;">2</td>
<td>OwnerNId: NId des aktiv steuernden Gerätes</td>
</tr>
<tr>
<td style="text-align: right;">27..30</td>
<td style="text-align: right;">4</td>
<td>OwnerTick: Tick des letzten Commands</td>
</tr>
<tr>
<td style="text-align: right;">31..32</td>
<td style="text-align: right;">2</td>
<td>TSE2NId: Gerät welches das Fahrzeug zuletzt auf RüF Priorität gesetzt hat</td>
</tr>
<tr>
<td style="text-align: right;">33..36</td>
<td style="text-align: right;">4</td>
<td>TSE2Tick Tick wann das Fahrzeug zuletzt auf RüF Priorität gesetzt wurde</td>
</tr>
<tr>
<td style="text-align: right;">37..38</td>
<td style="text-align: right;">2</td>
<td>Geschwindigkeit, Richtung</td>
</tr>
<tr>
<td style="text-align: right;">39..42</td>
<td style="text-align: right;">4</td>
<td>Schaltfunktionen 0 … 31. Je ein Bit pro Funktion</td>
</tr>
<tr>
<td style="text-align: right;">43..46</td>
<td style="text-align: right;">4</td>
<td><p>Sonderfunktionen:</p>
<p>Bit 0..3: Rangieren</p>
<p>Bit 4..5: Manual</p></td>
</tr>
<tr>
<td style="text-align: right;">47..112</td>
<td style="text-align: right;">64</td>
<td>32 Analog Funktionen, 1 Byte Nummer, 1 Byte Wert</td>
</tr>
<tr>
<td style="text-align: right;">113..</td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

Sofern NId ein Fahrzeug darstellt und SubId = ‚1‘, enthalten die Daten Bytes folgende Objekt Daten:

| **DB** | **Len** | **Bit** | **Inhalt**                               |
|-------:|--------:|--------:|------------------------------------------|
|   1..2 |       2 |         | Data NId                                 |
|   3..4 |       2 |         | Data Idx                                 |
|   5..8 |       4 |         | Flags                                    |
|        |         |   0..30 |                                          |
|        |         |      31 | Gelöscht                                 |
|  9..12 |       4 |         |                                          |
|        |         |    0..7 | Zug Nummer                               |
| 13..14 |       2 |         | Hersteller Nummer                        |
| 15..18 |       4 |         | Decoder Id                               |
| 19..20 |       2 |         | Decoder Typ                              |
| 21..24 |       4 |         | Sound UId                                |
|     25 |       1 |         | Track Format                             |
|     26 |       1 |         | Anzahl Funktionen                        |
| 27..28 |       2 |         | Anzahl DCC Pakete an Decoder             |
| 29..30 |       2 |         | Anzahl RailCom Rückmeldungen vom Decoder |
| 31..32 |       2 |         | RailCom Rückmelde Flags                  |
| 33..34 |       2 |         | Fahrzeug ‚Besitzer‘                      |
| 35..38 |       4 |         | Letzter Steuerbefehl                     |
| 39..40 |       2 |         | Last P2 Command Sender NId               |
| 41..44 |       4 |         | Last P2 Command Tick                     |
| 45..46 |       2 |         | Speed                                    |
| 47..50 |       4 |         | Function States                          |
| 51..54 |       4 |         | Special Functions                        |
|        |         |    0..3 | Rangier Faktor                           |
|        |         |    4..5 | Manual Mode                              |
|   55.. |      64 |         | 32 Analog Function Num/Val               |
|        |       2 |         | RailCom Speed Value                      |
|        |       4 |         | RailCom Speed SysTick                    |
|        |         |         |                                          |
|        |         |         |                                          |
|        |         |         |                                          |

####  UDP ONLY: Object Name eXtended \[0x17.0x10\]

Dieser Befehl steht nur am PC Interface zur Verfügung (Z20-LAN).

Damit können Objekt Namen (Fahrzeuge, Zubehör, …) abgefragt und geändert werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 12%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7 .. 8</th>
<th style="text-align: center;">DB<br />
9 .. 12</th>
<th style="text-align: center;">DB<br />
13 .. 16</th>
<th rowspan="2" style="text-align: center;">DB<br />
17 .. x</th>
</tr>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">0x17</span></th>
<th style="text-align: center;"><span style="color:#548DD4">0x10</span></th>
<th style="text-align: center;"><span style="color:#548DD4">0b00</span></th>
<th style="text-align: center;"></th>
<th style="text-align: center;"><span style="color:#548DD4">4</span></th>
<th style="text-align: center;">SrcNId</th>
<th style="text-align: center;">ObjNId</th>
<th style="text-align: center;">Type</th>
<th style="text-align: center;"></th>
<th style="text-align: center;"></th>
<th style="text-align: center;"></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4 ..</span></td>
<td style="text-align: center;">SrcNId</td>
<td style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Val1</td>
<td style="text-align: center;">Val2</td>
<td style="text-align: center;">Val3</td>
<td style="text-align: center;">Name</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x10</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">4 ..</span></td>
<td style="text-align: center;">SrcNId</td>
<td style="text-align: center;">ObjNId</td>
<td style="text-align: center;">Type</td>
<td style="text-align: center;">Val1</td>
<td style="text-align: center;">Val2</td>
<td style="text-align: center;">Val3</td>
<td style="text-align: center;">Name</td>
</tr>
</tbody>
</table>

SrcNId gibt an aus welchem Gerät der Namen zu lesen ist.

Mit ObjNId wird angegeben welches Objekt gemeint ist (Fahrzeug, Zubehör, Module, …)

Mit Type wird angegeben welchen Namen/Bezeichnung des Objektes gemeint ist.

Die jeweils gültigen Objekte können per List Command vom System abgefragt werden, wenn die Abfrage bzw. Command an

Ein nicht existierendes Objekt gesendet wird, so antwortet das System mit Type=0xFnnn

Die Parameter Val1 … Val3 sind für zukünftige Erweiterungen reserviert und werden bei Command ignoriert und bei Ack vom System mit ‚0‘ belegt.

Das System speichert maximal 32 Zeichen (inkl. 0x00 Abschluss) für das jeweilige Objekt, längere Namen werde rücksichtslos abgeschnitten.

| **Type** | **Beschreibung** |
|---:|----|
| 0 | Basis Namen für das Objekt (z.B.: Fahrzeug Name, Decoder Name, Panel Name, …) |
| 1…. | Name für Anschluss (derzeit nicht implmentiert) |
|  |  |
|  |  |

Derzeit (MX10: 1.30.0849ff) können diese Datagramme für folgende Objekt Typen genutzt werden:

DCC Decoder (NId Range 0x3000….), Panels (0x60nn), Sound Projects (0x66nn), MX8, MX9.

Die jeweiligen Objekte müssen ZUVOR!! Im System angelegt werden, bzw. aktuell existieren.

In der MX10 Version 1.30.0849 werden die Namen nur Temporär gespeichert, gehen daher bei Power Cycle verloren.

####  UDP ONLY: (Fahrzeug) Funktion Modes Extended \[0x17.0x14\]

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 4%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 10%" />
<col style="width: 41%" />
</colgroup>
<thead>
<tr>
<th><p>Grp</p></th>
<th><p>Cmd</p></th>
<th><p>M</p></th>
<th><p>ID</p></th>
<th><p>DLC</p></th>
<th><p>DB1</p></th>
<th><p>DB2</p></th>
<th style="text-align: center;"><p>DB 3/4</p></th>
<th style="text-align: center;"><p>DB …</p></th>
</tr>
</thead>
<tbody>
<tr>
<td><p>0x07</p></td>
<td><p>0x14</p></td>
<td><p>0b00</p></td>
<td></td>
<td><p>4</p></td>
<td colspan="2"><p>FahrzeugNID</p></td>
<td></td>
<td></td>
</tr>
<tr>
<td><p>0x07</p></td>
<td><p>0x14</p></td>
<td><p>0b01</p></td>
<td></td>
<td><p>4…</p></td>
<td colspan="2"><p>FahrzeugNID</p></td>
<td></td>
<td></td>
</tr>
<tr>
<td><p>0x07</p></td>
<td><p>0x14</p></td>
<td><p>0b11</p></td>
<td></td>
<td><p>4…</p></td>
<td colspan="2"><p>FahrzeugNID</p></td>
<td></td>
<td></td>
</tr>
</tbody>
</table>

Durch das Datagramm M = 0b00, DLC = 3, wird der Funktionsmode für das Fahrzeug ‚FahrzeugNId‘ und der Gruppe ‚Grp‘ abgefragt. Mit dem Datagramm M = 0b01, werden die Funktionsmodi für das für die Tastenliste festgelegt.

Eine Abfrage wird per Datagramm M=0b11.

Tasten Liste

<table class="zspec">
<colgroup>
<col style="width: 17%" />
<col style="width: 5%" />
<col style="width: 77%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>DB</strong></th>
<th style="text-align: center;"><strong>Len</strong></th>
<th style="text-align: center;"><strong>Inhalt</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">5 … 6</td>
<td style="text-align: right;">2</td>
<td><p>Tasten Nummer (Normalerweise die jeweilige DCC Funtion)</p>
<p>Mapping 0 … 63: DCC Funktion 0 … 63</p>
<p>Mapping 256 … 511: DCC Analog Funktion 0 … 255</p>
<p>Mapping 32768 … 65535: DCC Binary State 0 … 32767</p></td>
</tr>
<tr>
<td style="text-align: right;">7 ... 8</td>
<td style="text-align: right;">2</td>
<td><p>Tasten Mode</p>
<p>0b0000000000000000: Dauer</p>
<p>0b0100000000000000: Moment</p>
<p>0b10tttttttttttttt: Zeit, Dauer ‚t‘ x 10mS (10mS … 163.830mS bzw. 163Sekunden/2Min:43Sek)</p></td>
</tr>
<tr>
<td style="text-align: right;">9 … 12</td>
<td style="text-align: right;">4</td>
<td>Angabe für Taste 2</td>
</tr>
<tr>
<td style="text-align: right;">….</td>
<td style="text-align: right;">4</td>
<td>Angabe für Taste ‚n‘<br />
Maximal 64 Tasten/Datagramm (256 Byte)</td>
</tr>
</tbody>
</table>

Hinweis:

Mapping \> 63 derzeit nicht implementiert!

#### UDP ONLY: (Fahrzeug) Funktion Config Extended \[0x17.0x15\]

<table class="zspec" style="width:93%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 9%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
7 .. 8</th>
<th style="text-align: center;">DB<br />
9 .. 10</th>
<th style="text-align: center;">DB<br />
11 .. 12</th>
<th style="text-align: center;">DB<br />
13 …</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td><span style="color:#548DD4">4/6</span></td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">Fx</td>
<td style="text-align: center;">[Typ]</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6 ..</span></td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">Fx</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Addr</td>
<td style="text-align: center;">Mode</td>
<td style="text-align: center;">Icon</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x15</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6 ..</span></td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">Fx</td>
<td style="text-align: center;">Typ</td>
<td style="text-align: center;">Addr</td>
<td style="text-align: center;">Mode</td>
<td style="text-align: center;">Icon</td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Dieses Datagramm liefert die Einstellungen einer Funktionstaste.

Addr: Adresse der Taste, nur für MM2 Fahrzeuge relevant!!

Mode: Dauer, Moment, Zeit, …

Icon: Symbol der Taste

Hinweise:

In Zukunft können weitere Eigenschaft dazukommen, womit dieses Datagramm entsprechend länger wird.

####  UDP ONLY: Loco SpeedTab eXtended \[0x17.0x19\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Damit können die Fahrzeug Geschwindigkeit Tabellen Abgefragt bzw. Festgelegt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 13%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 30%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5</th>
<th style="text-align: center;">DB 6</th>
<th style="text-align: center;">DB<br />
7 .. n</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x19</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">SrcID</td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x19</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;">SrcID</td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;">3</td>
<td style="text-align: center;">3 Punkt Steps/Speed</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

In der Abfrage kann angegeben werden welche Geschwindigeitstabelle abgefragt oder geändert werde soll.

Tab = 0: MX3n Standard Tabelle

Diese enthält so viele Speed Pärchen wie unter ‚Items‘ angegeben.

|              **DB** | **Len** | **Inhalt**                         |
|--------------------:|--------:|------------------------------------|
|  7..8/11..12/15..16 |       2 | Fahrstufe auf 1024 Stufen skaliert |
| 9..10/13..14/17..18 |       2 | Passende kmH                       |

####  UDP ONLY: Loco GUI eXtended \[0x17.0x28\]

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Damit können die Fahrzeug Basis GUI Informationen ans System gesendet werden bzw. abgefragt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 10%" />
<col style="width: 37%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
9 .. n</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x28</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">SrcID</td>
<td style="text-align: center;">NId</td>
<td style="text-align: center;">SubID</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x28</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">12 ..</span></td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">SubID</td>
<td colspan="2" style="text-align: center;">Fahrzeug GUI Daten</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x28</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">12 ..</span></td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">SubID</td>
<td colspan="2" style="text-align: center;">Fahrzeug GUI Daten</td>
</tr>
</tbody>
</table>

In der Abfrage kann angegeben werden welcher GUI Teil/Version abgefragt wird.

Wenn das Datagramm als Abfrage genutzt wird, kann angegeben werden, welches Gerät Antworten soll (SrcNId).

Wenn als SrcNId = 0x000 genutzt wird, so antwortet der MX10 Master.

Mit NId wird angegeben für welches Gerät die GUI abgefragt bzw. beantwortet wird. Derzeit ist nur für Fahrzeuge der GUI Speicher vorgesehen (Es könnte aber auch für andere Geräte ein solcher vorhanden sein).

Per SubId wird angegeben welcher Speicher angefragt bzw. geändert wird.

SubId = 0x0000: System GUI, sofortige Übermittlung an alle Geräte

SubId = 0x1000: LAN/PC/APP (Externe) GUI mit sofortiger Weiterleitung an CAN Bus Geräte

SubId = 0x1001: LAN/PC/APP (Externe) GUI ohne Weiterleitung an CAN Bus Geräte

SubId = 0x8000: Decoder GUI, READ ONLY

Antwort auf Abfrage mit SubId=0x0000:

<table class="zspec">
<colgroup>
<col style="width: 11%" />
<col style="width: 7%" />
<col style="width: 80%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>DB</strong></th>
<th style="text-align: center;"><strong>Size</strong></th>
<th style="text-align: center;"><strong>Inhalt</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">5 … 8</td>
<td style="text-align: right;">4</td>
<td>Version Nummer</td>
</tr>
<tr>
<td style="text-align: right;">9 ... 10</td>
<td style="text-align: right;">2</td>
<td>Flags, Bit 16=Delete</td>
</tr>
<tr>
<td style="text-align: right;">11 ... 12</td>
<td style="text-align: right;">2</td>
<td>Group</td>
</tr>
<tr>
<td style="text-align: right;">13 … 44</td>
<td style="text-align: right;">32</td>
<td>Fahrzeug Name</td>
</tr>
<tr>
<td style="text-align: right;">45 … 46</td>
<td style="text-align: right;">2</td>
<td>Image Num</td>
</tr>
<tr>
<td style="text-align: right;">47 … 50</td>
<td style="text-align: right;">4</td>
<td>Image CRC</td>
</tr>
<tr>
<td style="text-align: right;">51 … 52</td>
<td style="text-align: right;">2</td>
<td>Tacho Num</td>
</tr>
<tr>
<td style="text-align: right;">53 … 56</td>
<td style="text-align: right;">4</td>
<td>Tacho CRC</td>
</tr>
<tr>
<td style="text-align: right;">57 … 58</td>
<td style="text-align: right;">2</td>
<td>Höchste Vorbild Zulassungsgeschwindigkeit (Nicht zwingend die System Höchstgeschwindigkeit!!!)</td>
</tr>
<tr>
<td style="text-align: right;">59 … 60</td>
<td style="text-align: right;">2</td>
<td>Höchste Vorbild Rückwärts Geschwindigkeit</td>
</tr>
<tr>
<td style="text-align: right;">61 … 62</td>
<td style="text-align: right;">2</td>
<td>Typische Rangiergeschwindigkeit (Bremsweg &lt; 500m)</td>
</tr>
<tr>
<td style="text-align: right;">63 … 64</td>
<td style="text-align: right;">2</td>
<td>Antriebsart</td>
</tr>
<tr>
<td style="text-align: right;">65 … 66</td>
<td style="text-align: right;">2</td>
<td><p>Epoche Codierung: Es</p>
<p>E: Oberes Byte, Hauptepoche</p>
<p>S: Unteres Byte, Sub Epoche</p>
<p>Z.B.: Epoche IIIa 🡺 0x0301</p></td>
</tr>
<tr>
<td style="text-align: right;">67 … 68</td>
<td style="text-align: right;">2</td>
<td>Land</td>
</tr>
<tr>
<td style="text-align: right;">69 … 132</td>
<td style="text-align: right;">64x2</td>
<td>Funktionsicons (64)</td>
</tr>
<tr>
<td style="text-align: right;">133 … 196</td>
<td style="text-align: right;">64x2</td>
<td>Funktions Mode‘s</td>
</tr>
</tbody>
</table>

Hinweise:

1\.

Die in diesem Datagramm genutzten Geschwindigkeiten sind jene gem. Typen Zulassung des Vorbildes. Diese können, müssen aber NICHT!!, mit den Tachoeinstellungen zusammenpassen. Werte von ‚0‘ oder \> 500kmH werden ignoriert.

Bei ‚brauchbaren‘ Werten wird die Default Kurve neu berechnet (Kann natürlich per Speed Tabelle in Folge überschrieben werden).

2\.

Derzeit kann ein Fahrzeug bis zu 64 Funktionen enthalten, für jede Funktion kann ein Icon hinterlegt werden.

Die Themen Logik bekommt (Sobald ausreichend definiert) eine eigene Sub Id. Aktuell sind im System die Icon Nummern 700 bis 999 (Somit 299 unterschiedliche) möglich. Auch dieser Punkt wird in Absehbarer Zeit geändert.

### UDP Only: Info / Config Group \[0x18\]

#### Modul Power Info \[0x18.0x00\]

Sofern eine PC Software/Client ‘lange’ Datagramme aktiviert hat, sendet das MX10 seine Gleis Zustands, Strom und Spannungswerte in einem ‘langen’ Datagramm.

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 4%" />
<col style="width: 5%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 58%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3 …..</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x18</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">2</td>
<td colspan="2" style="text-align: center;">Dev-NId</td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x18</td>
<td style="text-align: center;">0x00</td>
<td style="text-align: center;">0b1n</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">22</td>
<td colspan="2" style="text-align: center;">Dev-NId</td>
<td>Daten Details siehe folgende Tabelle</td>
</tr>
</tbody>
</table>

Die ‚Dev-NId‘ ist die Network Id des abgefragten Gerätes, bzw. die Network Id des Ursprungs der Power Info Meldung.

Dies können (aktuell 2020.05.18) das Master MX10(ec), MX10 Booster oder StEin\[e\] sein.

Daten Bytes für erweiterte Power Meldung, wenn MX10(ec/Booster) die Absender sind:

|   Byte |                           |
|-------:|---------------------------|
|   3, 4 | Pin 1: Status             |
|   5, 6 | Pin 1: Spannung (in mV)   |
|   7, 8 | Pin 1: Strom (in mA)      |
|  9, 10 | Pin 2: Status             |
| 11, 12 | Pin 2: Spannung (in mV)   |
| 13, 14 | Pin 2: Strom (in mA)      |
| 15, 16 | 32V: Strom (in mA)        |
| 17, 18 | 12V: Strom (in mA)        |
| 19, 20 | Netzteil Spannung (in mV) |
| 21, 22 | Temperatur                |

Hinweis:

Eine PC-Software MUSS darauf vorbereitet sein, das mehr Datenbytes gesendet werden!!

Je nach zukünftigen Anforderungen wird das MX10 mehr Status Informationen senden.

####  Modul Tag List \[0x18.0x0C\]

<table class="zspec">
<colgroup>
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 4%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 10%" />
<col style="width: 11%" />
<col style="width: 25%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5…DB8</th>
<th style="text-align: center;">DB9..DB10</th>
<th style="text-align: center;">DB11…</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x18</td>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;">Opt</td>
<td style="text-align: center;">Dev</td>
<td style="text-align: center;">Tag</td>
<td style="text-align: center;">Flags</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x18</td>
<td style="text-align: center;">0x0C</td>
<td style="text-align: center;">0b1n</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">13..46</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td style="text-align: center;">Opt</td>
<td style="text-align: center;">Dev</td>
<td style="text-align: center;">Tag</td>
<td style="text-align: center;">Flags</td>
<td style="text-align: center;">Tag Info</td>
</tr>
</tbody>
</table>

Durch dieses Datagramm kann ein Gerät die verfügbaren Objects und Properties eines Gerätes abfragen.

Somit können ‚Fremd‘ Geräte ohne konkretes Wissen feststellen, was in einem ‚anderen‘ Gerät überhaupt einstellbar ist.

Kurzbeschreibung der notwendigen Vorgangsweise:

Gerät ‚A‘ möchte die möglichen Einstellwerte von Gerät ‚B‘ wissen:

1\.

Somit sendet Gerät ‚A‘ einen Request an Gerät ‚B‘ (Per NId angegeben) mit Aggregat ‚0x0000‘ und Item ‚0x0000‘, Next = ‚1‘.

Gerät ‚B‘ Antwortet daraufhin mit dem seinem ersten Aggregat und der ersten Eigenschaft dieses Aggregates.

Ebenso welche Einheit diese Eigenschaft hat.

2\.

Gerät ‚A‘ widerholt nun seine Abfragen mit dem zuletzt empfangenen Aggregat/Item, und erhält so die nächste Geräte Eigenschaft. Dies ist solange zu wiederholen, bis vom Gerät ‚B‘ die Antwort: Aggregat ‚0xFFFF‘ und Item ‚0xFFFF‘ kommt.

Option (Opt):

Wenn ‚0‘ so wird die Definition vom Angegebenen Tag zurückgeliefert. Ist der Tag unbekannt, so wird in den Datenbytes 3/4 0xFFFF zurückgegeben.

Wenn ‚1‘ so wird die Information vom nächsten Tag geliefert. Sollte es keine weiteren Tags mehr geben, so sind die Datenbyte 3 … 8 0xFF.

Device (Dev):

Wird für MX8 (=8) bzw. MX9 (=9) verwendet, da für diese Geräte das MX10 diese Funktionalität simuliert.

Tag Info:

| Byte   | Inhalt                                |
|--------|---------------------------------------|
| 9 ..10 | Tag Flags                             |
| 11..12 | Zulässiger Minimal Wert für Parameter |
| 13..14 | Zulässiger Maximal Wert für Parameter |
| 15..16 | Derzeit Frei                          |
| 17..20 | Einheit                               |
| 21..52 | Text                                  |
|        |                                       |
|        |                                       |

Die Einheit und Bezeichnung sind optional, das heißt sie werden nur gesendet, wenn im System entsprechende Texte vorhanden sind. Wenn ein Text vorhanden ist, so wird auch immer eine Einheit gesendet, diese könnte aber schlicht aus\
4 x 0x00 bestehen. Texte beginnen daher IMMER ab Byte 23.

Je nachdem ob ein Text vorhanden ist oder nicht, bekommt der PC daher entweder Datagramme mit 18 Bytes, oder maximal 48 Bytes.

### UDP Only: Network Group \[0x1A\]

#### Port Open CMD \[0x1A.0x06.b01\]

| <span style="color:#548DD4">Grp</span> | <span style="color:#548DD4">Cmd</span> | <span style="color:#548DD4">M</span> | <span style="color:#548DD4">ID</span> | <span style="color:#548DD4">DLC</span> | DB 1 … 4 | DB 5 .. 8 | DB 9 … |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| <span style="color:#548DD4">0x1A</span> | <span style="color:#548DD4">0x06</span> | <span style="color:#548DD4">0b01</span> |  | <span style="color:#548DD4">0, 8…</span> | <span style="color:#548DD4">Options</span> | <span style="color:#548DD4">App. Code</span> | App Name |

Mit diesem Datagramm kann ein Gerät die Ethernet Schnittstelle des MX10 ‚öffnen‘.

Als Antwort bekommt das Gerät ein ‚Ping‘ vom MX10.

Mit Länge ‚0‘ erfolgt ein simples ‚Open‘ der Schnittstelle, weitere Angaben sind nicht nötig.

Wenn Länge grösser 8, dann:

Enthalten die ersten 4 Byte Optionen

In den Bytes 5 … 8 folgt eine Anwendungs-Kennung (Eindeutige Programm Kennung)

Danach können bis zu 24 Zeichen als Anwendungs-Name gesendet werden.

Dieser Name wird in diversen Anzeigen am MX10 und MX32 verwendet.

Wird KEIN Name gesendet, so wird die 32 Bit Kennung angezeigt, wird auch diese nicht gesendet,

so wird schlicht ‚PC-Steuerung‘ angezeigt. Dies ist insbesondere bei größeren Anlagen mit mehreren

Stellwerken extrem Anwender Unfreundlich.

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 91%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><p>Options</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>Bit</p></td>
<td style="text-align: center;"><p>Inhalt</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>0</p></td>
<td style="text-align: center;"><p>Long Messages (Lange Nachrichten)</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>1</p></td>
<td style="text-align: center;"><p>Free</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>2..7</p></td>
<td style="text-align: center;"><p>Multi List</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>8</p></td>
<td style="text-align: center;"><p>Show Deleted Obj</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>9 ..20</p></td>
<td style="text-align: center;"><p>Free</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>21</p></td>
<td style="text-align: center;"><p>All Fx (Alle Fx Datagramme 1:1 an PC)</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>22</p></td>
<td style="text-align: center;"><p>Long GUI (Use Long GUI Datagramms)</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>23</p></td>
<td style="text-align: center;"><p>Connection Lost 🡺 Stop all Loco</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>24</p></td>
<td style="text-align: center;"><p>Debug Output</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>25..27</p></td>
<td style="text-align: center;"><p>Free</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>28..31</p></td>
<td style="text-align: center;"><p>Version (Open Ack Version)</p></td>
</tr>
</tbody>
</table>

####  Port Open ACK \[0x1A.0x06.b11\]

| <span style="color:#548DD4">Grp</span> | <span style="color:#548DD4">Cmd</span> | <span style="color:#548DD4">M</span> | <span style="color:#548DD4">ID</span> | <span style="color:#548DD4">DLC</span> | DB 1 … 4 | DB 5 .. 8 | DB 9 … |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| <span style="color:#548DD4">0x1A</span> | <span style="color:#548DD4">0x06</span> | <span style="color:#548DD4">0b11</span> |  | <span style="color:#548DD4">0, 8…</span> | <span style="color:#548DD4">Options</span> | <span style="color:#548DD4">App. Code</span> | System Info |

System Antwort (Ack) auf Open Command

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 91%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><p>System Info</p></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><p>Byte</p></td>
<td style="text-align: center;"><p>Inhalt</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>1..4</p></td>
<td style="text-align: center;"><p>Options, Entspricht Open Cmd Options. Flags können ‚0‘ gesetzt sein, wenn das MX10 die Option nicht unterstützt.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>5..8</p></td>
<td style="text-align: center;"><p>AppCode</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>9..12</p></td>
<td style="text-align: center;"><p>System Ip</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>13…14</p></td>
<td style="text-align: center;"><p>MX10 NetWork Id (SysNId)</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>15…18</p></td>
<td style="text-align: center;"><p>MX10 Unique Id (SysUId)</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>19…50</p></td>
<td style="text-align: center;"><p>System Name, Max. 31 Zeichen, unbenutzte Bytes mit 0x00 auffüllen.</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>51…54</p></td>
<td style="text-align: center;"><p>System Tick</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>55…58</p></td>
<td style="text-align: center;"><p>Hardware Build</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>59…62</p></td>
<td style="text-align: center;"><p>Software Build</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>63…66</p></td>
<td style="text-align: center;"><p>Software Date</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>67…70</p></td>
<td style="text-align: center;"><p>Software Time</p></td>
</tr>
<tr>
<td style="text-align: right;"><p>71…74</p></td>
<td style="text-align: center;"><p>MiWi Build</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Hinweis!!

Je nach Sinnhaftigkeit werden noch weitere System Infos ergänzt

####  Sys Statistik \[0x1A.0x08\]

<table class="zspec" style="width:86%;">
<colgroup>
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 4%" />
<col style="width: 6%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 5%" />
<col style="width: 32%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5 … DB[n]</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x1A</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">8</td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td colspan="2" style="text-align: center;">Statistk</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x1A</td>
<td style="text-align: center;">0x08</td>
<td style="text-align: center;">0b1n</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td colspan="2" style="text-align: center;">Ziel-NID</td>
<td colspan="2" style="text-align: center;">Statistk</td>
<td style="text-align: center;">Statistik Daten</td>
</tr>
</tbody>
</table>

### Z\[imo\]P\[rogrammable\]S\[cript\] \[0x1C\], PC Commands

Nachdem gerade Script Datagramme von langen Nachrichten profitieren, gibt es per Ethernet / UDP Schnittstelle eben auch lange Script Datagramme.

#### ZPS Modify \[0x1C.0x02\], Request

<table class="zspec" style="width:100%;">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 5%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;">Grp</th>
<th style="text-align: center;">Cmd</th>
<th style="text-align: center;">M</th>
<th style="text-align: center;">ID</th>
<th style="text-align: center;">DLC</th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x1C</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">4</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td colspan="2" style="text-align: center;">Cmd</td>
<td colspan="2" style="text-align: center;">Key 1</td>
<td colspan="2" style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">0x1C</td>
<td style="text-align: center;">0x02</td>
<td style="text-align: center;">0b00</td>
<td style="text-align: center;"></td>
<td style="text-align: center;">6</td>
<td colspan="2" style="text-align: center;">ObjNId</td>
<td colspan="2" style="text-align: center;">Cmd</td>
<td colspan="2" style="text-align: center;">Key 1</td>
<td colspan="2" style="text-align: center;">Key 2</td>
</tr>
</tbody>
</table>

Um die Header Info für ein Script abzufragen gibt es zwei Formen, entweder mit einem eindeutigen Kriterium (NId, Num) oder durch zwei Kriterien (Start/Ziel Taste).

Welche der beiden Formen gilt, entscheidet ‚Cmd‘.

#### ZPS Modify \[0x1C.0x02\], Cmd/Ack

| Grp  | Cmd  |  M   | ID  | DLC  | DB 1, 2 | DB 3, 4 |       DB 5 …..        |
|:----:|:----:|:----:|:---:|:----:|:-------:|:-------:|:---------------------:|
| 0x1C | 0x02 | 0b10 |     | 12.. | ObjNId  |   Cmd   | Siehe Command Tabelle |
| 0x1C | 0x02 | 0b11 |     | 12.. | ObjNId  |   Cmd   | Siehe Command Tabelle |

##### ZPS Modify Commands

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 16%" />
<col style="width: 8%" />
<col style="width: 66%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>CMD</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
<th style="text-align: center;"><strong>Bytes</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;">0x0000</td>
<td>Abfrage per NId</td>
<td style="text-align: right;">3, 4</td>
<td>Script NId</td>
</tr>
<tr>
<td style="text-align: center;">0x0001</td>
<td>Abfrage per Num</td>
<td style="text-align: right;">3, 4</td>
<td>Script Nummer</td>
</tr>
<tr>
<td rowspan="2" style="text-align: center;">0x0002</td>
<td rowspan="2">Abfrage per Start/Ziel Taste</td>
<td style="text-align: right;">3, 4</td>
<td>Start Taste</td>
</tr>
<tr>
<td style="text-align: right;">5, 6</td>
<td>Ziel Taste</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: center;">0x0010</td>
<td>Clear per NId</td>
<td style="text-align: right;">3, 4</td>
<td>Script NId<br />
Das angegebene Script wird gelöscht</td>
</tr>
<tr>
<td rowspan="8" style="text-align: center;">0x0020</td>
<td rowspan="8">Modify Script per NId</td>
<td style="text-align: right;">3, 4</td>
<td>Script NId</td>
</tr>
<tr>
<td style="text-align: right;">5, 6</td>
<td>Script Num</td>
</tr>
<tr>
<td style="text-align: right;">7, 8</td>
<td>Start Taste</td>
</tr>
<tr>
<td style="text-align: right;">9, 10</td>
<td>Ziel Taste</td>
</tr>
<tr>
<td style="text-align: right;">11, 12</td>
<td>Virtuelle Fahrzeug/Zubehör Adresse</td>
</tr>
<tr>
<td style="text-align: right;">13, 14</td>
<td>Virtuelle Fahrzeug Funktion/Ausgang</td>
</tr>
<tr>
<td style="text-align: right;">15, 16</td>
<td>Options (actual free)</td>
</tr>
<tr>
<td style="text-align: right;">17, ff</td>
<td>Bezeichnung für Script (Max. 24 Zeichen)</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

Abfragen werden immer per ACK mit einheitlicher Datenfolge beantwortet (NId, Num, Start, Ziel, …).

Alle nicht vorhandenen Felder haben den Wert 0xFFFF.

Bei einem Command entscheidet die Script NId ob eine Neuanlage erfolgen muss, oder eine Änderung zu machen ist.

Schlicht aufgrund der Tatsache das die jeweils angegebene Script-NId schon verwendet ist oder nicht.

Jedes Script kann einen Namen von bis zu 24 Zeichen haben.

### <span style="color:#FFFFFF"> ****</span>System Debug \[0x2F\]

#### System Debug Text

| Grp  | Cmd  |  M   | ID  | DLC |    DB1…4     |  DB5…8  |  DB5 …. n  |
|:----:|:----:|:----:|:---:|:---:|:------------:|:-------:|:----------:|
| 0x2F | 0x01 | 0b01 |     | 8.. | System Ticks | Sys UId | Debug Text |

Sofern aktiviert, sendet das MX10 alle internen Debug Meldungen mit diesem Event an die Ethernet Clients.

Die ‚System Ticks‘ sind die internen Millisekunden seit Power On. Diese können zur Synchronisierung der Nachrichten dienen. Bytes 5 bis 8 enthalten die System UId. Aber Byte 5 bis zur im DLC angegebenen Länge befindet sich der Text.

Eine Anwendung sollte diese Nachrichten in einem eignen File speichern, oder, sofern vorhanden, im eigenen

Log eintragen. Dadurch kann man die internen Aktionen vom MX10 mit der jeweiligen Anwendung abgleichen.

## Funktionelle Eigenschaften

### Ablauf Fahrzeug ‚aktivieren‘

Mit dem im Folgenden beschriebenen Ablauf aktiviert ein Fahrpult bzw. sonstiges Steuergerät (z.B.: Computer) ein Fahrzeug, um dieses zu steuern.

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 91%" />
</colgroup>
<thead>
<tr>
<th style="text-align: right;">Schritt</th>
<th></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">1</td>
<td>Abfrage des Fahrzeug Status</td>
</tr>
<tr>
<td style="text-align: right;">2</td>
<td>Antwort abwarten, max. 500ms.<br />
Kommt in dieser Zeit keine Antwort, so kann das MX10 das gewünschte Fahrzeug nicht aktivieren. Ein Steuern des Fahrzeuges ist somit unmöglich.</td>
</tr>
<tr>
<td style="text-align: right;">3</td>
<td>Abfrage des Fahrzeug Modes.</td>
</tr>
<tr>
<td style="text-align: right;">4</td>
<td>Antwort abwarten, max. 500ms.<br />
Normalerweise kommt die Antwort in weniger als 10ms. Sollte die Antwort nicht innerhalb von 500ms kommen, so liegt ein Fehler vor.</td>
</tr>
<tr>
<td style="text-align: right;">5a</td>
<td>Ab hier kann das Fahrzeug in vollem Umfang gesteuert werden.<br />
Sämtliche Fahr, Schalt und POM Befehle können genutzt werden.</td>
</tr>
<tr>
<td style="text-align: right;">5b</td>
<td>Ebenso können ab hier alle ‚Daten‘ des Fahrzeuges verändert werden. Damit sind in erster Linie die GUI Daten gemeint (Name, Bild, Fx-Icons, …)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

### Ablauf ZIMO Aufgleissuche (ex Bestandssuche)

Die Aufgleissuche dient dem manuellen Finden von Fahrzeugen (genauer Fahrzeug Adressen).

Dazu ist wie folgt vorzugehen:

1.  Das Fahrzeug (Dekoder) vom Gleis nehmen (Stromlos machen)

2.  Nach dem Aufgleisen des Fahrzeuges den Suchbefehl senden (Siehe 0x06.0x10)

3.  Das System meldet nun den Such Fortschritt und die jeweils gefunden Adressen

4.  Die Suche kann entweder per Command abgebrochen werden, oder terminiert selbstständig nach 60 Sekunden.

Jeder gefundene Decoder meldet die Anzahl der Sekunden, welche zwischen dem Aufgleisen und dem 1. Empfangenen Suchbefehle vergangen sind. Diese Zeit dient einer groben Zuordnung welches Fahrzeug (Dekoder) dies sein könnte.

Hinweise:

1)  Die Suche kann auch genutzt werden um mehrere Fahrzeuge zu finden, jedoch gibt es Probleme, wenn sich mehr als 8 Dekoder melden sollen (RailCom Kollision)

2)  Es können sich auch Dekoder melden, welche NICHT offensichtlich aufgegleist wurden, da ja ein schlechter Rad-Schienen Kontakt durchaus dazu führen kann, das ein Dekoder dies fälschlicherweise als Aufgleisung interpretiert.

### Ablauf MX8, MX9

Das MX10 verwaltet für diese Module eigene Objekte. Grundsätzlich werden Abfragen von diesem Objekt-speicher beantwortet bzw. Befehle in diesen Objektspeicher eingetragen.

Jedes dieser Objekte bildet gleichzeitig eine autonom laufende Task-Engine. Diese sendet bei Daten- bzw. Zustandsänderungen (durch Befehle) die passenden Befehle an die Module (MX8/MX9). Umgekehrt werden alle Informationen von diesen Modulen ebenfalls im jeweiligen Objektspeicher eingetragen und danach an den PC weitergeleitet.

Diese Logik hat sowohl Vorteile als auch Nachteile:

Vorteile:

- Im laufenden Betrieb kann die volle Bandbreite des PC Interfaces genutzt werden.

- Die fortlaufende Überwachung der Module wird vom MX10 übernommen.

- Einheitliche Kommandologik, egal ob es sich um ein MX8, MX9 oder später StEin handelt.

Nachteile:

- Unmittelbar nach dem Hochfahren des MX10 sind alle Daten ‚invalid‘

### Ablauf StEin

<span style="color:#FF0000">Der im folgenden beschriebene Ablauf soll die Startsequenz des StEin Modules darstellen.</span>

| <span style="color:#FF0000">Schritt</span> |     |
|-------------------------------------------:|-----|
|                                            |     |
|                                            |     |
|                                            |     |
|                                            |     |
|                                            |     |
|                                            |     |
|                                            |     |

<span style="color:#FF0000">Hinweis:\
Die Doku ist noch nachzutragen.</span>

## Object Control / StEin:

Mit dem ZIMO StEin Modul wird eine neue objektorientierte Steuerlogik eingeführt.

### Was ist ein Objekt

Objekte stellen die diversen steuerbaren Elemente einer Modellbahn Anlage dar.

Dies können Weichen, Signale, Bahnübergänge, aber auch simple Straßenbeleuchtungen oder andere einfache Anwendungen sein.

Jedes Objekt hat dabei eine systemweit eindeutige Kennung, welcher eine ‚Kurznummer‘ und ein Name zugeordnet werden kann. Die systemweite eindeutige Kennung wird automatisch vergeben.

Die ‚Kurznummern‘ dürfen dabei im Bereich 1 … 65535 liegen. Die Kurznummer ‚0‘ ist für Broadcasts reserviert (z.B.: Status-/Existenzabfrage an ALLE).

Die Objekte werden nach Objektarten gruppiert, momentan sind folgende Objektarten vorgesehen:

- Gleisabschnitte

- Weichen

- Signale

- Lampen/Beleuchtungen

- …..

Diese Liste ist unvollständig und wird je nach Bedarf erweitert.

Die oben genannten Kurznummern müssen je Objektart eindeutig sein, die gleiche Kurznummer darf jedoch in unterschiedlichen Objektarten mehrfach genutzt werden.

Beispiel:

Eine Weiche mit Nummer ‚1‘ und ein Signal mit Nummer ‚1‘ ist ZULÄSSIG.

Zwei Gleisabschnitte mit Nummer ‚5‘ hingegen NICHT.

Objekte können auch ‚Slave‘-Objekte enthalten, so kann z:b: ein Gleisabschnitt die jeweiligen Signale als

‚Slave‘ Objekte ansteuern. Oder eine Weiche kann das jeweilige Signal entsprechen stellen (z.B.: Gerade = Volle Fahrt, Abzweig = Langsamfahrt). Natürlich könnte ein Signal so auch direkten Einfluss auf die HLU Information nehmen. Bei ‚grün‘ kann der Abschnitt so automatisch auf ‚Fahrt‘ gestellt werden, bei ‚rot‘ auf Halt.

## Tabellen:

### Modul Type Kennung

Gilt für Ping und Modul Info.

| **Kennung** | **Gerät**                |
|:-----------:|--------------------------|
|   0x01nn    | MX10                     |
|   0x02nn    | Z21                      |
|   0x0205    | Roco Booster 10806       |
|   0x0206    | Roco Booster 10807       |
|   0x90nn    | StEin                    |
|   0x92nn    | RoCo Besetztmelder 10808 |
|             |                          |
|             |                          |

Das zweite Byte der Kennung (‚nn‘) kann zur Unterscheidung von unterschiedlichen Hardware Versionen verwendet werden.

### Pin Zuordnungstabelle

| **Gerät** | **Pin** | **Beschreibung**  |
|:---------:|--------:|-------------------|
|   MX10    |       0 | Schiene 1         |
|   MX10    |       1 | Schiene 2         |
|   MX10    |       3 | Booster Ausgang   |
|   MX10    |     254 | Netzteil          |
|   MX10    |     255 | Alle Schienen AUS |
|           |         |                   |

### System Mode

| **Gerät** |  **Status** | **Beschreibung** |
|:---------:|------------:|------------------|
|   MX10    | 0b0000,0000 | Normalbetrieb    |
|   MX10    | 0b0000,0001 | Sammelstopp      |
|   MX10    | 0b0000,0010 | Service Prog.    |
|   MX10    | 0b0000,0100 | Decoder-Update   |
|           |             |                  |
|   MX10    | 0b0001,0000 | Konstant Strom   |
|   MX10    | 0b0010,0000 | Ausgeschalten    |
|   MX10    | 0b0100,0000 | Unterspannung    |
|   MX10    | 0b1000,0000 | Überstrom        |
|           |             |                  |

###  Fehler Codes

#### MX10: Pin Nummern und Error Codes

|         **Pin** | **Verwendung**                       |
|----------------:|--------------------------------------|
|          0x0000 | Broadcast (Alle Pins)                |
|  0x0001, 0x0002 | Schiene 1, 2                         |
|          0x0003 | Booster                              |
|          0x0004 | Sniffer                              |
| 0x0010 … 0x0017 | ABA Inputs (analog)                  |
| 0x0020 … 0x0025 | ABA Outputs                          |
|                 |                                      |
|  0x0100, 0x0101 | CAN Buchse 1, 2 (1=ZIMO, 2=eXtended) |
|  0x0102, 0x0103 | X-PressNet 1, 2                      |
|                 |                                      |

<table class="zspec">
<colgroup>
<col style="width: 19%" />
<col style="width: 80%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Error Code</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x0000</td>
<td>Kein Fehler, Normalbetrieb</td>
</tr>
<tr>
<td style="text-align: right;">0x0100</td>
<td>CAN Buffer ‚Überlauf‘.<br />
Meldung wird bei ca. 75% Auslastung gesendet, ab hier sollte eine PC Software<br />
keine weiteren Befehle senden.<br />
Ausnahme sind alle System Internen Befehle (Stopp, Schiene AUS, …)</td>
</tr>
<tr>
<td style="text-align: right;">0x0101</td>
<td><span style="color:#FF0000"><strong>CAN Controller ‚Reset‘.<br />
Dieser Fehler kommt NUR bei Nutzung der MX8 Module zum Tragen!!<br />
Wenn der PC diese Fehlermeldung erhält, so MUSS er bis zur Quittierung<br />
(Error Code 0x0000) warten. Außerdem muss er dann selber für den richtigen<br />
Status der MX8 Module Sorge tragen.<br />
Hinweis:<br />
Bei Verwendung von MX8 bitte entsprechendes Kapitel lesen.</strong></span></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

<span style="color:#243F60">\
</span><span style="color:#FF0000">Hinweis: Die Fehlercodes und deren Bedeutung sind derzeit noch nicht definiert.</span>

####  StEin: Pin Nummern und Error Codes

|         **Pin** | **Verwendung**        |
|----------------:|-----------------------|
|          0x0000 | Modul Global          |
|          0x0001 | Kommunikation         |
| 0x0100 … 0x0107 | Gleisabschnitte       |
| 0x1000 … 0x1007 | Leistungsaus/Eingänge |
| 0x2000 … 0x200F | Digitalaus/Eingänge   |
|                 |                       |
|                 |                       |

<table class="zspec">
<colgroup>
<col style="width: 19%" />
<col style="width: 80%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Error Code</strong></th>
<th style="text-align: center;"><strong>Verwendung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td colspan="2" style="text-align: center;"><strong>Modul Global (Type=0x0001)</strong></td>
</tr>
<tr>
<td style="text-align: right;">0x0001</td>
<td style="text-align: center;">Bad Parameter (z.B.: Gleisabschnitt 0x0122)</td>
</tr>
<tr>
<td style="text-align: right;">0x0002</td>
<td style="text-align: center;">Keine Gleis Spannungsversorgung</td>
</tr>
<tr>
<td style="text-align: right;">0x0003</td>
<td style="text-align: center;">Keine Zubehör Spannungsversorgung</td>
</tr>
<tr>
<td style="text-align: right;">0x0004</td>
<td style="text-align: center;">Kein DCC (Schienen) Signal</td>
</tr>
<tr>
<td style="text-align: right;">0x0005</td>
<td style="text-align: center;">Keine CAN Spannung</td>
</tr>
<tr>
<td style="text-align: right;">0x0006</td>
<td style="text-align: center;">Keine +20V</td>
</tr>
<tr>
<td style="text-align: right;">0x0007</td>
<td style="text-align: center;">Keine +5V</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;">0xFFFF</td>
<td style="text-align: center;">Derzeit nicht implementiert (Gilt Global, für alle Abschnitte, Ein- und Ausgänge)</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><strong>Kommunikation (Type=0x0002)</strong></td>
</tr>
<tr>
<td style="text-align: right;">0x0001</td>
<td style="text-align: center;">Bad Parameter</td>
</tr>
<tr>
<td style="text-align: right;">0x0002</td>
<td style="text-align: center;">Befehl nicht ausführbar: Abschnittsabfrage ohne Gleisspannung</td>
</tr>
<tr>
<td style="text-align: right;">0x0003</td>
<td style="text-align: center;">Befehl nicht ausführbar: RailCom Abfrage ohne RailCom Lücke</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><strong>Gleisabschnitt</strong></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td colspan="2" style="text-align: center;"><strong>Leistungs Ein-/Ausgänge (Type=0x1000 … 0x1008)</strong></td>
</tr>
<tr>
<td style="text-align: right;">0x0001</td>
<td style="text-align: center;">Bad Parameter (z.B.: Ausgang 0x1037)</td>
</tr>
<tr>
<td style="text-align: right;">0x0005</td>
<td style="text-align: center;">Befehl nicht ausführbar: Keine +20V vorhanden</td>
</tr>
<tr>
<td style="text-align: right;">0x0006</td>
<td style="text-align: center;">Befehl nicht ausführbar: Keine +5V vorhanden</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

### Feedback Data Types:

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 91%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Type</strong></th>
<th style="text-align: center;"></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x00</td>
<td>Keine Daten, bzw. allgemeine Abfrage</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x01</td>
<td><p>Adresse, In erster Linie für MX9 AZN Adressen Erkennung.</p>
<p>Sollte aber auch von RailCom Detektoren bei eindeutig erkannter Adresse verwendet werden.</p></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x10</td>
<td>BiDi Channel 1, Datagramm 0x00</td>
</tr>
<tr>
<td style="text-align: right;">0x11</td>
<td>BiDi Channel 1, Datagramm 0x01</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">0x20</td>
<td>BiDi Channel 2, Datagramm 0x00</td>
</tr>
<tr>
<td style="text-align: right;">0x21</td>
<td>BiDi Channel 2, Datagramm 0x01</td>
</tr>
<tr>
<td style="text-align: right;">0x22</td>
<td>BiDi Channel 2, Datagramm 0x02</td>
</tr>
<tr>
<td style="text-align: right;">0x23</td>
<td>BiDi Channel 2, Datagramm 0x03</td>
</tr>
<tr>
<td style="text-align: right;">0x24</td>
<td>BiDi Channel 2, Datagramm 0x04</td>
</tr>
<tr>
<td style="text-align: right;">0x25</td>
<td>BiDi Channel 2, Datagramm 0x05</td>
</tr>
<tr>
<td style="text-align: right;">0x26</td>
<td>BiDi Channel 2, Datagramm 0x06</td>
</tr>
<tr>
<td style="text-align: right;">0x27</td>
<td>BiDi Channel 2, Datagramm 0x07</td>
</tr>
<tr>
<td style="text-align: right;">0x28</td>
<td>BiDi Channel 2, Datagramm 0x08</td>
</tr>
<tr>
<td style="text-align: right;">0x29</td>
<td>BiDi Channel 2, Datagramm 0x09</td>
</tr>
<tr>
<td style="text-align: right;">0x2A</td>
<td>BiDi Channel 2, Datagramm 0x0A</td>
</tr>
<tr>
<td style="text-align: right;">0x2B</td>
<td>BiDi Channel 2, Datagramm 0x0B</td>
</tr>
<tr>
<td style="text-align: right;">0x2C</td>
<td>BiDi Channel 2, Datagramm 0x0C</td>
</tr>
<tr>
<td style="text-align: right;">0x2D</td>
<td>BiDi Channel 2, Datagramm 0x0D</td>
</tr>
<tr>
<td style="text-align: right;">0x2E</td>
<td>BiDi Channel 2, Datagramm 0x0E</td>
</tr>
<tr>
<td style="text-align: right;">0x2F</td>
<td>BiDi Channel 2, Datagramm 0x0F</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
</tbody>
</table>

## Anhang:

### System Status Flags

Status Zuordnungstabelle:

| **Gerät** |      **Status** | **Beschreibung**    |
|-----------|----------------:|---------------------|
| MX10      |            0x00 | ‚Normalbetrieb‘     |
| MX10      | 0x80 (10000000) | Unterspannung       |
| MX10      | 0x40 (01000000) | Überstrom           |
| MX10      | 0x20 (00100000) | Strom ‚AUS‘         |
| MX10      | 0x08 (00010000) | Sammelstop          |
| MX10      | 0x04 (00001000) | Prog./Update Mode   |
| MX10      | 0x02 (00000010) | RailCom ‚vorhanden‘ |
| MX10      | 0x01 (00000001) | ZACK ‚vorhanden‘    |

### Fahrzeug Status Flags

In diversen Fahrzeug Befehlen werden auch die Status Flags für das jeweilige Fahrzeug gesendet. Diese Flags sind in zwei Gruppen eingeteilt.

Die oberen 6 Bit sind auch in den Geschwindigkeitsbefehlen und Meldungen enthalten, die unteren 10Bit werden je nach Befehl entweder für die Geschwindigkeit oder für ergänzende Informationen genutzt.

| **Bit** | **Speed Command** | **Info Command** |
|---:|----|----|
| 0 |  | Fahrzeug unbekannt, Zentrale hat keine Daten für dieses Fahrzeug |
| 1 |  | Name ‘vorhanden’ |
| 2 |  | Image ‘vorhanden’ |
| 3 |  |  |
| 4 |  |  |
| 5 |  |  |
| 6 |  |  |
| 7 |  |  |
| 8 |  | RailCom |
| 9 |  | ZACK |
| 10 | Soll Richtung | Soll Richtung |
| 11 | Ist Richtung | Ist Richtung |
| 12 |  |  |
| 13 | Rangier Mode | Rangier Mode |
| 14 | Manual Mode | Manual Mode |
| 15 | Fahrzeug befindet sich derzeit in Notstopp | Fahrzeug befindet sich derzeit in Notstopp |

<span style="color:#FF0000">Noch ergänzen:</span>

<span style="color:#FF0000">Was bedeutet in diesem Zusammenhang Info Command?</span>

### POM 16-Bit Write (CV’s 17/18, 31/32)

<span style="color:#2E74B5">Ab der MX10 Version 1.30.0864 ist der DCC Befehl für 16 Bit Write Operation implementiert.</span>

<span style="color:#2E74B5">Aktuell können mit diesem Befehl die Doppel CV’s‘ 17/19 (lange Adresse) und 31/32 (Page Index) geschrieben werden</span>

<span style="color:#2E74B5">(Siehe UDP 0x16.0x0D).</span>

<span style="color:#2E74B5">Dabei ist folgendes zu beachten:</span>

<span style="color:#2E74B5">Sobald der Page Index geändert ist, enthalten die CV’s 256 bis 511 die Werte der jeweiligen CV Page.</span>

<span style="color:#2E74B5">Es wird dringend geraten den Page Index nach Verwendung durch einen Write mit Wert ‚0‘ wieder auf die normale NMRA/VHDM Page zurückzustellen um irrtümliches verstellen von CV’s zu verhindern.</span>

<span style="color:#2E74B5">**HINWEIS!!!:**</span>

<span style="color:#2E74B5">**Noch besser ist natürlich die Verwendung des X-Pom Befehls zum lesen und schreiben von Paged (Indexd) CV’s.**</span>

<span style="color:#EE0000">**ACHTUNG!! Adressänderung (CV 17/18):**</span>

<span style="color:#2E74B5">Leider ist die Norm für eine Adressänderung mit diesem Befehl Auslegungssache.</span>

<span style="color:#2E74B5">Somit gibt es folgende Fälle:</span>

1.  <span style="color:#2E74B5">Decoder hat aktuell eine kurze Adresse welche auf eine andere Kurze Adresse geändert werden soll.\
    Dies erfolgt am besten durch einen normalen 8-Bit Pom auf CV \#1.</span>

2.  <span style="color:#2E74B5">Der Decoder hat aktuelle eine kurze Adresse und soll eine lange Adresse bekommen.</span>

> <span style="color:#2E74B5">Dazu ist es am besten die lange Adresse per 16-Bit Write in CV \#17/#18 einzutragen.\
> ein ‚Idealer‘ Decoder wird in diesem Falle das notwendige CV \#29 Bit selbständig anpassen.\
> Sollte der Decoder jedoch nicht auf diese neue Adresse reagieren, so muss das Bit in CV \#29\
> anschließend per Pom auf der BISHERIGEN!! Adresse geändert werden.</span>

3.  <span style="color:#2E74B5">Decoder hat aktuelle eine lange Adresse und soll eine kurze Adresse bekommen.\
    Auch hier ist es am sichersten zuerst die gewünschte kurze Adresse in CV \#1 zu schreiben und danach\
    die CV \#29 auf kurze Adresse umzustellen.</span>

4.  <span style="color:#2E74B5">Decoder hat aktuell eine lange Adresse und soll eine andere lange Adresse bekommen.\
    In dem Falle kann dies durch den 16 Bit Write Befehl durchgeführt werden.</span>

### Epochen

Fahrzeuge sind gemäß des Datums Ihres ersten Streckendienstes in Epochen eingeteilt.

In Europa gelten typischerweise die Epochen der Deutschen Eisenbahn. England verfügt über eine eigenen Einteilung.

| Epoche | Jahr | Schwerpunkt Loks | Ökonomie |
|----|----|----|----|
| Epoche I | 1835 bis 1920 | Der Beginn der Bahnfahrt und die Entwicklung der ersten Dampflokomotiven. | Regionale Initiativen bis zur Industrialisierung |
| Epoche II | 1920 bis 1950 | Dampf hat die Vorherrschaft, die ersten elektrischen Lokomotiven werden gebaut, aber sie sind noch nicht im allgemeinen Gebrauch. | Große Bahngesellschaften entstehen und die regionalen Initiativen verlieren sich in ihnen. |
| Epoche III | 1950 bis 1970 | Dampfantrieb verschwindet langsam, E-Loks und Dieselloks sind im Vormarsch. | Wiederaufbau nach dem zweiten Weltkrieg und neue Möglichkeiten durch Entwicklung |
| Epoche IV | 1970 bis 1990 | Dampf ist komplett verschwunden, primär sind elektrisch- und dieselbetriebene Loks im Einsatz. | Internationaler Verkehr nimmt zu |
| Epoche V | 1990 bis 2007 | Hochgeschwindigkeitszüge sind im Kommen, Mehrfarbigkeit nimmt deutlich zu. | Globalisierung heißt das Zauberwort |
| Epoche VI | ab 2007 | Private Unternehmen in einem internationalen Wettbewerb. | Private Transportunternehmen |

Zusätzlich zu diesen Hauptepochen gibt es auch noch ‚Sub-Epochen‘, welche mit Kleinbuchstaben nach der Hauptepoche gekennzeichnet sind.

### Spezielle NID‘s

| **NID Min.** | **NID Max** | **Anzahl** |                   |
|-------------:|------------:|-----------:|-------------------|
|       0x7000 |      0x7000 |          1 | Namen für Gruppen |
|       0x7100 |      0x71FF |        256 | Herstellernamen   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |
|              |             |            |                   |

### Eingetragene Markenzeichen

mfx® Gebr. Märklin & Cie. GmbH

Motorola® Motorola Inc., Tempe-Phoenix, USA

ZIMO ZIMO Elektronik GmbH

HLU ZIMO Elektronik GmbH

DCC NMRA

RailCom® Lenz Elektronik GmbH

LocoNet Digitrax Inc.

Android Google Inc.

iPad, iPhone Apple Inc.

iOS Apple Inc.

App Store Apple Inc.

Google Play Google Inc.

### Haftungsausschluss

Information von der Firma ZIMO Elektronik GmbH:

Die Firma ZIMO Elektronik GmbH erklärt ausdrücklich, in keinem Fall für den Inhalt in diesem Dokument

oder für in diesem Dokument angegebene weiterführende Informationen rechtlich haftbar zu sein.

Die Rechtsverantwortung liegt ausschließlich beim Verwender der angegebenen Daten oder beim

Herausgeber der jeweiligen weiterführenden Information.

Für sämtliche Schäden die durch die Verwendung der angegebenen Informationen oder durch die Nicht-

Verwendung der angegebenen Informationen entstehen übernimmt ZIMO Elektronik GmbH ausdrücklich keinerlei Haftung.

Die Firma ZIMO Elektronik GmbH übernimmt keinerlei Gewähr für die Aktualität, Korrektheit, Vollständigkeit oder Qualität der bereitgestellten Informationen.

Haftungsansprüche, welche sich auf Schäden materieller, immaterieller oder ideeller Art beziehen, die

durch die Nutzung oder Nichtnutzung der dargebotenen Informationen verursacht wurden, sind

grundsätzlich ausgeschlossen.

Die Firma ZIMO Elektronik GmbH behält es sich vor, die bereit gestellten Informationen ohne gesonderte Ankündigung zu verändern, zu ergänzen oder zu löschen.

Alle innerhalb des Dokuments genannten und gegebenenfalls durch Dritte geschützten Marken- und

Warenzeichen unterliegen uneingeschränkt den Bestimmungen des jeweils gültigen Kennzeichenrechts

und den Besitzrechten der jeweiligen eingetragenen Eigentümer.

Sollten Teile oder einzelne Formulierungen des Haftungsausschlusses der geltenden Rechtslage nicht,

nicht mehr oder nicht vollständig entsprechen, bleiben die übrigen Teile des Haftungsausschlusses in

ihrem Inhalt und ihrer Gültigkeit davon unberührt.

### Konfigurationsparameter Allgemein

Die folgenden Parameter sollten von jedem Modul implementiert werden.

### Konfigurationsparameter für StEin

Die folgende Liste enthält die Konfigurationsparameter für das StEin Modul.

Die angegeben Werte dienen als Parameter für die Config Modul Value Datagramme.

#### Einstellungen für ges. Modul

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 10%" />
<col style="width: 52%" />
<col style="width: 15%" />
<col style="width: 12%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Object</strong></th>
<th style="text-align: center;"><strong>Item</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Min.</strong></th>
<th style="text-align: center;"><strong>Max.</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x1000</td>
<td style="text-align: right;">0x0000</td>
<td>Stein Modulnummer</td>
<td style="text-align: right;">1</td>
<td style="text-align: right;">255</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0001</td>
<td>Hardware Limit: Minimal Strom [mA]</td>
<td colspan="2" style="text-align: right;">Read Only, typ. 1mA</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0002</td>
<td>Hardware Limit: Maximal ‚P‘ Strom [mA]</td>
<td colspan="2" style="text-align: right;">Read Only, typ. 8.000mA</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0003</td>
<td>Hardware Limit: Maximal ‚N‘ Strom [mA]</td>
<td colspan="2" style="text-align: right;">Read Only, typ. 10.000mA</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0004</td>
<td>Stromquelle für Gleise (MX10 Ausgang 1/2, Netzteil, …)</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0005</td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

#### Einstellungen für Sektionen

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 10%" />
<col style="width: 53%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Object</strong></th>
<th style="text-align: center;"><strong>Item</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Min.</strong></th>
<th style="text-align: center;"><strong>Max.</strong></th>
<th style="text-align: center;"><strong>Def.</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td rowspan="21" style="text-align: right;"><p>0x1001</p>
<p>….</p>
<p>0x1008</p></td>
<td style="text-align: right;">0x0020</td>
<td>Globale Abschnittnummer (1 … 8)</td>
<td style="text-align: right;">1</td>
<td style="text-align: right;">255</td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0021</td>
<td>Betriebsform / work type</td>
<td style="text-align: right;">0</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0022</td>
<td><p>Abschnitt Art / Section Type:</p>
<p>Bit 0: Besetzmeldung</p>
<p>Bit 1: HLU</p>
<p>Bit 2: ZACK</p>
<p>Bit 3: RailCom Chn1</p>
<p>Bit 4: RailCom Chn2</p>
<p>Bit 8: Kehrschleife</p></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0024</td>
<td>HLU-Einstellung / speed setting</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0025</td>
<td>HLU Funktions Bits (F0 … F15)</td>
<td style="text-align: right;">0</td>
<td style="text-align: right;">255</td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0026</td>
<td>HLU Funktions Bits (F16 … F28)</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0030</td>
<td>Stromlimit nieder in mA</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">3000</td>
</tr>
<tr>
<td style="text-align: right;">0x0031</td>
<td>Stromlimit nieder: Zeitdauer [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">500</td>
</tr>
<tr>
<td style="text-align: right;">0x0032</td>
<td>Stromlimit nieder: Wiedereinschaltung [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">500</td>
</tr>
<tr>
<td style="text-align: right;">0x0033</td>
<td>Stromlimit nieder: Anzahl Wiederholungen</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0034</td>
<td>Stromlimit hoch in mA</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">5000</td>
</tr>
<tr>
<td style="text-align: right;">0x0035</td>
<td>Stromlimit hoch: Zeitdauer [ms]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">500</td>
</tr>
<tr>
<td style="text-align: right;">0x0036</td>
<td>Stromlimit hoch: Wiedereinschaltung [ms]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;">500</td>
</tr>
<tr>
<td style="text-align: right;">0x0037</td>
<td>Stromlimit hoch: Anzahl Wiederholungen</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0038</td>
<td>Stromlimit Kurzschluss im mA</td>
<td style="text-align: right;"></td>
<td style="text-align: right;">8000</td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0039</td>
<td>Stromlimit Kurzschluss: Zeitdauer [ms]</td>
<td style="text-align: right;">20</td>
<td style="text-align: right;">100</td>
<td style="text-align: right;">30</td>
</tr>
<tr>
<td style="text-align: right;">0x003A</td>
<td>Stromlimit Kurzschluss: Wiedereinschaltung [ms]</td>
<td style="text-align: right;">100</td>
<td style="text-align: right;">1000</td>
<td style="text-align: right;">300</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

#### Einstellungen für Sektionen

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 10%" />
<col style="width: 53%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Object</strong></th>
<th style="text-align: center;"><strong>Item</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Min.</strong></th>
<th style="text-align: center;"><strong>Max.</strong></th>
<th style="text-align: center;"><strong>Def.</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td rowspan="15" style="text-align: right;"><p>0x1001</p>
<p>….</p>
<p>0x1008</p></td>
<td style="text-align: right;">0x0040</td>
<td>Besetztschwelle normal: Strom [mA]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0041</td>
<td>Besetztschwelle normal: Zeit ‚Besetzt Test‘ [mS]</td>
<td style="text-align: right;">10</td>
<td style="text-align: right;">160</td>
<td style="text-align: right;">160</td>
</tr>
<tr>
<td style="text-align: right;">0x0042</td>
<td>Besetztschwelle normal: Zeit ‚Frei Test‘ [mS]</td>
<td style="text-align: right;">10</td>
<td style="text-align: right;">160</td>
<td style="text-align: right;">160</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0044</td>
<td>Besetztschwelle feucht: Strom</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0045</td>
<td>Besetztschwelle feucht: Zeit ‚Besetzt Test‘ [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0046</td>
<td>Besetztschwelle feucht: Zeit ‚Frei Test‘ [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0048</td>
<td>Besetztschwelle Regen: Strom</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0049</td>
<td>Besetztschwelle Regen: Zeit ‚Besetzt Test‘ [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x004A</td>
<td>Besetztschwelle Regen: Zeit Zeit ‚Frei Test‘ [mS]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0050</td>
<td>Verzögerung Frei 🡺 Besetzt [mS]</td>
<td style="text-align: right;">0</td>
<td style="text-align: right;"></td>
<td style="text-align: right;">0</td>
</tr>
<tr>
<td style="text-align: right;">0x0051</td>
<td>Verzögerung Besetzt 🡺 Frei [mS]</td>
<td style="text-align: right;">320</td>
<td style="text-align: right;">8000</td>
<td style="text-align: right;">1000</td>
</tr>
<tr>
<td style="text-align: right;">0x0052</td>
<td>Verzögerung Zugnummern ‚Leer‘ Meldung [mS]</td>
<td style="text-align: right;">1000</td>
<td style="text-align: right;">8000</td>
<td style="text-align: right;">1000</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

#### Pin Control

| **Object** | **Item** | **Beschreibung** | **Min.** | **Max.** |
|-----------:|---------:|------------------|----------|----------|
|     0x0200 |        1 | Pin 1 Mode       |          |          |
|       .... |          | .....            |          |          |
|     0x020F |        1 | Pin 16 Mode      |          |          |
|            |          |                  |          |          |
|            |          |                  |          |          |
|            |          |                  |          |          |
|            |          |                  |          |          |

### Konfigurationsparameter für ROCO 10808

Die folgende Liste enthält die Konfigurationsparameter für das Roco 10808 Rückmelde-Modul.

Die angegeben Werte dienen als Parameter für die Config Modul Value Datagramme.

#### Einstellungen für ges. Modul

<table class="zspec">
<colgroup>
<col style="width: 8%" />
<col style="width: 10%" />
<col style="width: 52%" />
<col style="width: 15%" />
<col style="width: 12%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Object</strong></th>
<th style="text-align: center;"><strong>Item</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Min.</strong></th>
<th style="text-align: center;"><strong>Max.</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0x1000</td>
<td style="text-align: right;">0x0000</td>
<td>Roco 10808 Modulnummer</td>
<td style="text-align: right;">1</td>
<td style="text-align: right;">255</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0001</td>
<td>Hardware Limit: Minimal Strom [mA]</td>
<td colspan="2" style="text-align: right;">Read Only, typ. 1mA</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;">0x0002</td>
<td>Hardware Limit: Maximal ‚P/N‘ Strom [mA]</td>
<td colspan="2" style="text-align: right;">Read Only, typ. 4.000mA</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

#### Einstellungen für Sektionen

<table class="zspec">
<colgroup>
<col style="width: 10%" />
<col style="width: 10%" />
<col style="width: 53%" />
<col style="width: 9%" />
<col style="width: 9%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Object</strong></th>
<th style="text-align: center;"><strong>Item</strong></th>
<th style="text-align: center;"><strong>Beschreibung</strong></th>
<th style="text-align: center;"><strong>Min.</strong></th>
<th style="text-align: center;"><strong>Max.</strong></th>
<th style="text-align: center;"><strong>Def.</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td rowspan="13" style="text-align: right;"><p>0x1001</p>
<p>….</p>
<p>0x1008</p></td>
<td style="text-align: right;">0x0020</td>
<td>Globale Abschnittnummer (1 … 8)</td>
<td style="text-align: right;">1</td>
<td style="text-align: right;">255</td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0022</td>
<td><p>Abschnitt Art / Section Type:</p>
<p>Bit 0: Besetzmeldung</p>
<p>Bit 3: RailCom</p></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0038</td>
<td>Stromlimit Kurzschluss im mA</td>
<td style="text-align: right;"></td>
<td style="text-align: right;">4000</td>
<td style="text-align: right;">2500</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0040</td>
<td>Besetztschwelle normal: Strom [mA]</td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0041</td>
<td>Besetztschwelle normal: Zeit ‚Besetzt Test‘ [mS]</td>
<td style="text-align: right;">10</td>
<td style="text-align: right;">160</td>
<td style="text-align: right;">160</td>
</tr>
<tr>
<td style="text-align: right;">0x0042</td>
<td>Besetztschwelle normal: Zeit ‚Frei Test‘ [mS]</td>
<td style="text-align: right;">10</td>
<td style="text-align: right;">160</td>
<td style="text-align: right;">160</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;">0x0050</td>
<td>Verzögerung Frei 🡺 Besetzt [mS]</td>
<td style="text-align: right;">0</td>
<td style="text-align: right;">0</td>
<td style="text-align: right;">0</td>
</tr>
<tr>
<td style="text-align: right;">0x0051</td>
<td>Verzögerung Besetzt 🡺 Frei [mS]</td>
<td style="text-align: right;">320</td>
<td style="text-align: right;">8000</td>
<td style="text-align: right;">1000</td>
</tr>
<tr>
<td style="text-align: right;">0x0052</td>
<td>Verzögerung Zugnummern ‚Leer‘ Meldung [mS]</td>
<td style="text-align: right;">1000</td>
<td style="text-align: right;">8000</td>
<td style="text-align: right;">1000</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
<td style="text-align: right;"></td>
</tr>
</tbody>
</table>

Derzeit definierte Signale:

| **Signal** | **Bild** | **Stellung** | **Signal Bild (StType=16)** | **Signal ÖBB (StType=15)** |  |
|----|---:|---:|----|----|----|
| Keines | 0 | 0 | Signal Entfernen |  |  |
|  | 1 |  | <img src="_static/spec/media/image2.png" style="width:0.77986in;height:0.93889in" /> |  |  |
|  | 1 |  | <img src="_static/spec/media/image3.png" style="width:0.77986in;height:0.93889in" /> |  |  |
|  | 1 |  | <img src="_static/spec/media/image4.png" style="width:0.77986in;height:0.93889in" /> |  |  |
|  |  |  |  |  |  |

| **Signal** | **Bild** | **Stellung** | **Signal Bild (StType=16)** | **Signal ÖBB (StType=15)** |
|----|---:|---:|----|----|
| Keines | 0 | 0 | Signal Entfernen |  |
| Hp0 | 2 | 1 | <img src="_static/spec/media/image5.png" style="width:0.77986in;height:0.93889in" /> | <img src="_static/spec/media/image6.png" style="width:0.73472in;height:0.93056in" /> |
| Hp1 | 2 | 2 | <img src="_static/spec/media/image7.png" style="width:0.77986in;height:0.93889in" /> | <img src="_static/spec/media/image8.png" style="width:0.74306in;height:0.93889in" /> |
| Hp2 | 2 | 3 | <img src="_static/spec/media/image9.png" style="width:0.77986in;height:0.93889in" /> | <img src="_static/spec/media/image10.png" style="width:0.74306in;height:0.92222in" /> |
|  |  |  |  |  |
|  | 90 | 1 | <img src="_static/spec/media/image11.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 90 | 2 | <img src="_static/spec/media/image12.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 95 | 1 | <img src="_static/spec/media/image13.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 95 | 2 | <img src="_static/spec/media/image14.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 95 | 3 | <img src="_static/spec/media/image15.png" style="width:0.77986in;height:0.93889in" /> |  |

| **Signal** | **Bild** | **Stellung** | **Signal Bild (StType=16)** | **Signal ÖBB (StType=15)** |
|----|---:|---:|----|----|
| Keines | 0 | 0 | Signal Entfernen |  |
|  | 3 | 1 | <img src="_static/spec/media/image16.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 3 | 2 | <img src="_static/spec/media/image17.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 3 | 3 | <img src="_static/spec/media/image18.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 3 | 4 | <img src="_static/spec/media/image19.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 3 | 5 | <img src="_static/spec/media/image20.png" style="width:0.77986in;height:0.93889in" /> |  |
|  | 3 | … |  |  |
|  | 3 |  | <img src="_static/spec/media/image21.png" style="width:0.77986in;height:0.93889in" /> |  |

### Glossar

<table class="zspec">
<colgroup>
<col style="width: 15%" />
<col style="width: 84%" />
</colgroup>
<thead>
<tr>
<th>Begriff</th>
<th>Erklärung</th>
</tr>
</thead>
<tbody>
<tr>
<td>UID</td>
<td>Weltweit eindeutig 32 Bit Nummer (Unique Identifier).<br />
Diese wird typischerweise während des Anmeldeprozesses verwendet.</td>
</tr>
<tr>
<td>NID</td>
<td>Network ID, 16 Bit Nummer welche im laufenden Betrieb zur Adressierung der Module, Fahrzeuge, Decoder,… verwendet wird.</td>
</tr>
<tr>
<td>TSE</td>
<td>Track Signal Engine. Jener Programmteil, welcher die logischen Befehle in die jeweiligen Schienen Befehle (DCC, MM2, mfx, …) umsetzt. Ebenso ist dieser Programmteil für die Synchronisierung des Schienen Empfangs (RailCom, ZACK, mfx) zuständig.</td>
</tr>
<tr>
<td>OBJECT</td>
<td>Der Begriff Objekt bezeichnet eine allgemeine Datenstruktur, welche Daten unterschiedlicher Module, Fahrzeuge, Decoder, Enkoder, etc. enthält.<br />
Diese Struktur kann dabei in abstrakter Form oder als konkreter Eintrag in einer Datenbank verwendet werden.</td>
</tr>
<tr>
<td>OBJDB</td>
<td>Die Objekt Datenbank beruht auf OBJECT’s (siehe oben). Die konkreten Werte der Objekte werden in der OBJDB koordiniert verwaltet und je nach Bedarf permanent gespeichert.</td>
</tr>
<tr>
<td></td>
<td></td>
</tr>
<tr>
<td></td>
<td></td>
</tr>
</tbody>
</table>

### History

In der folgenden Liste sind die bisher implementierten Befehle angeführt.

| **Gruppe** | **Befehl** | **Bezeichnung** | **MX10** | **MX32** |
|---:|---:|----|:--:|:--:|
| 0x0A | 0x00 | ItsMe | 27.03.2012 | 27.03.2012 |
| 0x0A | 0x02 | Login 1 | 27.03.2012 | 27.03.2012 |
| 0x0A | 0x03 | Login 2 | 27.03.2012 | 27.03.2012 |
| 0x0A | 0x04 | Login 3 |  |  |
| 0x02 | 0x02 | Fahrzeug Speed |  |  |
| 0x02 | 0x03 | Fahrzeug Funktionen |  |  |
|  |  | Anpassung ‚Legacy‘ NID’s für MX1, MX8, MX9 | 01.01.2014 | 01.01.2014 |
| 0x0A | 0x10 | Funk Prozessor Kommunikation | 12.02.2014 | 12.02.2014 |
| 0x0A | 0x11 | Funk Prozessor Kommunikation | 12.02.2014 | 12.02.2014 |
| 0x01 | 0x02 | Accessory PORT für DCC ‚Basic‘ Decoder | 03.03.2014 | 03.03.2014 |
| 0x01 | 0x02 | Accessory PORT für MX9 Signale | 03.03.2014 | 03.03.2014 |
|  |  |  |  |  |

### Referenz Code in C# für PC Anbindung

Im Folgenden befinden sich einige Beispiele und Hilfsfunktionen für die PC Kommunikation:

#### Umwandlung von 16Bit Zahlen: 

Da das interne Protokoll im Little Endian Format arbeitet, PC's jedoch das Big Endian Format verwenden ist eine Umwandlung zwischen diesen Formaten erforderlich.

Um eine Zahl aus einem Byte Stream (typischerweise Empfangsdaten vom System) in eine 16 Bit Zahl für den PC umzuwandeln ist folgende Funktion sinnvoll:

Die Funktion geht davon aus, das die Empfangsdaten in einem Byte Buffer mit Namen iData\[..\] vorliegen. Durch \_iByte wird angegeben ab welchem Byte die Zahl in diesem Bytearray liegt. Die jeweils 'umgewandelte' Zahl wird dem Aufrufer zurückgegeben.

<span style="color:#0000FF">public</span> <span style="color:#2B91AF">UInt16</span> DataI16Get(<span style="color:#0000FF">int</span> \_iByte)

{

<span style="color:#2B91AF">UInt16</span> iTemp;

iTemp = (<span style="color:#2B91AF">UInt16</span>)((iData\[\_iByte + 0\] \>\> 0) & 0x00FF);

iTemp \|= (<span style="color:#2B91AF">UInt16</span>)((iData\[\_iByte + 1\] \<\< 8) & 0xFF00);

<span style="color:#0000FF">return</span> (iTemp);

}

Natürlich ist auch eine Umkehrung zum Senden von 16Bit Zahlen erforderlich, dies kann mit folgender Funktion geschehen:

Als Parameter sind \_iByte und \_iData zu übergeben, dabei bestimmt \_iByte ab welcher Position die Zahl in den Byte Stream (Buffer) einzutragen sind. \_iData ist dabei die Zahl, welche entsprechend umzuwandeln ist.

<span style="color:#0000FF">public</span> <span style="color:#0000FF">void</span> DataI16Set(<span style="color:#0000FF">int</span> \_iByte, <span style="color:#2B91AF">UInt16</span> \_iData)

{

iData\[\_iByte + 0\] = (<span style="color:#0000FF">byte</span>)((\_iData \>\> 0) & 0xFF);

iData\[\_iByte + 1\] = (<span style="color:#0000FF">byte</span>)((\_iData \>\> 8) & 0xFF);

}

## Implementierungs Hinweise und Abläufe für PC Software:

#### PC Software, Verbindungsaufbau, VCom:

Folgender Ablauf sollte von einer PC Software zum Aufbau der MX10 Verbindung eingehalten werden:

<table class="zspec">
<colgroup>
<col style="width: 41%" />
<col style="width: 9%" />
<col style="width: 40%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><strong>PC</strong></th>
<th colspan="2" style="text-align: center;"><strong>MX10</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><strong>Datagramm</strong></td>
<td style="text-align: center;"><strong>Mode</strong></td>
<td style="text-align: center;"><strong>Datagramm</strong></td>
<td style="text-align: center;"><strong>Tx/Rx</strong></td>
</tr>
<tr>
<td style="text-align: center;">‚Z22Z‘</td>
<td style="text-align: center;">Tx</td>
<td style="text-align: center;">Ping</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>Warten auf ‚Ping‘</p>
<p>Wartezeit max. 1Sec. (Typisch 10mS).</p>
<p>Wenn in dieser Zeit keine Reaktion vom MX10 kommt 🡺 Fehler</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">Abfrage ‚Modul Info Software‘</td>
<td style="text-align: center;">Req</td>
<td style="text-align: center;">Software Version Zentrale</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td colspan="4" style="text-align: center;"><p><strong>Der weitere Ablauf kann sich je nach Software Version unterscheiden</strong></p>
<p><strong>Der beschriebene Ablauf gilt ab Version 0.14.0311</strong></p></td>
</tr>
<tr>
<td style="text-align: center;">Kommando ,Interface Option Software Typ‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Interface Option Software Typ‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;">Kommando ‚Interface Option Features‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Interface Option Features‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;">Kommando ‚Modul Info Datum/Uhrzeit‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Modul Info Datum/Uhrzeit‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td colspan="4" style="text-align: center;"><p><strong>Folgender Befehl ist optional sollte jedoch ausgeführt werden.</strong></p>
<p><strong>Der Name (sofern angegeben) wird in diversen Anzeigen verwendet und hilft damit dem Anwender!!</strong></p></td>
</tr>
<tr>
<td style="text-align: center;">Senden des Application Names</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">Bestätigung für Name</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>Abfrage der Geräte Gruppen</p>
<p>Gruppe 0x0000 🡺 Fahrzeuge</p>
<p>Gruppe 0x3000 🡺 Zubehör (DCC, MM1, …)</p>
<p>Siehe Tabelle ‚Legacy Devices‘</p></td>
<td style="text-align: center;">Req</td>
<td style="text-align: center;">Anzahl/Status der Geräte Gruppe</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Die typische Reaktionszeit auf ‚interne‘ Befehle beträgt ca. 50mS. Bei hoher System Auslastung (Insbesondere bei vielen MX8/MX9 Modulen) kann die Reaktionszeit auf ca. 500mS ansteigen.

Bei ‚Schienenbefehlen‘ und Abfrage Befehle an die MX8/MX9 kann es zu deutlich längeren Reaktionszeiten kommen. Diese sollten jedoch in keinem Falle über 1000mS sein. Eine PC Software sollte Reaktionszeiten ab 1000mS als Fehler Zustand des MX10 betrachten / behandeln.

####  PC Software, Verbindungsaufbau, LAN/UDP:

Folgender Ablauf sollte von einer PC Software zum Aufbau der MX10 Verbindung eingehalten werden:

<table class="zspec">
<colgroup>
<col style="width: 41%" />
<col style="width: 9%" />
<col style="width: 40%" />
<col style="width: 8%" />
</colgroup>
<thead>
<tr>
<th colspan="2" style="text-align: center;"><strong>PC</strong></th>
<th colspan="2" style="text-align: center;"><strong>MX10</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><strong>Datagramm</strong></td>
<td style="text-align: center;"><strong>Mode</strong></td>
<td style="text-align: center;"><strong>Datagramm</strong></td>
<td style="text-align: center;"><strong>Tx/Rx</strong></td>
</tr>
<tr>
<td style="text-align: center;">Open Command</td>
<td style="text-align: center;">Tx</td>
<td style="text-align: center;">Ping</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>Warten auf ‚Ping‘</p>
<p>Wartezeit max. 1Sec. (Typisch 10mS).</p>
<p>Wenn in dieser Zeit keine Reaktion vom MX10 kommt 🡺 Fehler</p></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;">Abfrage ‚Modul Info Software‘</td>
<td style="text-align: center;">Req</td>
<td style="text-align: center;">Software Version Zentrale</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td colspan="4" style="text-align: center;"><p><strong>Der weitere Ablauf kann sich je nach Software Version unterscheiden</strong></p>
<p><strong>Der beschriebene Ablauf gilt ab Version 0.14.0311</strong></p></td>
</tr>
<tr>
<td style="text-align: center;">Kommando ,Interface Option Software Typ‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Interface Option Software Typ‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;">Kommando ‚Interface Option Features‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Interface Option Features‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;">Kommando ‚Modul Info Datum/Uhrzeit‘</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">‚Modul Info Datum/Uhrzeit‘</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td colspan="4" style="text-align: center;"><p><strong>Folgender Befehl ist optional sollte jedoch ausgeführt werden.</strong></p>
<p><strong>Der Name (sofern angegeben) wird in diversen Anzeigen verwendet und hilft damit dem Anwender!!</strong></p></td>
</tr>
<tr>
<td style="text-align: center;">Senden des Application Names</td>
<td style="text-align: center;">Cmd</td>
<td style="text-align: center;">Bestätigung für Name</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><p>Abfrage der Geräte Gruppen</p>
<p>Gruppe 0x0000 🡺 Fahrzeuge</p>
<p>Gruppe 0x3000 🡺 Zubehör (DCC, MM1, …)</p>
<p>Siehe Tabelle ‚Legacy Devices‘</p></td>
<td style="text-align: center;">Req</td>
<td style="text-align: center;">Anzahl/Status der Geräte Gruppe</td>
<td style="text-align: center;">ACK</td>
</tr>
<tr>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Die typische Reaktionszeit auf ‚interne‘ Befehle beträgt ca. 50mS. Bei hoher System Auslastung (Insbesondere bei vielen MX8/MX9 Modulen) kann die Reaktionszeit auf ca. 500mS ansteigen.

Bei ‚Schienenbefehlen‘ und Abfrage Befehle an die MX8/MX9 kann es zu deutlich längeren Reaktionszeiten kommen. Diese sollten jedoch in keinem Falle über 1000mS sein. Eine PC Software sollte Reaktionszeiten ab 1000mS als Fehler Zustand des MX10 betrachten / behandeln.

Beispiel Ablauf des PC Verbindungs-Aufbaues:

<img src="_static/spec/media/image22.png" style="width:6.29792in;height:6.58333in" />

#### PC Software, Fahrzeug steuern:

Damit eine PC Software ein Fahrzeug steuern kann, stehen 3 Ansätze zur Verfügung. Um die Auswirkungen dieser Ansätze besser zu verstehen, muss man folgende funktionelle Eigenschaften des ZIMO Systems verstehen (MX10 + MX32):

##### MX10 Prioritätslogik:

Da die Schienenbandbreite ja deutlich geringer ist als jene des PC Interfaces und auch des CAN Busses müssen alle Schienen relevanten Befehle mit sinnvollen Prioritäten gepuffert werden. Im MX10 ist daher folgende Prioritätslogik implementiert.

HINWEIS:

Die folgende Beschreibung ist nur ein grundsätzlicher Überblick, im Detail gibt es natürlich technische Feinheiten, welche hier nicht beschrieben werden.

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 27%" />
<col style="width: 58%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Priorität</strong></th>
<th style="text-align: center;"><strong>Bezeichnung</strong></th>
<th style="text-align: center;"><strong>Zweck/Aufgabe, Beschreibung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">0</td>
<td><p>Änderung</p>
<p>Ca. 50% der Bandbreite</p></td>
<td>Sobald ein Befehl die derzeitigen Sendedaten (DCC Befehle) verändert kommt das jeweilige Fahrzeug in diese Prioritätsstufe. Es verbleibt in dieser Stufe bis die Änderung zumindest 5x oder 1 Sec. gesendet wurde. (Längerer Wert)</td>
</tr>
<tr>
<td style="text-align: right;">1</td>
<td><p>Aktiv, Vordergrund</p>
<p>Ca. 25% der Bandbreite</p></td>
<td><p>Nach einer Änderung ‚fallen‘ Fahrzeuge auf diese Priorität.</p>
<p>Sie verbleiben für mind. 5 Sec. in dieser Stufe.</p>
<p>Jedes Mal wenn das MX10 einen ‚Aktiv‘ Befehl erhält, wird diese Zeit für weitere 5 Sec. verlängert. Ebenso werden durch den ‚Aktiv‘ Befehl, Fahrzeuge mit niedriger Priorität auf diese angehoben.</p></td>
</tr>
<tr>
<td style="text-align: right;">2</td>
<td><p>Passiv, Rückholspeicher</p>
<p>Ca. 15% der Bandbreite</p></td>
<td><p>Nach Ablauf der 5 Sec. ‚Vordergrund‘ Priorität kommen Fahrzeuge in die ‚Passiv‘ Priorität und verbleiben in dieser für die nächsten 25 Sec.</p>
<p>Durch den Fahrzeug Stack Befehl (Grp=0x02, 0x11) können Fahrzeug in diese Priorität verschoben werden.</p>
<p>ACHTUNG!!</p>
<p>Der Stack Befehl wirkt in beide Richtungen der Prioritätslogik.</p>
<p>Es können also ‚Aktiv‘ Fahrzeuge vor Ablauf der Zeit in diese Priorität verschoben werden, natürlich aber auch ‚Standby‘ Fahrzeuge in diese Priorität angehoben werden.</p>
<p>Die Änderungspriorität kann jedoch NICHT beeinflusst werden.</p></td>
</tr>
<tr>
<td style="text-align: right;">3</td>
<td><p>Standby</p>
<p>Ca. 10% der Bandbreite</p></td>
<td>Alle anderen Adressen und auch System interne Befehle (z.B.: Clock, UID, Service Request) werden in dieser Prioritätsstufe abgearbeitet. Ab ca. 10 aktiven Fahrzeugen kann es in dieser Stufe, je nach Anzahl, durchaus zu erheblichen Latenzzeiten kommen.</td>
</tr>
</tbody>
</table>

##### Fahrzeug Steuern, ‚Simple Drive‘:

Die ‚Simple Drive‘ Methode ist wie der Name schon sagt, die einfachste Art Fahrzeuge per PC zu steuern. Bei dieser Methode sendet der PC schlicht Fahr- und Funktionsbefehle ohne weitere Rücksichtnahme auf das System.

In diesem Falle entscheidet das MX10 anhand der Befehlsdaten in welcher Priorität die Befehle an die Schiene zu senden sind und ‚exekutiert‘ den Befehl.

System intern (also MX32) werden diese Befehle gespiegelt und kurzfristig angezeigt. Da die PC Software auf diese Art und Weise jedoch das Fahrzeug NICHT übernimmt, gibt es auch keinen Übernahme Dialog oder sonstige Zusammenarbeit zwischen System (MX32 + MX10) und der PC Software.

##### Fahrzeug Steuern, ‚Fahrpult Style‘:

Bei dieser Methode verhält sich eine PC Software wie ein ‚reales‘ Fahrpult.

In diesem Falle muss sich durch den ‚Aktiv‘ Befehl Fahrzeuge übernehmen, die Übergabe Logik implementieren und auch etwa alle 500mS die Fahrzeug aktiv Meldung senden.

Natürlich kann eine PC Software dies für mehrere Fahrzeug gleichzeitig machen, bzw. einen Teil der Fahrzeuge im ‚Fahrpult Style‘ steuern und andere Fahrzeuge mit einer der beiden anderen Methoden.

ACHTUNG:

Wenn eine PC Software mehrere Steuermethoden anwendet, so muss sie selber für einen sauberen Übergang zwischen diesen Methoden sorgen.

##### Fahrzeug Steuern, ‚Vollwertiges Stellwerk‘:

<span style="color:#FF0000">Hinweis:\
Die Doku ist noch nachzutragen.</span>

####  PC Software, Fahrzeug Geschwindigkeitstabelle:

Abgleich Geschwindigkeitstabelle ZIMO App – MX10

Um diesen Abgleich durchzuführen sind folgende Datagramme zu nutzen:

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB5</th>
<th style="text-align: center;">DB6</th>
<th style="text-align: center;">DB7</th>
<th style="text-align: center;">DB8</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td colspan="2" style="text-align: center;">SrcNID</td>
<td colspan="2" style="text-align: center;">Fahrzeug-NID</td>
<td style="text-align: center;">1</td>
<td style="text-align: center;">0</td>
<td style="text-align: center;"></td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

Als ‚ScrNId‘ ist die NId des jeweiligen MX10 einzusetzen, als ‚Fahrzeug-NID‘ ist die Adresse des gewünschten Fahrzeuges einzusetzen. Datenbyte 5 ist immer ‚1‘, Datenbyte 6 immer ‚0‘

Aufgrund dieser Abfrage sendet das MX10 folgende Antwort:

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 30%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB1</th>
<th style="text-align: center;">DB2</th>
<th style="text-align: center;">DB3</th>
<th style="text-align: center;">DB4</th>
<th style="text-align: center;">DB 5…</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x07</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x18</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">8</span></td>
<td colspan="2" style="text-align: center;">Fahrzeug-NID</td>
<td style="text-align: center;">1</td>
<td style="text-align: center;">5</td>
<td style="text-align: center;"></td>
</tr>
</tbody>
</table>

In den Datagramm Databytes 5 … befinden sich folgende Daten

Diese enthält so viele Speed Pärchen wie unter ‚Items‘ angegeben.

|   **DB** | **Len** | **Inhalt**                                 |
|---------:|--------:|--------------------------------------------|
|   1 .. 2 |       2 | Tacho Design                               |
|   3 .. 4 |       2 | Tacho Farbe                                |
|   5 .. 6 |       2 | Fahrstufe ‚0‘ 🡺 Wert immer ‚0‘             |
|   7 .. 8 |       2 | Geschwindigkeit 🡺 immer ‚0‘                |
|  9 .. 10 |       2 | Fahrstufe ‚a‘                              |
| 11 .. 12 |       2 | Geschwindigkeit passend zu Fahrstufe ‚a‘   |
| 13 .. 14 |       2 | Fahrstufe ‚b‘                              |
| 15 .. 16 |       2 | Geschwindigkeit passend zu Fahrstufe ‚b‘   |
| 17 .. 18 |       2 | Fahrstufe ‚c‘                              |
| 19 .. 20 |       2 | Geschwindigkeit passend zu Fahrstufe ‚c‘   |
| 21 .. 22 |       2 | Fahrstufe ‚126‘                            |
| 23 .. 24 |       2 | Geschwindigkeit passend zu Fahrstufe ‚126‘ |
|          |         |                                            |

Fahrstufe/Geschwindigkeit ‚0‘ (Datenbytes 5 … 8) sind immer ‚0‘

Die Pärchen ‚a‘, ‚b‘, ‚c‘ sind frei wählbar, sofern gilt: 0 \< Fahrstufe ‚a‘ \< Fahrstufe ‚b‘ \< Fahrstufe ‚c‘ Fahrstufe ‚126‘

Das letzte Pärchen enthält die Vmax, daher ist die Fahrstufe immer ‚126‘, die jeweils passende Geschwindigkeit ist wieder

frei festlegbar.

#### <span style="color:#FF0000"> </span><span style="color:#FF0000">FEHLERBEHANDLUNG für MX8 Module</span>

<span style="color:#FF0000">**Leider verursachen die MX8 Module Kommunikationsfehler.**</span>

<span style="color:#FF0000">**Auf diese MUSS eine PC Anwendung entsprechend reagieren.**</span>

Sobald das MX10 einen Kommunikationsfehler erkennt, meldet es diesen an den PC (Grp=0x00, Cmd=0x10).

Sobald der PC dieses ACK empfängt ist folgende Vorgangsweise einzuhalten:

1.  Bis auf weiteres dürfen KEINE weiteren Befehle gesendet werden.

2.  Die Anwendung MUSS davon ausgehen das alle MX8, zumindest aber das auslösende MX8\
    einen illegalen Zustand hat.

3.  Die Anwendung MUSS auf das erste Accessory EVT (PORT oder Port) vom auslösenden\
    MX8 warten.

4.  Die Anwendung MUSS danach sämtliche MX8 entsprechend ansteuern, also die jeweils\
    gewünschten Stellungen erneut an die MX8 senden.

## Type Definitions für PC Implementierung:

Um die Protokoll Implementierung für PC Programme zu vereinfachen, sind hier die ZCan Datagramme als ‚C‘ Typedefs zu finden.

<a id="x00.0x00-type-definition-für-system-power"></a>

#### \[0x00.0x00\], Type Definition für System Power

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: System NId

Int64U f08Pin : 8; // 16..23: System Pin

Int64U f08Mode : 8; // 24..31: System Mode

Int64U f32dummy : 32; // 32..63: Unused

};

} \_\_tZ20SysMode;

<a id="x01.0x00-type-definition-für-accessory-state"></a>

#### \[0x01.0x00\], Type Definition für Accessory State

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: Accessory NId

Int64U f16State : 16; // 16..31: Status Info

Int64U f16Data1 : 16; // 32..47: Zusatz Daten 1

Int64U f16Data2 : 16; // 48..63: Zusatz Daten 2

};

} \_\_tZ20AccState;

<a id="x01.0x02-type-definition-für-accessory-port"></a>

####  \[0x01.0x02\], Type Definition für Accessory Port

typedef union

{

Int64U u64Data;

Struct

{

Int64U f16NId : 16; // 00..15: Accessory NId

Int64U f16Type : 16; // 16..31: Port Type

Int64U f32Port : 32; // 32..63: Port Data

};

struct

{

Int64U f16Mx9Id : 16; // 00..15: Mx9 NId

Int64U f16Mx9IO : 16; // 16..31: Port Type

Int64U f01ALA01 : 1; // 32: ALA Ausgang 01

Int64U f01ALA02 : 1; // 33: ALA Ausgang 02

Int64U f01ALA03 : 1; // 34: ALA Ausgang 03

Int64U f01ALA04 : 1; // 35: ALA Ausgang 04

Int64U f01ALA05 : 1; // 36: ALA Ausgang 05

Int64U f01ALA06 : 1; // 37: ALA Ausgang 06

Int64U f01ALA07 : 1; // 38: ALA Ausgang 07

Int64U f01ALA08 : 1; // 39: ALA Ausgang 08

Int64U f01ALA09 : 1; // 40: ALA Ausgang 09

Int64U f01ALA10 : 1; // 41: ALA Ausgang 10

Int64U f01ALA11 : 1; // 42: ALA Ausgang 11

Int64U f01ALA12 : 1; // 43: ALA Ausgang 12

Int64U f01ALA13 : 1; // 44: ALA Ausgang 13

Int64U f01ALA14 : 1; // 45: ALA Ausgang 14

Int64U f01ALA15 : 1; // 46: ALA Ausgang 15

Int64U f01ALA16 : 1; // 47: ALA Ausgang 16

Int64U f01ALA17 : 1; // 48: ALA Ausgang 17

Int64U f01ALA18 : 1; // 49: ALA Ausgang 18

Int64U f01ALA19 : 1; // 50: ALA Ausgang 19

Int64U f01ALA20 : 1; // 51: ALA Ausgang 20

Int64U f01ALA21 : 1; // 52: ALA Ausgang 21

Int64U f01ALA22 : 1; // 53: ALA Ausgang 22

Int64U f01ALA23 : 1; // 54: ALA Ausgang 23

Int64U f01ALA24 : 1; // 55: ALA Ausgang 24

Int64U f01ALA25 : 1; // 56: ALA Ausgang 25

Int64U f01ALA26 : 1; // 57: ALA Ausgang 26

Int64U f01ALA27 : 1; // 58: ALA Ausgang 27

Int64U f01ALA28 : 1; // 59: ALA Ausgang 28

Int64U f01ALA29 : 1; // 60: ALA Ausgang 29

Int64U f01ALA30 : 1; // 61: ALA Ausgang 30

Int64U f01ALA31 : 1; // 62: ALA Ausgang 31

};

} \_\_tZ20AccPort;

<a id="x01.0x04-type-definition-für-accessory-pin4"></a>

####  \[0x01.0x04\], Type Definition für Accessory Pin4

typedef union

{

Int64U u64Data;

Struct

{

Int64U f16NId : 16; // 00..15: Accessory NId

Int64U f08Pin : 8; // 16..23: Accessory Pin

Int64U f08Val : 8; // 24..31: Accessory Pin Value

Int64U f32unused : 32; // 32..63: Nicht verwendet

};

} \_\_tZ20AccPin4;

<a id="x01.0x05-type-definition-für-accessory-data"></a>

#### \[0x01.0x05\], Type Definition für Accessory Data

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: Accessory NId

Int64U f08Pin : 8; // 16..23: Accessory Pin

Int64U f08Num : 8; // 24..31: Accessory Pin Item

Int64U f32Data : 32; // 32..63: Pin Data

};

struct

{

Int64U f16dummy1 : 32; // 00..15: Accessory NId

Int64U f16Loco1 : 16; // 32..47: Pin Fahrzeug 1

Int64U f16Loco2 : 16; // 48..63: Pin Fahrzeug 2

};

} \_\_tZ20AccData;

<a id="x01.0x06-type-definition-für-accessory-pin6"></a>

#### \[0x01.0x06\], Type Definition für Accessory Pin6

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: Accessory NId

Int64U f08Pin : 8; // 16..23: Accessory Pin

Int64U f08Typ : 8; // 24..31: Accessory Pin Type

Int64U f16Data : 16; // 32..47: Pin Data

Int64U f16dummy : 16; // 48..63: unused

};

} \_\_tZ20AccPin6;

####  \[0x02.0x00\], Type Definition für Fahrzeug State

\#pragma pack(1)

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: Loco NId

Int64U f08Train : 8; // 16..23: Zug NId

Int64U f01BiDi : 1; // 24: BiDi

Int64U f01ZACK : 1; // 25: ZACK

Int64U f01DirCmd : 1; // 26: Vorgabe Richtung

Int64U f01DirAck : 1; // 27: Schienen Richtung

Int64U f02EastWest : 2; // 28..29: Ost/West

Int64U f01SpeedZ : 1; // 30: Geschwindigkeit '0'

Int64U f01EStop : 1; // 31: Emergency Stop

Int64U f01CabEW : 1; // 32: Fahrpult E/W

Int64U f07Flags : 7; // 33..39: Weitere Flags

Int64U f08CtrlSec : 8; // 40..47: Letzter Steuer Tick

Int64U f16CtrlNId : 16; // 48..63: Steuer Gerät

};

} \_\_tZ20LocoState;

\#pragma pack()

####  \[0x02.0x05\], Type Definition für Fahrzeug Special Function 

\#pragma pack(1)

typedef union

{

Int64U u64Data;

struct

{

Int64U f16NId : 16; // 00..15: Loco NId

Int64U f16SxN : 16; // 16..31: Special Function Number

Int64U f16Val : 16; // 32..47: Special Function Value

Int64U f16dummy1 : 16; // 48..63: Unused

};

struct

{

Int64U f32dummy : 32; // 00..31: Loco NId, SxNum

Int64U f15Val : 15; // 32..46: Special Function Value

Int64U f01TEW : 1; // 47: Track East/West

Int64U f16dummy2 : 16; // 48..63: Unused

};

} \_\_tZ20LocoSxNum;

\#pragma pack()

<a id="x05.0x01-type-definition-für-zug-fahrzeug-suche"></a>

#### \[0x05.0x01\], Type Definition für Zug Fahrzeug Suche

typedef union

{

Int64U u64Data;

struct

{

Int64U f16TrainNId : 16; // 00..15: Train NId

Int64U f16LocoNId : 16; // 16..31: Loco NId

Int64U f16OwnerNId : 16; // 32..47: 'Eigentümer' NId

Int64U f08Flag : 8; // 48..55: Flags

Int64U f08Idx : 8; // 56..63: Index

};

} \_\_tZ20TrainPartList;

<a id="x05.0x02-type-definition-für-fahrzeug-zug-suche"></a>

#### \[0x05.0x02\], Type Definition für Fahrzeug Zug Suche

typedef union

{

Int64U u64Data;

struct

{

Int64U f16LocoNId : 16; // 00..15: Loco NId

Int64U f16TrainNId : 16; // 16..32: Train NId

Int64U f16OwnerNId : 16; // 32..47: 'Eigentümer' NId

Int64U f08Flag : 8; // 48..55: Flags

Int64U f08Idx : 8; // 56..63: Index

};

} \_\_tZ20TrainPartFind;

<a id="x05.0x03-type-definition-für-zug-eigentümer"></a>

####  \[0x05.0x03\], Type Definition für Zug ‘Eigentümer’

typedef union

{

Int64U u64Data;

struct

{

Int64U f16TrainNId : 16; // 00..15: Train NId

Int64U f16OwnerNId : 16; // 16..31: New Owner NId

Int64U f16TrainNum : 16; // 32..47: New Train Number

Int64U f16Flag : 16; // 48..63: unused

};

} \_\_tZ20TrainOwnerSet;

#### \[0x05.0x08\], Type Definition für Zug Fahrzeug ‘Eigentümer’

typedef union

{

Int64U u64Data;

struct

{

Int64U f16TrainNId : 16; // 00..15: 'Zug' Nummer

Int64U f16LocoNId : 16; // 16..31: Fahrzeug NId

Int64U f16OwnerNId : 16; // 32..47: 'Eigentümer' NId

Int64U f08OwnerNum : 8; // 48..55: 'Eigentümer' Num

Int64U f08State : 8; // 56..63: Status

};

} \_\_tZ20TrainPartSet;

## Change Log:

<table class="zspec">
<colgroup>
<col style="width: 13%" />
<col style="width: 86%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><strong>Datum</strong></th>
<th style="text-align: center;"><strong>Änderung</strong></th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: right;">2015.03.28</td>
<td><p>Ergänzung Fehlermeldungen, Insbesondere MX8</p>
<p>Korrektur RCS Command Group</p>
<p><span style="color:#FF0000"><strong>Fehlerbehandlung für MX8 Module</strong></span></p></td>
</tr>
<tr>
<td style="text-align: right;">2015.03.30</td>
<td>Nachtrag für ‚alte‘ Befehle.<br />
Accessory Port hat nun wie schon lange vorgesehen zusätzlich einen ‚Type‘ und 16 Bit Values</td>
</tr>
<tr>
<td style="text-align: right;">2015.03.31</td>
<td>Beschreibung für ‚Field Actuator‘ ergänzt</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.01</td>
<td>Data Name eXtended [0x21]: Fehler in der Byte Zählung behoben</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.02</td>
<td>Grp 0x06 Com 0x0B: Cfg Val korrigiert (5 -&gt; 4 Byte)</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.07</td>
<td><p>Accessory Port Befehl in PIN4 und Pin6 getrennt.</p>
<p>Die PIN4 Befehle sind 3 bzw. 4 Byte lang verhalten sich so wie in den ‚alten‘ Dokumentationen beschrieben.</p>
<p>Die erweiterten Port Befehle haben ab sofort eine eigene Command Kennung [0x06].</p>
<p>Haftungsausschluß Roco wurde ergänzt</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.04.14</td>
<td>Accessory Port Befehle für StEin Module erg.</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.14</td>
<td>Config Befehle (Grp 0x05) für StEin Module erg.</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.15</td>
<td><p>Grp 0x01 Com 0x06: DLC korrigiert (3 -&gt; 4 Byte), Com korrigiert (0x04 -&gt; 0x06);</p>
<p>Grp 0x06 Com 0x0B, M=0b11: Val in BD7 ergänzt</p>
<p>Grp 0x07 Com 0x00, M=0b11: Com korrigiert (0x01 -&gt; 0x00)</p>
<p>Diverse eindeutige falsche DLC korrigiert</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.04.16</td>
<td>Ergänzung Beschreibung für MX8 Fehlmeldungen, insbesondere für möglicherweise falsche PORT Meldungen.</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.23</td>
<td>Änderung Reihenfolge bei Abfrage von Namen (Grp=0x07, Req=0x10)</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.28</td>
<td>Korrektur für Loco Info</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.29</td>
<td>Ergänzung Info Type 8, MiWi Channel der Zentrale</td>
</tr>
<tr>
<td style="text-align: right;">2015.04.29</td>
<td>Modul Info in Gruppe Info verschoben (War fälschlicherweise in Gruppe NetWork)</td>
</tr>
<tr>
<td style="text-align: right;">2015.05.04</td>
<td>Grp 0x01 Com 0x04 wieder auf alte Stand zurückgesetzt</td>
</tr>
<tr>
<td style="text-align: right;">2015.05.11</td>
<td><p>Korrektur für Grp=0x00, Cmd=0x00</p>
<p>Ergänzung der Modi für SSP, Fahrstufe ‚0‘ bzw. Emergency SSP</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.05.13</td>
<td>Grp=0x02, Cmd=0x04: Ergänzung Port Nummer um ‚Valid‘ Bit.</td>
</tr>
<tr>
<td style="text-align: right;">2015.05.13</td>
<td>Grp=0x01, Cmd=0x04 erneut korrigiert; Grp=0x01, Cmd=0x06 ergänzt;</td>
</tr>
<tr>
<td style="text-align: right;">2015.06.16</td>
<td><p>Modul Config, Insbesondere MX8/MX9</p>
<p>Group 0x05 ab sofort frei.</p>
<p>Modul Config nun in Info Gruppe [0x08]</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.06.17</td>
<td><p>Grp=0x02, Cmd=0x02, Accessory Mode</p>
<p>Beschreibung um MX8/MX9 Modi ergänzt</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.07.20</td>
<td>Das TSE Mode Ack enthält nun die Serv. Prog. Spannung und Strom</td>
</tr>
<tr>
<td style="text-align: right;">2015.08.24</td>
<td><p>Grp=0x04, Cmd=0x05 um Signalbilder und Beschreibung ergänzt</p>
<p>Grp=0x04, Cmd=0x0C Feld Folge richtiggestellt, Feld Action Werte festgelegt</p></td>
</tr>
<tr>
<td style="text-align: right;">2015.08.26</td>
<td>Grp Angaben in den Datagramm Tabellen der Info Group richtiggestellt</td>
</tr>
<tr>
<td style="text-align: right;">2015.09.04</td>
<td>Grp=0x04, Cmd=0x05 RCS Look Ahead Signal Definition überarbeitet</td>
</tr>
<tr>
<td style="text-align: right;">2015.11.10</td>
<td>MAN/Rg Funktion aus Speed entfernt und als eigene Funktion definiert</td>
</tr>
<tr>
<td style="text-align: right;">2016.01.11</td>
<td>Fehler Code Tabelle MX10, StEin überarbeitet</td>
</tr>
<tr>
<td style="text-align: right;">2018.11.28</td>
<td>Ergänzung: Modul Eigenschaft Abfrage [0x08.0x0C]</td>
</tr>
<tr>
<td style="text-align: right;">2019.05.17</td>
<td>Ergänzung: Modul Eigenschaft Abfrage [0x08.0x0C], Detail &amp; PC Doku</td>
</tr>
<tr>
<td style="text-align: right;">2019.05.17</td>
<td>Neues Datagramm: Multilimit [0x01.0x09]</td>
</tr>
<tr>
<td style="text-align: right;">2022.11.15</td>
<td>Pin6 Datagramm Beschreibung für StEin Internal eXtension</td>
</tr>
<tr>
<td style="text-align: right;">2025.12.08</td>
<td>Lange UDP Datagramme für GUI Übermittlung</td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;"></td>
<td></td>
</tr>
<tr>
<td style="text-align: right;">2026.02.21</td>
<td>Hinweise zur Verwendung der 0x07.0x01 und 0x07.0x02 Datagramme</td>
</tr>
<tr>
<td style="text-align: right;">2026.02.26</td>
<td>Korrektur für StEin8S Ansteuerung</td>
</tr>
<tr>
<td style="text-align: right;">2026.07.31</td>
<td>StEin8S Korrekturen</td>
</tr>
</tbody>
</table>

## Obsolete, Removed Datagrams

#### <span style="color:#FF0000">UDP ONLY: Loco GUI eXtended \[0x17.0x27\], Obsolete, Replaced by 0x17.0x28</span>

Dieser Befehl steht nur am PC Interface zur Verfügung (LAN).

Damit können die Fahrzeug Basis GUI Informationen ans System gesendet werden bzw. abgefragt werden.

<table class="zspec">
<colgroup>
<col style="width: 7%" />
<col style="width: 9%" />
<col style="width: 7%" />
<col style="width: 6%" />
<col style="width: 6%" />
<col style="width: 7%" />
<col style="width: 7%" />
<col style="width: 10%" />
<col style="width: 37%" />
</colgroup>
<thead>
<tr>
<th style="text-align: center;"><span style="color:#548DD4">Grp</span></th>
<th style="text-align: center;"><span style="color:#548DD4">Cmd</span></th>
<th style="text-align: center;"><span style="color:#548DD4">M</span></th>
<th style="text-align: center;"><span style="color:#548DD4">ID</span></th>
<th style="text-align: center;"><span style="color:#548DD4">DLC</span></th>
<th style="text-align: center;">DB<br />
1 .. 2</th>
<th style="text-align: center;">DB<br />
3 .. 4</th>
<th style="text-align: center;">DB<br />
5 .. 6</th>
<th style="text-align: center;">DB<br />
9 .. n</th>
</tr>
</thead>
<tbody>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x27</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b00</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">6</span></td>
<td style="text-align: center;">SrcID</td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">SubID</td>
<td style="text-align: center;"></td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x27</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b01</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">12 ..</span></td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">SubID</td>
<td colspan="2" style="text-align: center;">Fahrzeug GUI Daten</td>
</tr>
<tr>
<td style="text-align: center;"><span style="color:#548DD4">0x17</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0x27</span></td>
<td style="text-align: center;"><span style="color:#548DD4">0b11</span></td>
<td style="text-align: center;"></td>
<td style="text-align: center;"><span style="color:#548DD4">12 ..</span></td>
<td style="text-align: center;">NID</td>
<td style="text-align: center;">SubID</td>
<td colspan="2" style="text-align: center;">Fahrzeug GUI Daten</td>
</tr>
</tbody>
</table>

In der Abfrage kann angegeben werden welcher GUI Teil/Version abgefragt wird.

Antwort auf Abfrage mit SubId=0x0000:

|    **DB** | **Size** | **Inhalt**                                    |
|----------:|---------:|-----------------------------------------------|
|    5 .. 6 |        2 | Fahrzeug Gruppe                               |
|    7 … 38 |       32 | Fahrzeug Name (32 Zeichen 0x00 abgeschlossen) |
|   39 … 40 |        2 | Fahrzeug Bild Nummer                          |
|   41 … 42 |        2 | Fahrzeug Tacho Nummer                         |
|   43 … 44 |        2 | V. Max. Fwd                                   |
|   45 … 46 |        2 | V. Max. Rev                                   |
|   47 … 48 |        2 | V. Rangier                                    |
|   49 … 50 |        2 | Antriebsart                                   |
|   51 … 52 |        2 | Epoche                                        |
|  53 .. 54 |        2 | Landescode                                    |
| 55 .. 181 |      128 | Function Icons 0 …                            |
|           |          |                                               |

Antwort auf Abfrage mit SubId=0x0100:

|     **DB** | **Size** | **Inhalt**                                    |
|-----------:|---------:|-----------------------------------------------|
|     5 .. 6 |        2 | Fahrzeug Gruppe                               |
|     7 … 38 |       32 | Fahrzeug Name (32 Zeichen 0x00 abgeschlossen) |
|    39 … 40 |        2 | Fahrzeug Bild, NId                            |
|    41 … 44 |        4 | Fahrzeug Bild, CRC32                          |
|  45 ... 46 |        2 | Fahrzeug Tacho NId                            |
|    47 … 50 |        4 | Fahrzeug Tacho CRC32                          |
|    51 … 52 |        2 | V. Max. Fwd                                   |
|    53 … 54 |        2 | V. Max. Rev                                   |
|    55 … 56 |        2 | V. Rangier                                    |
|    57 … 58 |        2 | Antriebsart                                   |
|    59 … 60 |        2 | Epoche                                        |
|  61 ... 62 |        2 | Landescode                                    |
| 63 ... 191 |      128 | Function Icons 0 …                            |
|            |          |                                               |
|            |          |                                               |

## Der CAN BUS

### Bitrate und Leitungslängen

Das CAN Netzwerk kann prinzipiell Bitraten bis zu 1Mbit/s übertragen. Alle CAN-Knoten müssen die Nachricht gleichzeitig verarbeiten können. Die maximale Kabellänge ist daher abhängig von der Bitrate. Die Tabelle zeigt empfohlene Bitraten und die entsprechende maximale Kabellänge.

|             |            |
|-------------|------------|
| Bitrate     | Kabellänge |
| 10 kbits/s  | 6,7 km     |
| 20 kbits/s  | 3,3 km     |
| 50 kbits/s  | 1,3 km     |
| 125 kbits/s | 530 m      |
| 250 kbits/s | 270 m      |
| 500 kbits/s | 130 m      |
| 1 Mbits/s   | 40 m       |

Die hier angegebenen Längen sind die üblicherweise machbare Entfernungen bei Verwendung eines normalen Kabels und Stichleitungen von weniger als 10% der gesamt Länge des Busses. Für eine Modellbahn Anlage sind also 125kBaud bis 500kBaud möglich. ZIMO verwendet z.B.: 125kBaud, ESU/Märklin 250kBaud. Mit hochwertigen Kabeln (CAT-5) sind ca. 25% größere Entfernung bzw. längere Stichleitungen machbar.

### Fehlererkennung im CAN Netzwerk

Das CAN-Protokoll kann Fehler selbst erkennen und signalisieren. Um Fehler zu erkennen, sind im CAN-Protokoll drei Mechanismen auf der Nachrichtenebene implementiert:

**1. Cyclic Redundancy Check (CRC)**\
Der CRC sichert die Information des Rahmens, indem sendeseitig redundante Prüfbits hinzugefügt werden. Empfangsseitig werden diese Prüfbits aus den empfangenen Bits neu berechnet und mit den empfangenen Prüfbits verglichen. Bei Nichtübereinstimmung liegt ein CRC-Fehler vor.

**2. Frame-Check**\
Dieser Mechanismus überprüft die Struktur des übertragenen Rahmens. Die durch Frame-Check erkannten Fehler werden als Formatfehler bezeichnet.

**3. ACK-Fehler**

Von allen Empfängern werden die empfangenen Rahmen durch positives Acknowledgement quittiert. Wird am Sender kein Acknowledgement erkannt (ACK-Fehler), so deutet dies auf einen möglicherweise nur von den Empfängern erkannten Übertragungsfehler, auf eine Verfälschung des ACK-Feldes oder auf nicht vorhandene Empfänger hin.

Außerdem sind im CAN-Protokoll zwei Mechanismen zur Fehlererkennung auf der Bitebene implementiert.

**4. Monitoring**\
Jeder Knoten, der sendet, beobachtet gleichzeitig den Buspegel. Er erkennt dabei Differenzen zwischen gesendetem und empfangenen Bit. Dadurch können alle globalen Fehler und lokal am Sender auftretende Bitfehler sicher erkannt werden.

**5. Bit-Stuffing**\
Auf der Bit-Ebene wird die Codierung der Einzelbits überprüft. Das CAN-Protokoll nutzt die NRZ-Codierung (Non-Return-to Zero), die eine maximale Effizienz bei der Bitcodierung gewährleistet. Dabei werden die Synchronisationsflanken nach der Methode des Bit-Stuffings erzeugt, indem vom Sender nach fünf aufeinanderfolgenden, gleichwertigen Bits ein Stuff-Bit mit komplementärem Wert in den Bitstrom eingefügt wird, welches die Empfänger automatisch wieder entfernen.

Werden ein oder mehrere Fehler mit Hilfe der oben beschriebenen Mechanismen von mindestens einem Knoten entdeckt, so wird die laufende Übertragung durch Senden eines "Error Flags" abgebrochen. Dadurch wird die Annahme der übertragenen Nachricht durch andere Stationen verhindert und somit die netzweite Datenkonsistenz sichergestellt. Nach Abbruch der Übertragung einer fehlerhaften Botschaft beginnt der Sender automatisch, seine Nachricht erneut zu senden (Automatic Repeat Request).

Tritt ein Fehler mehrmals aufeinanderfolgend auf, führt dies zur automatischen Abschaltung des Knotens.

### Prinzip des Datenaustausches im CAN Netzwerk

Bei der Datenübertragung in einem CAN Bus werden keine Knoten adressiert, sondern der Inhalt einer Nachricht (z.B. Lokgeschwindigkeit oder Weichenstellung) wird durch einen eindeutigen Identifier gekennzeichnet. Neben der Inhaltskennzeichnung legt der Identifier auch die Priorität der Nachricht fest.

Mit der dann folgenden Akzeptanzprüfung stellen alle Stationen nach korrektem Empfang der Nachricht anhand des Identifiers fest, ob die empfangenen Daten für sie relevant sind oder nicht. Durch die inhaltsbezogene Adressierung wird eine hohe Flexibilität erreicht: Es lassen sich sehr einfach Stationen zum bestehenden CAN-Netz hinzufügen.

Außerdem ergibt sich die Möglichkeit des Multicasting: Eine Nachricht kann von mehreren Teilnehmern gleichzeitig empfangen und ausgewertet werden. Schaltbefehle, die von mehreren Steuergeräten als Information benötigt werden, können über das CAN-Netz so verteilt werden, dass nicht jedes Steuergerät einen eigenen Schaltbefehl benötigt.

### Kollisionsprüfung

Jeder Teilnehmer darf Daten ohne besondere Aufforderung durch irgendeinen Master verschicken. Wie bei Ethernet kann es dazu kommen, dass mehrere Teilnehmer gleichzeitig senden. Die Nachricht mit dem niedrigsten Identifier setzt sich am Bus durch.

Der Identifier mit der niedrigsten Binärzahl hat somit die höchste Priorität.

Den Vorgang zur Kollisionsprüfung über den Identifier nennt man „Bitweise Arbitrierung“. Entsprechend dem "Wired-And-Mechanismus", bei dem der dominante Zustand (logisch 0) den rezessiven Zustand (logisch 1) überschreibt, verlieren all diejenigen Knoten den Wettstreit um die Buszuteilung, die rezessiv senden, aber auf dem Bus dominant beobachten. Alle "Verlierer" werden automatisch zu Empfängern der Nachricht mit der höchsten Priorität und versuchen erst dann wieder zu senden, wenn der Bus frei wird.

Der CAN-Bus ist somit ein Bussystem mit bedarfsabhängiger Buszuteilung.

Auch gleichzeitige Buszugriffe mehrerer Knoten müssen immer zu einer eindeutigen Busvergabe führen. Durch das Verfahren der bitweisen Arbitrierung über die Identifier der zur Übertragung anstehenden Botschaften wird jede Kollision nach einer berechenbaren Zeit eindeutig aufgelöst: Im CAN Standard Format sind es maximal 13 Bitzeiten, im erweiterten Format sind es maximal 33 Bitzeiten.

### Schichten der CAN Software und CAN Hardware

Die einzelnen Aufgaben des CAN-Bus sind in sogenannten „Schichten“ (Layer) definiert.

- 1\. Bitübertragungsschicht (Physical Layer). Diese Schicht beschreibt die physikalischen Eigenschaften wie z.B. Stecker, Kabel, Signalpegel und die Darstellung eines Bits auf der Leitung.

- 2\. Übertragungsschicht (Transfer Layer)\
  Die Übertragungsschicht hat die Aufgabe, das spezifizierte Busprotokoll abzuarbeiten. Dazu gehören die Erzeugung eines Übertragungsrahmens (,‚Pakets"), die Anforderung des Busses mit der nötigen Erkennung des Buszustands (frei, belegt) und evtl. die Durch- bzw. Weiterführung des Zugriffs (dezentrale Buszuteilung). Dazu kommen die Aufgaben der Fehlererkennung und Fehleranzeige.

- 3\. Objektschicht (Object Layer)\
  Diese Schicht hat als Hauptaufgaben die Botschaftenverwaltung und Zustandsermittlung. Sie entscheidet, welche Botschaften momentan zu übertragen sind. Auf der Empfängerseite nimmt sie eine Botschaftenfilterung anhand der Kennung im Identifikationsfeld vor, d.h. eine Entscheidung, welche Botschaften vom Knoten akzeptiert werden müssen und welche nicht.

4\. Anwendungsschicht (CAN Application Layer CAL)\
In dieser Schicht werden die zu übertragenden Daten als Botschaften bereitgestellt und mit einer Kennung versehen, die eine inhaltsbezogene Adressierung ermöglicht. Durch die Wahl der Kennung wird jede Nachricht mit einer festgelegten Priorität versehen.
