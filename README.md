# Open 40 Hz Audio-Visual Entrainment Prototype (GENUS-Inspired)

An open-source ESP32-S3 hardware, firmware, and 3D-printed enclosure project that generates hardware-synchronized **40 Hz optical flicker** and **40 Hz gated 1 kHz audio** on a single master clock.

> **Important:** This is an experimental open-source hardware project, **not** a medical device or a validated clinical treatment. It has not been evaluated by any regulatory body and is not intended to diagnose, treat, cure, or prevent any disease. Read [SAFETY.md](SAFETY.md) before building or operating this device.

---

## Why This Project Exists

This device is an accessible, open-source hardware implementation inspired by **GENUS (Gamma Entrainment Using Sensory stimuli)**—a non-invasive research protocol pioneered at MIT's Picower Institute that uses synchronized **40 Hz light flicker and 40 Hz gated sound** to entrain gamma-band brain oscillations.

### What Recent Research Explores
While clinical research is ongoing and this DIY build is **not** a medical device, peer-reviewed studies and clinical trials over the last decade have investigated several promising areas for 40 Hz multisensory stimulation:

* **Cognitive Health & Neuroprotection:** Foundational studies demonstrated that 40 Hz visual and auditory stimulation recruits gamma oscillations and reduces Alzheimer's-related pathology in mouse models (Iaccarino et al., *Nature*, 2016; Martorell et al., *Cell*, 2019). Subsequent early-stage human trials reported that 1-hour daily synchronized 40 Hz audio-visual sessions were well tolerated and associated with reduced brain atrophy and stabilized cognitive/functional scores in mild Alzheimer's cohorts (Chan et al., *PLOS ONE*, 2022; Cimenser et al., *Frontiers in Systems Neuroscience*, 2021).
* **Pivotal Phase 3 Clinical Readout (Cognito Therapeutics HOPE Trial, Nov 2026):** Presented at the 2026 CTAD conference, the 12-month, sham-controlled HOPE study (N = 663) evaluated 1 hour/day of at-home synchronized 40 Hz audio-visual stimulation (*Spectris*) in mild-to-moderate Alzheimer's disease. While the trial **missed its primary endpoint** (iADMARS) across the combined mild-to-moderate population, a prespecified subgroup of participants with **mild Alzheimer's** (MMSE 21–28, n = 395) showed consistent favorable signals across all five clinical measures—including **56% slowing** of daily functional decline (ADCS-ADL, nominal *p* = 0.016) and **47% slowing** on a combined cognition-and-function scale (CDR-SB, nominal *p* = 0.004), corresponding to an exploratory estimate of roughly 5.3–5.6 months of delayed decline. Stronger effects were observed in a prespecified per-protocol analysis of highly adherent mild participants (≥70% compliance), though adherence-based analyses cannot establish causation. The intervention showed a favorable safety profile without the ARIA risk seen in anti-amyloid drugs; common side effects included headache and tinnitus, with seizures reported in 0.9% of active vs. 0.3% of sham participants.
* **Glymphatic Waste Clearance:** A 2024 *Nature* study (Murdock et al.) found that multisensory 40 Hz stimulation promotes cerebrospinal fluid influx and glymphatic clearance of amyloid through interneuron peptide signaling.
* **Sleep Consolidation & Adenosine Signaling:** A 2024 *Cell Research* study (Zhou et al.) identified that 40 Hz light flicker triggers an ENT2-mediated surge in cortical adenosine—a key driver of homeostatic sleep pressure—shortening sleep onset and improving sleep architecture in insomnia cohorts, aligning with sleep-consolidation improvements observed in earlier 40 Hz human trials.


### Why Build Dedicated Hardware?

Standard consumer devices (phones, computer monitors, smart bulbs, and Bluetooth speakers) break the core timing parameters used in research:

1. **Display Refresh Limits:** Standard 60 Hz screens cannot render a true $40.00\text{ Hz}$, $50\%$ duty-cycle, $100\%$ modulation-depth square wave without uneven frame pacing and aliasing.
2. **Audio Pipeline Latency:** OS audio stacks, Bluetooth headphones, and powered Active Noise Cancelling (ANC) DSP introduce $15\text{ to }150+\text{ ms}$ of unpredictable delay. Because a full 40 Hz cycle is only $25.0\text{ ms}$, even a $12.5\text{ ms}$ delay puts light and sound $180^\circ$ out of phase.
3. **Clock Drift:** Driving LEDs and audio from two separate hardware timers (such as LEDC PWM + I2S) causes their relative phase to shift randomly across power cycles and drift over a 60-minute session.

