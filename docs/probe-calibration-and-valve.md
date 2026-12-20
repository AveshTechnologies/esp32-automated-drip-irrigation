# Capacitive Soil Probe Calibration & Solenoid Flyback Protection

## 2-Point Soil Moisture Calibration
1. Hold the capacitive probe dry in open air and record the raw ESP32 ADC value (`DRY_VAL`, typically ~2900–3200).
2. Submerge ONLY the sensing blade (keep the top PCB electronics dry!) in a glass of water and record `WET_VAL` (typically ~1200–1450).
3. Update `DRY_VAL` and `WET_VAL` in `firmware/esp32_weather_drip_irrigation.ino`.

## Preventing ESP32 Reboots When Switching 12V Solenoids
- Always place a **1N4007 flyback diode** directly across the 12V solenoid valve terminals (cathode stripe to `+12V`, anode to `GND`).
- Power the ESP32 through a clean 5V buck converter (`LM2596` / `MP1584`) decoupled with a `470uF` capacitor.
