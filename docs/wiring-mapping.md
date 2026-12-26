# Wiring mapping
- 3V to + rail on breadboard
- GND to GND rail on breadboard
## SD Card
- 5V to VCC
- GND to GND on breadboard
- MISO to PB14
- MOSI to PB15
- SCK to PB13
- CS to PE4

## LSM6DS3
- 3V3 to 3V rail on breadboard
- GND to GND on breadboard
- SCL to PB6 (same breadboard column as the BMP280 SCL)
- SDA to PB7 (same breadboard column as the BMP280 SDA)
- CS to 3V rail on breadboard
- SA0 to GND on breadboard
- INT1 to PD1
- VIN, INT2, DCS, SCX and SDX unconnected

## ADXL345 (no longer used by the firmware)
- GND to GND on breadboard
- VCC to 3V rail on breadboard
- CS to PE2
- INT1 not connected (the PD1 wire moved to the LSM6DS3)
- SDO to PA6
- SDA to PA7
- SCL to PA5

## BMP280
- VCC to 3V rail on breadboard
- GND to GND on breadboard
- SCL to PB6
- SDA to PB7
- CSB to 3V rail on breadboard
- SDD to GND on breadboard

## USB-to-UART
- TX from USB to PA3
- RX from USB to PA2
- GND to GND on breaboard

## Header layout

Read from a photo of the board silkscreen; confirm against UM1472 before relying on it. Row 1 is the end nearest the ST-LINK mini-USB connector (the connector at the top). Outer is the column nearer the board edge, inner the column nearer the middle. P2 sits one row higher than P1, so P2 row 1 is level with the space just above P1 row 1.

| Row | P1 outer | P1 inner | P2 inner | P2 outer |
|---|---|---|---|---|
| 1 | GND | GND | GND | GND |
| 2 | VDD | VDD | 5V | 5V |
| 3 | GND | NRST | 3V | 3V |
| 4 | PC1 | PC0 | PH0 | PH1 |
| 5 | PC3 | PC2 | PC14 | PC15 |
| 6 | PA1 | PA0 | PE6 | PC13 |
| 7 | PA3 | PA2 | PE4 | PE5 |
| 8 | PA5 | PA4 | PE2 | PE3 |
| 9 | PA7 | PA6 | PE0 | PE1 |
| 10 | PC5 | PC4 | PB8 | PB9 |
| 11 | PB1 | PB0 | BOOT0 | VDD |
| 12 | GND | PB2 | PB6 | PB7 |
| 13 | PE7 | PE8 | PB4 | PB5 |
| 14 | PE9 | PE10 | PD7 | PB3 |
| 15 | PE11 | PE12 | PD5 | PD6 |
| 16 | PE13 | PE14 | PD3 | PD4 |
| 17 | PE15 | PB10 | PD1 | PD2 |
| 18 | PB11 | PB12 | PC12 | PD0 |
| 19 | PB13 | PB14 | PC10 | PC11 |
| 20 | PB15 | PD8 | PA14 | PA15 |
| 21 | PD9 | PD10 | PA10 | PA13 |
| 22 | PD11 | PD12 | PA8 | PA9 |
| 23 | PD13 | PD14 | PC8 | PC9 |
| 24 | PD15 | NC | PC6 | PC7 |
| 25 | GND | GND | GND | GND |

### Index by port

Location is header, column (o outer, i inner) and row, for example `P2i12` is P2 inner column, row 12.

- **PA:** PA0 P1i6, PA1 P1o6, PA2 P1i7, PA3 P1o7, PA4 P1i8, PA5 P1o8, PA6 P1i9, PA7 P1o9, PA8 P2i22, PA9 P2o22, PA10 P2i21, PA13 P2o21, PA14 P2i20, PA15 P2o20
- **PB:** PB0 P1i11, PB1 P1o11, PB2 P1i12, PB3 P2o14, PB4 P2i13, PB5 P2o13, PB6 P2i12, PB7 P2o12, PB8 P2i10, PB9 P2o10, PB10 P1i17, PB11 P1o18, PB12 P1i18, PB13 P1o19, PB14 P1i19, PB15 P1o20
- **PC:** PC0 P1i4, PC1 P1o4, PC2 P1i5, PC3 P1o5, PC4 P1i10, PC5 P1o10, PC6 P2i24, PC7 P2o24, PC8 P2i23, PC9 P2o23, PC10 P2i19, PC11 P2o19, PC12 P2i18, PC13 P2o6, PC14 P2i5, PC15 P2o5
- **PD:** PD0 P2o18, PD1 P2i17, PD2 P2o17, PD3 P2i16, PD4 P2o16, PD5 P2i15, PD6 P2o15, PD7 P2i14, PD8 P1i20, PD9 P1o21, PD10 P1i21, PD11 P1o22, PD12 P1i22, PD13 P1o23, PD14 P1i23, PD15 P1o24
- **PE:** PE0 P2i9, PE1 P2o9, PE2 P2i8, PE3 P2o8, PE4 P2i7, PE5 P2o7, PE6 P2i6, PE7 P1o13, PE8 P1i13, PE9 P1o14, PE10 P1i14, PE11 P1o15, PE12 P1i15, PE13 P1o16, PE14 P1i16, PE15 P1o17
- **PH:** PH0 P2i4, PH1 P2o4
- **Other:** NRST P1i3, BOOT0 P2i11, NC P1i24, 3V P2i3 P2o3, 5V P2i2 P2o2, VDD P1o2 P1i2 P2o11
- **GND:** P1o1, P1i1, P1o3, P1o12, P1o25, P1i25, P2i1, P2o1, P2i25, P2o25
