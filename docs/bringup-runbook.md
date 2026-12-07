# Bring-up runbook: hand gesture sensor prototype

Steps to take the prototype from loose parts to a verified, mounted build ready for data collection: an IMU (and the SD module) on a plug-on perfboard, running on the STM32F407 Discovery from a power bank. Parts are tracked in `hardware-list.md`; the store trip is in `hardware-store-run.md`.

Register values, addresses and part behaviour below are from memory: confirm them against the datasheets before relying on them. Fill in the results table at the end as you go.

## Ground rules

- Power off and unplug USB before you plug or unplug the perfboard or any module.
- Safety glasses on while soldering, fan on, and wash your hands after handling leaded solder.
- Beep-test before you power anything new. Most bring-up failures are a short or a missing wire, and a meter finds both in seconds.
- Change one thing at a time. If a test fails, go back to the last passing step.
- Never wire a module's supply to the Discovery's 5V pad unless that module is documented for 5 V. The IMU runs from 3V3.

## 1. Bench setup and baseline

1. **Meter check.** Touch the probes together in continuity mode: it should beep and read close to 0 Ω. Clip across a resistor you know to see a sensible reading.
2. **Iron.** Set the Hakko to about 330 °C for Sn60/Pb40 solder (about 350 °C for lead-free). Tin the tip, wipe it on the brass wool that comes with the station, and re-tin before you put it back in the stand.
3. **Baseline firmware.** Before any new hardware, confirm the current build still works on the existing setup:
   - Connect the USB-serial adapter: Discovery PA2 (TX) to adapter RX, PA3 (RX) to adapter TX, and a shared ground. Leave the adapter's power pin unconnected. Open the console at 115200 8N1.
   - Flash with `make flash` (OpenOCD over the ST-LINK port).
   - Expect the bring-up lines: BMP280 ID 0x58, ADXL345 DEVID 0xE5, the SD card type, `bring-up done`.

Pass: all three prints match. This is your known-good reference for every later step.

## 2. Throwaway-board tests

Do these on a scrap perfboard from the ELEGOO kit (any size other than the 7 x 9 cm one) before touching the real board. The goal is to find out what is wrong with your technique, your parts or the IMU while a mistake costs nothing.

Materials: scrap perfboard, spare 2x25 header and spare 1xN socket strips, 24 AWG silicone wire, the LSM6DS3 breakout and its loose header pins, the multimeter.

| Test | What to do | Pass |
|---|---|---|
| **T1 Joints** | Solder about 20 joints: a short socket strip and a few header pins. Hold the iron on pad and pin together for 1 to 3 s, feed solder to the joint (not the tip), remove the solder, then the iron. | Each joint is shiny with a small concave cone, wets both pad and pin, no blobs or bridges. No pad lifts. |
| **T2 Cut and fit** | Cut a 1x8 socket from the 40-pin strip with the flush cutters (the cut costs you one pin position). Solder the loose header pins onto the IMU breakout, with the breakout's pins on the same side that plugs into the socket. Solder the 1x8 socket to the scrap board and plug the IMU in. | The IMU seats fully with light force, sits level and the plastic is not cracked. |
| **T3 Wiring** | Strip 2 to 3 mm of 24 AWG wire, tin the ends, and wire the socket to six points on the scrap board: 3V3, GND, SCL, SDA, CS tied to 3V3 (I2C mode), SDO tied to GND (address 0x6A). Read the breakout's silkscreen: names vary (SCL/SCK, SDA/SDI, SDO/SA0, CS). Add the 10 µF and 0.1 µF capacitors across 3V3 and GND next to the socket. Strain-relieve with heat-shrink. | Each joint passes a gentle tug. Wires are short and flat to the board. |
| **T4 Beep tests** | Unpowered. Check continuity along each intended connection. Check that no two neighbouring pads beep. Measure 3V3 to GND. | Every intended path beeps. No stray beeps. 3V3 to GND does not read near 0 Ω (it may climb slowly as the capacitors charge). |
| **T5 IMU alive** | Link the scrap board to the Discovery with your existing Dupont jumpers (temporary, the point is the joints and the part): 3V3 to the 3V pad, GND to GND, SCL to PB6, SDA to PB7. Add the check below to `init_task`, flash, and open the console. | The console prints `IMU at 0x6A` (or 0x6B) and a WHO_AM_I value. From memory, 0x69 is the LSM6DS3 and 0x6A is the LSM6DS3TR-C; either is fine, but note which one you have. |
| **T6 Wiggle soak** | Run the soak below for 60 s with the board sitting still, then again while you flex the scrap board, tug each wire lightly and tap the IMU. | 0 bad reads both times and recoveries stay at +0. |

