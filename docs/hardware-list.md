# Hardware list: hand gesture sensor

Checklist for the first build in this repo: a hand gesture sensor, an IMU on the hand or wrist feeding a small model on the STM32F407 Discovery. Tick items off as they arrive and as the build comes together.

The local shopping trip is in `hardware-store-run.md`; the steps for building and testing the prototype are in `bringup-runbook.md`. Deferred items are not being bought yet. Status: `[ ]` still to buy, `[~]` ordered, `[x]` have it. Part names and specs are from memory: check specs and availability before buying.

## Already have

- [x] STM32F407G-DISC1 Discovery board
- [x] Kingst LA1010 logic analyzer
- [x] USB-serial adapter (UART console)
- [x] ADXL345 accelerometer breakout (accelerometer only, no gyroscope)
- [x] BMP280 breakout
- [x] SD card module

## Bench tools

- [x] Soldering station: Hakko FX888DX-010. Ordered 2026-12-03, arriving 2026-12-07
- [x] Multimeter: Klein Tools MM325. Ordered 2026-12-03, arriving 2026-12-07
- [x] Rosin-core solder, 0.6 to 0.8 mm
- [x] No-clean flux: the paste in the wick kit below. Ordered 2026-12-04, arriving 2026-12-06
- [x] Brass-wool tip cleaner and holder: comes with the Hakko
- [x] Flush cutters
- [x] Wire strippers, 22 to 26 AWG
- [x] Fine-tip tweezers
- [x] Helping hands or PCB vise
- [ ] Safety glasses
- [ ] Fume extractor or small fan
- [x] Solder wick: TOWOT 10 ft braid and flux paste kit. Ordered 2026-12-04, arriving 2026-12-06
- [x] Solder sucker
- [x] Isopropyl alcohol (90% or higher) and an old toothbrush, for cleaning flux off the joints
- [x] A few scrap perfboards to practice on: the other sizes in the ELEGOO kit

## Sensor and wiring

- [x] IMU breakout with accelerometer and gyroscope: NOYITO LSM6DS3, chosen over the LSM6DSOX on price and shipping. Ordered 2026-12-04, arriving 2026-12-06 or 2026-12-07. Power it from 3V3 and read WHO_AM_I at bring-up to confirm which chip variant it is
- [x] Two 2x25 female headers, 2.54 mm pitch (for the plug-on perfboard): Connectors Pro 25-pack. Ordered 2026-12-04, arriving 2026-12-06
- [x] Double-sided plated-through-hole perfboard, 2.54 mm pitch: ELEGOO 32-piece kit in five sizes, including the 7 x 9 cm board for the plug-on perfboard. Ordered 2026-12-06, delivery date not yet known
- [x] 1xN female sockets (6 to 8 pin) for the IMU and any other breakout: Ferwooh 20-pack of 40-pin strips, cut to length. Ordered 2026-12-04, arriving 2026-12-06
- [x] 24 AWG stranded silicone hookup wire, 6 colours: TUOFENG. Ordered 2026-12-04, arriving 2026-12-06
- [x] 10 uF and 0.1 uF capacitors for the 3V3 rail near the sockets: 10 uF electrolytic confirmed, ceramic disc marked 104 (0.1 uF)
- [x] Heat-shrink assortment
- [x] Kapton-type polyimide tape: ELEGOO multi-size pack. Ordered 2026-12-04, arriving 2026-12-06
- [x] Zip ties
- [ ] M3 standoffs and screws, brass or nylon (for mounting the Discovery)
- [ ] Deferred: JST-XH 2.54 mm pigtails, for an IMU that mounts apart from the board

## Power

- [ ] USB power bank with an always-on or low-current mode (many shut off at light loads)
- [ ] Short USB-A to mini-B cable (the Discovery's ST-LINK port)
- [ ] Deferred (2026-12-04), for a battery-powered build: 1S LiPo (500 to 1000 mAh, with a protection circuit) and a USB LiPo charger board; check the connector polarity before plugging in
- [ ] Deferred (2026-12-04): LiPo-safe bag or charging box

## Mount

- [ ] Wrist strap or velcro mount
- [x] ABS project box: Zulkit IP65, 6.22 x 3.54 x 2.36 in (about 158 x 90 x 60 mm). Ordered 2026-12-06, arriving 2026-12-08. The Discovery measures 97 x 67 mm, so a 100 x 68 mm box is too small; test-fit the board before drilling the cable hole or notch.

A rigid, repeatable mount means the model learns gestures, not wire flex.

## Build notes

- **Plug-on perfboard:** a perfboard with two female 2x25 headers underneath, matching the Discovery's P1 and P2 headers, so the IMU socket and wiring are soldered into one rigid piece that plugs on. Plug the headers onto the Discovery first, lay the perfboard over their solder tails and solder from the top; that keeps the spacing exact.
- Beep-test every joint and rail with the multimeter before powering.
- **Decision (2026-12-03):** the IMU is soldered to a plug-on perfboard instead of using loose Dupont wires. A contact working loose while the arm moves would look like gesture data in the training set.