This build solves all three on low-cost, off-the-shelf hardware by driving a **12 V warm-white COB LED array** (via an IRLZ44N MOSFET) and a **1 kHz gated I2S audio stream** (via a PCM5102A DAC and MAX97220 headphone amplifier) from a **single ESP32-S3 I2S DMA master clock**, locking optical and audio onset to within $\le 0.5\text{ ms}$ when paired with passive wired headphones.

---

## System Architecture

* **Controller & UI:** Waveshare ESP32-S3 1.47-inch Touch Display running a touch UI (Ready, Running, Paused, Complete) with a 60-minute countdown timer on **Core 0**.
* **Single-Clock Sync Engine (Core 1):** A dedicated high-priority FreeRTOS task writes 48 kHz, 16-bit stereo I2S audio in **24-frame DMA chunks** ($0.5\text{ ms}$ per chunk; 50 chunks per $25.0\text{ ms}$ cycle; 25 ON / 25 OFF) and toggles **GPIO 4** digitally in the same loop.
* **Deterministic Phase Alignment:** A compile-time constant (`PIPELINE_OFFSET_CHUNKS`) compensates for the fixed I2S DMA + DAC pipeline delay in $0.5\text{ ms}$ steps, guaranteeing identical phase lock across every power cycle and pause/resume.

For the full Bill of Materials, pinout table, headphone requirements, and assembly checklist, see [HARDWARE_AND_ASSEMBLY.md](HARDWARE_AND_ASSEMBLY.md). Enclosure CAD files are located in [stl/](stl/).

---

## Build and Upload Firmware

> **Warning:** Always **unplug the 12 V DC barrel adapter** before connecting the Waveshare ESP32-S3 to your computer via USB-C. Connecting both simultaneously can cause ground-potential differences or back-feeding that damages the ESP32-S3's native USB transceiver.