### Temporary firmware check (T5, T6)

Add this to `Src/app/init_task.c` and call `imu_whoami_check()` right after `bmp280_bringup()`. The other tasks have not started at that point, so nothing else is using the I2C bus. `i2c_read_register` takes a 7-bit address and returns 0 on success. Remove or replace it once there is an IMU driver.

```c
#define IMU_WHOAMI_REG 0x0F

/* Temporary bring-up check. Tries both possible addresses (SDO low or high). */
static uint8_t imu_addr, imu_id;

static void imu_whoami_check(void) {
    static const uint8_t addrs[] = { 0x6A, 0x6B };
    for (unsigned i = 0; i < sizeof addrs; i++) {
        uint8_t id = 0;
        if (i2c_read_register(addrs[i], IMU_WHOAMI_REG, &id) == 0) {
            imu_addr = addrs[i];
            imu_id = id;
            console_printf("IMU at 0x%02X: WHO_AM_I 0x%02X\r\n", imu_addr, id);
            i2c_clear_fault();
            return;
        }
    }
    console_printf("IMU: no ACK at 0x6A or 0x6B - check power, SDA/SCL, SDO, CS\r\n");
    i2c_clear_fault();
}

/* 6000 reads at 10 ms is 60 s. Call it after imu_whoami_check(). */
static void imu_soak(void) {
    uint32_t bad = 0, rec0 = i2c_recoveries();
    for (int i = 0; i < 6000; i++) {
        uint8_t id = 0;
        if (i2c_read_register(imu_addr, IMU_WHOAMI_REG, &id) != 0 || id != imu_id) bad++;
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    console_printf("IMU soak: %lu bad of 6000, recoveries +%lu\r\n",
                   (unsigned long)bad, (unsigned long)(i2c_recoveries() - rec0));
}
```

Pass T1 to T6 before you build the real board. If T5 fails, see the troubleshooting table: the fix is cheap here and expensive later.

## 3. Decisions before the real build

Settle these and write them in the pin map below before you solder anything to the 7 x 9 cm board.

1. **What goes on the plug-on perfboard.** The IMU, always. The SD module too if you want to log untethered: it is the next wire most likely to shake loose. The ADXL345 and BMP280 are optional. Check whether your SD module needs 5 V or 3.3 V and use what the existing setup uses.
2. **Which bus the IMU uses.** The I2C1 driver and bring-up already exist (PB6 SCL, PB7 SDA, 100 kHz, shared with the BMP280 at 0x76, no address clash). A 12-byte accel plus gyro burst is about 15 bytes on the wire, roughly 1.4 ms at 100 kHz, so about 14% of the bus, and of the CPU since the driver polls, at 104 Hz. That is fine for gestures; revisit SPI1 (PA5/PA6/PA7 plus a new chip select) if you need much higher rates. These are estimates, so measure them. Record the decision in the repo.
3. **IMU orientation.** Pick which way the IMU's X and Y axes point relative to the wrist and mark it on the perfboard. The training data depends on a fixed orientation.
4. **Pad positions.** Look up the P1 and P2 pin for each signal in the Discovery user manual (UM1472) and fill the pin map. Mark them on the board with a marker.

### Pin map (fill in)

| Signal | Discovery pin | P1/P2 position | Wire colour |
|---|---|---|---|
| 3V3 | | | |
| GND | | | |
| IMU SCL | PB6 | | |
| IMU SDA | PB7 | | |
| IMU CS (tie to 3V3) | | | |
| IMU SDO (tie to GND) | | | |
| SD SCK / MISO / MOSI | PB13 / PB14 / PB15 | | |
| SD CS | PE4 | | |

## 4. Build the plug-on perfboard

1. **Measure first.** The Discovery is 97 x 67 mm. Measure the outside span of the two header rows (about 58 mm from memory) and the header length (63.5 mm for 25 positions). The 7 x 9 cm board needs a few millimetres of margin around both; if you do not have it, stop and get a bigger board.
2. **Plug the headers onto the Discovery first.** Put both female 2x25 headers on P1 and P2, sockets down, then lay the perfboard over the solder tails, long side along the headers. It should rest flat on the header tops. This keeps the spacing exact.
3. **Tack the corners.** Solder one pin at each corner of each header, check the board is square and flat, and re-heat to adjust if not. Then solder the pins you wire to, and as many more as you want for rigidity.
4. **Rock the board off evenly**, pressing out on both ends rather than prying one side, and plug it back on three times. It should come off and go on without binding.
5. **Mount the sockets** for the IMU (and SD module) in the planned spots. Keep tall parts clear of where the box lid will sit.
6. **Wire power and ground first**, then signals, one colour per signal as in the pin map. Keep runs short. Add the 10 µF and 0.1 µF capacitors across 3V3 and GND next to the IMU socket.
7. **Clean the flux** with isopropyl alcohol and a brush, let it dry, and look at every joint under bright light or your phone's macro camera.

