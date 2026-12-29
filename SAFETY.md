# Safety and Intended Use

This repository documents an experimental open-source electronics prototype. **It is not a medical device**, has not been clinically or regulatorily evaluated, and is not intended to diagnose, treat, cure, or prevent Alzheimer's disease, insomnia, or any other medical condition. Do not rely on it as a substitute for professional medical advice or care.

---

## Photosensitive Epilepsy & Neurological Warning

* **Seizure Risk:** Flashing lights at any frequency—including 40 Hz—can trigger seizures in individuals with photosensitive epilepsy or a history of seizure disorders. Do not use this device if you have a personal or family history of epilepsy or light-triggered seizures.
* **Stop Immediately on Discomfort:** Discontinue use immediately if you experience headache, eye strain, dizziness, nausea, visual disturbances, or disorientation.

---

## Comfort & Operational Guardrails

If you choose to experiment with your own build, follow the operational parameters used in published human 40 Hz protocols to minimize eye strain and motion-sickness-like discomfort:

* **Keep Ambient Room Lights On:** Never use a 40 Hz light panel in a pitch-dark room. Normal ambient room lighting ($\ge 150\text{ to }200\text{ lux}$) prevents dark adaptation and reduces harsh retinal contrast.
* **Moderate Eye-Level Brightness:** Position the diffused panel at a comfortable viewing distance (typically 50–60 cm) so eye-level illuminance sits around **$80\text{ to }150\text{ lux}$**.
* **Keep Gaze Steady:** Maintain a relaxed, steady gaze toward the diffuser panel. Rapidly scanning your eyes across a 40 Hz lit room creates stroboscopic "phantom array" artifacts that can trigger mild nausea.
* **Safe Audio Volume:** Calibrate the MAX97220 volume potentiometer to a comfortable conversational level ($\approx 60\text{ to }65\text{ dBA}$). Excessive volume can cause hearing damage and middle-ear fatigue.
* **Use Passive Wired Headphones:** Avoid Bluetooth or powered Active Noise Cancelling (ANC) modes, which break audio-visual phase sync and can cause earcup pressure discomfort.

---

## Electrical & Bench Safety

* **Never Connect 12 V Power and PC USB-C Simultaneously:** Always unplug the 12 V barrel adapter before flashing the Waveshare ESP32-S3 over USB-C. Ground-potential differences or back-feeding into `VBUS` can permanently damage the ESP32-S3's native USB transceiver or your computer's USB port.
* **Proper LED Driver Required:** Never connect a 12 V LED strip directly to an ESP32 GPIO pin. Always switch the LED load through the IRLZ44N MOSFET with a $100\text{ }\Omega$ gate resistor and $10\text{ k}\Omega$ pull-down resistor.
* **Thermal & Unattended Operation:** Mount the COB LED strips to the aluminum backplate for heat dissipation, verify component temperatures during initial bench runs, and keep the device unplugged when unattended.