Install [PlatformIO Core](https://platformio.org/install/cli) or the PlatformIO IDE extension, connect the isolated board over USB-C, and run:

```sh
pio run -e waveshare_esp32s3_touch_lcd_147
pio run -e waveshare_esp32s3_touch_lcd_147 -t upload
pio device monitor -b 115200
```

*Note: Pin assignments are specific to the Waveshare ESP32-S3 1.47-inch Touch Display (`waveshare_esp32s3_touch_lcd_147`).*

---

## Oscilloscope Bench Verification & Phase Calibration

Before closing the enclosure, verify electrical switching and audio-visual phase lock using a dual-channel oscilloscope (verified on this prototype using a **FNIRSI 2C53T**).

### Scope Setup & Grounding Warning

* **Common Ground Only:** The black alligator ground clips on CH1 and CH2 are internally tied together. **Only clip them to System Ground (GND).** Never clip a ground lead to the MOSFET Drain (Pin 2) or any positive rail.
* **Match Probe Attenuation:** Slide the physical switch on both probes to **`1X`** and verify both channels are set to **`1X`** in the scope menu.
* **Use DC Coupling:** Set both CH1 and CH2 to **`DC`** coupling (AC coupling at 40 Hz causes the flat top of the square wave to tilt/sag).

### Step-by-Step Verification Tests

#### Test 1: ESP32-S3 Optical Gate Drive (MOSFET Pin 1 / GPIO 4)
* **Connection:** CH1 probe tip to **MOSFET Pin 1 (Gate)** (or GPIO 4); CH1 ground clip to **System GND**.
* **Settings:** CH1 **`1.0V/Div`** (or `2.0V/Div`), **`DC`**, **`1X`**; Timebase **`5.0 ms/Div`**; Trigger **`CH1 Rising`**.
* **Pass Criteria:** Clean, flat-topped square wave swinging between $0\text{ V}$ and $\approx 3.3\text{ V}$ at **$40.00\text{ Hz}$** ($25.0\text{ ms}$ period / 5 divisions) and **$50\% \pm 1\%$ duty cycle**.

#### Test 2: MOSFET High-Power Switching (MOSFET Pin 2 / Drain)
* **Connection:** Move CH1 probe tip to **MOSFET Pin 2 (Drain)** (or the silver metal mounting tab); keep ground clip on **System GND**. *The 12 V COB LED strip must be connected and powered.*
* **Settings:** CH1 **`1.0V/Div` to `2.0V/Div`**, **`DC`**, **`1X`**; Timebase **`5.0 ms/Div`**.
* **Pass Criteria:** Inverted $40.00\text{ Hz}$ square wave pulling down to $\approx 0\text{ V}$ when the LED is ON and rising when OFF. *(Note: Because the 12 V COB strip has a forward voltage threshold of $\approx 8\text{ V}$, the Drain pin will typically swing between $0\text{ V}$ and $\approx 3.5\text{ to }4.5\text{ V}$ rather than a full $12\text{ V}$—this is normal.)*

#### Test 3: Gated Audio Carrier (3.5 mm Headphone Jack)
* **Connection:** CH2 probe tip to the **Tip** lug of the 3.5 mm jack (Left channel); CH2 ground clip to **System GND**.
* **Settings:** CH2 **`500 mV/Div`** (or `2.0V/Div`), **`DC`**, **`1X`**; Timebase **`5.0 ms/Div`**.
* **Pass Criteria:** Symmetrical $1\text{ kHz}$ sine-wave bursts spanning $12.5\text{ ms}$ (2.5 divisions) alternating with flat $0\text{ V}$ silence for $12.5\text{ ms}$, with no clipping or turn-on pops.

#### Test 4: Dual-Channel Phase Alignment & Repeatability
* **Connection:** **CH1** on **MOSFET Pin 1 (Gate)**; **CH2** on **3.5 mm Jack Tip**; both ground clips on **System GND**.
* **Settings:** Timebase **`2.0 ms/Div`** (then **`5.0 ms/Div`** for a full-cycle check); Trigger **`CH1 Rising`**.
* **Pass Criteria:**
  * The blue $1\text{ kHz}$ audio burst begins within **$\le 0.5\text{ ms}$** of the yellow CH1 rising edge and shuts off alongside the falling edge.
  * Power-cycle the device 3 times and toggle pause/resume: the phase offset must lock to the exact same position every time.
* **Tuning `PIPELINE_OFFSET_CHUNKS`:** Each increment of `1` shifts GPIO 4 by $0.5\text{ ms}$.
  * If CH2 (audio) starts *after* CH1 (LED rising edge), **increase** `PIPELINE_OFFSET_CHUNKS`.
  * If CH2 (audio) starts *before* CH1 (LED rising edge), **decrease** `PIPELINE_OFFSET_CHUNKS`.

### Verified Prototype Bench Results

Measured on the assembled perfboard prototype using a FNIRSI 2C53T oscilloscope (CH1 on MOSFET Gate, CH2 on 3.5 mm jack tip, `1X`, `DC`):
* **Frequency:** $40.00\text{ Hz}$
* **Duty Cycle:** $49.60\%$
* **Gate Drive Amplitude:** $3.67\text{ V}_{\text{p-p}}$
* **Audio Burst Amplitude:** $1.04\text{ V}_{\text{p-p}}$ ($1\text{ kHz}$ sine carrier)
* **Measured Phase Offset ($\Delta T$):** $\approx 0.35\text{ ms}$ (repeatable across multiple power cycles)

![Oscilloscope screenshot showing synchronized 40 Hz optical gate drive (yellow) and 1 kHz gated audio (blue)](assets/oscilloscope.jpg)
---

## Prototype Photos and Video

*Figure 1: Final Assembly*
![Open enclosure and light panel](assets/final.jpg)

*Figure 2: Close-up of the prototype electronics*
![Close-up of the prototype electronics](assets/finished-up-close.jpg)

Additional media: [breadboard prototype](assets/breadboard.jpg), [LED panel](assets/led-panel.jpg), and [slow-motion sync clip](assets/test-slowmo.mp4).

---

## Contributing

Contributions to firmware, schematics, enclosure CAD, and documentation are welcome. Before opening a pull request:
* Verify the firmware compiles cleanly with `pio run -e waveshare_esp32s3_touch_lcd_147`.
* For hardware or timing changes, update the BOM, pin map, and assembly notes together and include bench oscilloscope measurements (noting equipment and test conditions).
* Keep the experimental status clear and avoid unsupported medical claims.

---

## License

* **Firmware:** GNU GPL-3.0-or-later (see [LICENSE](LICENSE)).
* **CAD / Enclosure Files (`stl/`):** CERN-OHL-S-2.0 (see [stl/LICENSE](stl/LICENSE) and [stl/README.md](stl/README.md)).