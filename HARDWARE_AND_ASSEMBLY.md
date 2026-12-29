# Hardware, Bill of Materials & Assembly Guide

This document consolidates the Bill of Materials, firmware pinout, headphone requirements, point-to-point wiring matrix, and bench assembly checklist for the 40 Hz audio-visual prototype.

---

## Bill of Materials (BOM)

| # | Qty | Part | Specifications / Notes | Reference Link |
| --- | :-: | --- | --- | --- |
| 1 | 1 | Waveshare ESP32-S3 1.47" Touch Display | 172 x 320 ST7789 LCD, 240 MHz dual-core LX7 | [AliExpress](https://www.aliexpress.us/item/3256808828474099.html) |
| 2 | 1 | PCM5102A I2S DAC Module | GY-PCM5102 breakout | [AliExpress](https://www.aliexpress.us/item/3256807526521909.html) |
| 3 | 1 | MAX97220 Headphone Amplifier Board | 5 V DirectDrive amp (drives 3.5 mm jack) | [Amazon](https://www.amazon.com/dp/B0GY7M5TTG) |
| 4 | 1 | 3.5 mm TRS Audio Socket | Vertical 3-pin panel/board jack (sold in 10-pack) | [Amazon](https://www.amazon.com/dp/B0FQ313BLT) |
| 5 | 1 | IRLZ44N Logic-Level N-Channel MOSFET | Low-side 12 V LED switch (sold in 12-pack) | [Amazon](https://www.amazon.com/dp/B0FPQC8SV8) |
| 6 | 1 | MP1584EN DC-DC Buck Converter | Fixed 5 V output option (steps 12 V down to 5 V) | [AliExpress](https://www.aliexpress.us/item/3256805834133420.html) |
| 7 | 1 | Panel-Mount DC Barrel Jack | **5.5 x 2.5 mm** option (sold in 5-pack) | [AliExpress](https://www.aliexpress.us/item/3256810490334553.html) |
| 8 | 1 | 12 V DC Power Adapter | 3 A rating, **5.5 x 2.5 mm** center-positive plug | [Amazon](https://www.amazon.com/dp/B07VQGHSWY) |
| 9 | 1 | Electrolytic / Solid Capacitor | $25\text{ V}$, $1000\text{ }\mu\text{F}$ (10 x 13 mm) bulk decoupling on 12 V rail | [AliExpress](https://www.aliexpress.us/item/3256809386334691.html) |
| 10 | 2 | Metal-Film Resistors ($1/4\text{ W}$, $1\%$) | $1 \times 100\text{ }\Omega$ (MOSFET gate series) and $1 \times 10\text{ k}\Omega$ (gate pull-down) | [Amazon](https://www.amazon.com/dp/B0FT362FV2) |
| 11 | 1 m | 12 V COB LED Strip | Warm white (3000K), cut into four parallel 25 cm segments | [AliExpress](https://www.aliexpress.us/item/3256809964296455.html) |
| 12 | 1 | 6061-T651 Aluminum Sheet | 12 x 12 x 1/16 in (LED heatsink / backplate) | [Amazon](https://www.amazon.com/dp/B0BRD5JPF8) |
| 13 | 1 | Milky White Translucent Cast Acrylic | 8 x 12 x 1/8 in diffuser sheet (sold in 2-pack) | [Amazon](https://www.amazon.com/dp/B0DXZSPRBT) |
| 14 | 1 | **Passive Wired Over-Ear Headphones** | *User-supplied — see headphone note below* | — |

*Supplier links are provided for reference only and may change over time. Always verify pinouts and polarity before applying power.*

---

## Critical Headphone Requirement

Use **passive wired over-ear headphones** (no Bluetooth, and if using an ANC model such as Bose QuietComfort, **switch headphone power OFF** so it operates in passive wired mode).

* **Why no Bluetooth or powered ANC?** Bluetooth codecs and active ANC DSP circuits introduce $15\text{ to }150+\text{ ms}$ of audio latency—breaking the $\le 0.5\text{ ms}$ audio-visual phase lock. Additionally, active ANC feedback microphones reacting to relentless 40 Hz pulses can create earcup "cabin pressure" that triggers dizziness or nausea.
* **Why not bone-conduction headphones?** Direct mechanical 40 Hz vibration through the temporal bone can stimulate the inner-ear vestibular organs (saccule/utricle), causing motion-sickness-like queasiness.

---

## Firmware Pinout & Interface Map

These assignments are hard-coded for the Waveshare ESP32-S3 1.47-inch Touch Display:

| Subsystem | Pin Assignments | Notes |
| --- | --- | --- |
| **I2S Audio (PCM5102A)** | BCLK: `GPIO 1` (Pin 6), WS/LRCK: `GPIO 2` (Pin 7), DIN: `GPIO 3` (Pin 8) | 48 kHz, 16-bit stereo; common GND required |
| **Optical Control (IRLZ44N)** | `I2S_SYNCED_LIGHT_OUT`: `GPIO 4` (Pin 9) | I2S-paced 40.0 Hz digital output (no LEDC PWM); connect via $100\text{ }\Omega$ series resistor with $10\text{ k}\Omega$ pull-down to GND. **Never drive LEDs directly from GPIO 4.** |
| **ST7789 Display (Onboard)** | SCLK: `38`, MOSI: `39`, DC: `45`, CS: `21`, RST: `40`, BL: `46` | Internal to Waveshare board |
| **Touch Controller (Onboard)** | I2C SDA: `42`, SCL: `41`, RST: `47` (Addr `0x63`) | Internal to Waveshare board |

---

## Circuit Diagram Reference
![Circuit Diagram](assets/circuit_diagram.jpg)

## Point-to-Point Wiring Matrix

### 1. Power Distribution (12 V Main Rail & 5 V Logic/Audio Rail)

| Source / From | Destination / To | Signal / Rail | Wire & Build Notes |
| --- | --- | --- | --- |
| 5.5 x 2.5 mm DC Barrel Jack (`+` Center Pin) | 12 V Power Bus / Perfboard `+12V` | `+12V_IN` | 20–22 AWG; verify center-positive polarity before powering |
| 5.5 x 2.5 mm DC Barrel Jack (`-` Outer Sleeve) | Common System Ground (`GND`) | `GND` | 20–22 AWG; star-ground reference for all modules |
| 1000 µF, 25 V Capacitor (`+` Long Lead) | `+12V` Bus | Bulk Decoupling | Place close to the 12 V input / MOSFET stage to absorb 40 Hz switching transients |
| 1000 µF, 25 V Capacitor (`-` Striped Lead) | Common `GND` | `GND` | Observe polarity |
| `+12V` Bus | MP1584EN Buck Converter (`IN+`) | `+12V_IN` | 22 AWG |
| Common `GND` | MP1584EN Buck Converter (`IN-`) | `GND` | 22 AWG |
| MP1584EN Buck Converter (`OUT+`) | 5 V Logic/Audio Bus (`+5V`) | `+5V_OUT` | Verify clean `5.0 V` with a multimeter before connecting downstream boards |
| MP1584EN Buck Converter (`OUT-`) | Common `GND` | `GND` | Ties 5 V return to common system ground |
| `+5V` Bus | Waveshare ESP32-S3 Pin 1 (`VBUS`) | `+5V` | **Unplug 12 V adapter before connecting USB-C to a PC** |
| Common `GND` | Waveshare ESP32-S3 Pin 2 (`GND`) | `GND` | Required common reference for I2S and MOSFET gate drive |

### 2. Optical / MOSFET Driver Stage (40 Hz Low-Side Switch)

| Source / From | Destination / To | Signal / Rail | Wire & Build Notes |
| --- | --- | --- | --- |
| Waveshare ESP32-S3 Pin 9 (`GPIO 4`) | $100\text{ }\Omega$ Resistor (Leg 1) | `I2S_SYNCED_LIGHT_OUT` | I2S-paced 40.0 Hz digital output (no LEDC); 5-band code: **Brown-Black-Black-Black-Brown** |
| $100\text{ }\Omega$ Resistor (Leg 2) | IRLZ44N MOSFET Pin 1 (`Gate`) | Gate Drive | Limits inrush current into MOSFET gate capacitance |
| IRLZ44N MOSFET Pin 1 (`Gate`) | $10\text{ k}\Omega$ Resistor (Leg 1) | Gate Pull-Down | 5-band code: **Brown-Black-Black-Red-Brown** |
| $10\text{ k}\Omega$ Resistor (Leg 2) | Common `GND` | `GND` | Keeps LEDs firmly OFF during ESP32 boot/reset |
| `+12V` Bus | 12 V COB LED Strip (`+` Pad) | `+12V_LED` | 20–22 AWG; four 25 cm COB segments wired in parallel on the aluminum backplate |
| 12 V COB LED Strip (`-` Pad) | IRLZ44N MOSFET Pin 2 (`Drain`) | Switched Return | 20–22 AWG; internally connected to the MOSFET's silver metal tab |
| IRLZ44N MOSFET Pin 3 (`Source`) | Common `GND` | `GND` | 20–22 AWG; keep return path short and solid to minimize ground bounce |

### 3. I2S Digital Audio (ESP32-S3 to PCM5102A DAC)

| Source / From | Destination / To | Signal / Rail | Wire & Build Notes |
| --- | --- | --- | --- |
| `+5V` Bus | PCM5102A (`VIN`) | `+5V` | Uses the module's onboard 3.3 V regulator |
| Common `GND` | PCM5102A (`GND`) | `GND` | Common digital ground |
| Waveshare ESP32-S3 Pin 6 (`GPIO 1`) | PCM5102A (`BCK`) | I2S Bit Clock | Keep I2S wires short and away from the 12 V LED switching lines |
| Waveshare ESP32-S3 Pin 7 (`GPIO 2`) | PCM5102A (`LCK` / `WS`) | I2S Word Select | 48 kHz frame clock |
| Waveshare ESP32-S3 Pin 8 (`GPIO 3`) | PCM5102A (`DIN`) | I2S Data Out | 16-bit stereo gated 1 kHz sine stream |
| PCM5102A (`SCK`) | Common `GND` | System Clock | **Required:** Tying `SCK` to `GND` enables the PCM5102A's internal PLL clock generation |
| PCM5102A (`A3V3` / `3.3V`) | *No Connection (NC)* | — | Leave unconnected |

### 4. Analog Audio Output (PCM5102A to MAX97220 Amp & 3.5 mm Jack)

| Source / From | Destination / To | Signal / Rail | Wire & Build Notes |
| --- | --- | --- | --- |
| `+5V` Bus | MAX97220 (`VDD` / `5V`) | `+5V` | 5 V DirectDrive supply |
| Common `GND` | MAX97220 (`GND`) | `GND` | Common audio ground |
| PCM5102A (`LOUT` / Left Out) | MAX97220 (`INL` / Left In) | Line-Level Left | Use twisted 26 AWG wire with GND to minimize 40 Hz switching hum |
| PCM5102A (`ROUT` / Right Out) | MAX97220 (`INR` / Right In) | Line-Level Right | Use twisted 26 AWG wire with GND |
| PCM5102A (`AGND`) | MAX97220 (`GND`) | Audio Ground | Reference between DAC and amp |
| MAX97220 (`OUTL` / Left Out) | 3.5 mm TRS Jack (`Tip` Lug) | Headphone Left | Typically the shortest lug on a vertical 3-pin TRS jack |
| MAX97220 (`OUTR` / Right Out) | 3.5 mm TRS Jack (`Ring` Lug) | Headphone Right | Typically the middle lug |
| MAX97220 (`GND`) | 3.5 mm TRS Jack (`Sleeve` Lug) | Headphone Ground | Typically the longest / barrel lug |

---

## Assembly & First Power-On Checklist

### 1. Pre-Assembly Checks
- [ ] Confirm the **5.5 x 2.5 mm** DC barrel jack matches your 12 V 3 A power adapter and verify **center-positive** polarity with a multimeter.
- [ ] Mount the four 25 cm 12 V COB LED segments in parallel onto the 6061 aluminum backplate for thermal dissipation, ensuring no exposed solder pads short against the aluminum.
- [ ] Verify the MP1584EN buck converter outputs a clean **5.0 V** before connecting it to the ESP32-S3 `VBUS`, PCM5102A, or MAX97220.

### 2. Firmware Upload (Isolated Board)
- [ ] **Unplug the 12 V barrel adapter** before connecting USB-C to your computer.
- [ ] Flash the firmware using `pio run -e waveshare_esp32s3_touch_lcd_147 -t upload` and verify startup logs at `115200` baud.
- [ ] Unplug USB-C before reconnecting the 12 V power supply.

### 3. First Power-On & Bench Verification
- [ ] Confirm common ground continuity across the 12 V rail, 5 V buck converter, ESP32-S3, MOSFET Source (Pin 3), PCM5102A, and MAX97220.
- [ ] Power on via the 12 V barrel jack and confirm the Waveshare touch display boots cleanly to the Ready screen.
- [ ] Run the four oscilloscope checks in [README.md](README.md#oscilloscope-bench-verification--phase-calibration) to verify $40.00\text{ Hz}$ switching, $50\%$ duty cycle, clean $1\text{ kHz}$ audio bursts, and $\le 0.5\text{ ms}$ phase lock across restarts.
- [ ] Confirm pause, resume, and 60-minute completion cleanly turn both GPIO 4 (LEDs) and the audio output OFF.
- [ ] Check MOSFET, buck converter, and aluminum backplate temperatures after 15 minutes of continuous operation before sealing the enclosure.