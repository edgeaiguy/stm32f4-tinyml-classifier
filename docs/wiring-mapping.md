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