## 5. Power-up sequence

Do it in this order and stop at the first failure.

1. **Unpowered beep test, IMU and SD module out.** Every wire beeps from header pad to socket pin. No beeps between neighbouring pads. 3V3 to GND is not near 0 Ω. SCL to SDA is not near 0 Ω.
2. **Powered, modules out.** Plug the perfboard on, power over the ST-LINK USB port, and measure the 3V3 pad at the IMU socket (about 3.3 V) and GND. Nothing should be warm after 30 s.
3. **Add the IMU.** Power off, plug the IMU in, power on, read the console. Expect `IMU at 0x6A: WHO_AM_I ...`.
4. **Add the SD module.** Power off, plug it in, power on. Expect the same SD bring-up lines as the baseline.

## 6. Tests on the real prototype

| Test | What to do | Pass |
|---|---|---|
| **R1 Identity** | Reset five times and read the WHO_AM_I line each time. | Same value every time, same value you saw on the scrap board. |
| **R2 Soak** | Run `imu_soak` (60 s) with the board still. | 0 bad of 6000, no recoveries. |
| **R3 Wiggle** | Run the soak again while you flex the assembly, tap the IMU, twist the perfboard slightly and tug each wire. | 0 bad, no recoveries. Any failure: suspect a cold joint or a socket pin not seated. |
| **R4 Static data** | Once the IMU is configured (from memory: write 0x40 to CTRL1_XL at 0x10 and CTRL2_G at 0x11 for 104 Hz, then burst-read 12 bytes from OUTX_L_G at 0x22), keep it flat and still. | Accelerometer magnitude is about 1 g (about 16,400 LSB at the +/-2 g range, within a few percent), with the gravity on the axis pointing down. Gyro readings are near zero and steady. Rotate it and the right axis moves. |
| **R5 Power bank** | Power over the ST-LINK port from the bank, watch the console through the USB-serial adapter (TX, RX and ground only). Run for 30 minutes. | No shutoff, no reset. If the bank shuts off, use its low-current or always-on mode, or another bank. |
| **R6 Box fit** | When the box arrives, test-fit the whole assembly before drilling: board on standoffs, perfboard on, IMU in, cable plugged in. Mark the cable hole or notch from the plug's real position. Drill, deburr, mount, close the lid. | Everything fits with the lid on, the cable is not bent sharply, and nothing touches the lid. |
| **R7 Box soak** | Repeat R2 and R3 with the assembly in the box. | 0 bad, nothing warm. |

## 7. Troubleshooting

| Symptom | Likely cause | Check |
|---|---|---|
| No ACK at 0x6A or 0x6B | No power, wrong pins, or the module is in SPI mode | Measure 3V3 at the IMU pins. Check SDA and SCL are not swapped. Tie CS to 3V3. |
| WHO_AM_I reads 0x00 or 0xFF | Bus floating or stuck | Check SDA/SCL joints. `i2c recoveries` rising means the bus is being cleared. |
| WHO_AM_I is not 0x69 or 0x6A | A different chip or a clone | Compare the marking on the chip with the listing. Check the datasheet value for what you have. |
| Works on the bench, fails when moved | Cold joint, or a pin not seated in its socket | Reflow the suspect joint. Press the IMU home. Look at the sockets under light. |
| Resets or brown-out on plugging in | A short between rails | Unplug. Beep 3V3 to GND and 3V3 to 5V. Look for a solder bridge. |
| SD init fails after the new board | SD module supply, CS, or MISO interference | Compare against the baseline. Check the module's voltage and the CS wire to PE4. |
| Does not run from the power bank | The bank shut off at the light load | Use the low-current or always-on mode, or another bank. |
| Console is garbled | Wrong baud or TX/RX swapped | 115200 8N1. Swap the two adapter wires. |

## 8. Results

Fill in as you go.

| Date | Test | Result | Notes |
|---|---|---|---|
| | Baseline (section 1) | | |
| | T1 to T6 (throwaway board) | | |
| | R1 Identity | | |
| | R2 Soak | | |
| | R3 Wiggle | | |
| | R4 Static data | | |
| | R5 Power bank | | |
| | R6 Box fit | | |
| | R7 Box soak | | |

Done when R1 to R7 all pass. Then tick the items in `hardware-list.md` and the prototype is ready for data collection.
