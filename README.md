# ESP32 Weather-Aware Automated Drip Irrigation Controller

Open-source starter firmware, capacitive soil probe calibration guide, and 12V solenoid valve wiring notes for building an **ESP32 automated drip irrigation system** that checks live rain forecasts before opening the valve and measures total liters dispensed via a **YF-S201 flow meter**.

- **Full Hardware Kit & Viva Pack:** https://aveshtech.in/projects/iot-automated-drip-irrigation-weather-forecast/
- **Kit Options:** Complete DIY Kit (₹5,249) or Fully Assembled & Bench-Tested (+₹899 → ₹6,148)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | ESP32 Wi-Fi Dev Board | Dual-core controller + IP65 terminal box |
| 2 | Capacitive Soil Moisture Probes v1.2 | Corrosion-resistant analog probes (no copper electrolysis) |
| 1 | 1/2" 12V Brass Solenoid Valve | Normally-Closed (NC) irrigation valve + 1N4007 flyback diode |
| 1 | YF-S201 Water Flow Sensor | Hall-effect pulse flow meter (`~7.5 Hz per L/min`) |
| 1 | DHT22 + Opto Relay + 12V 2A PSU | Canopy temp/humidity + valve switching |

## GPIO Pinout Map

| Sensor / Actuator | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| Capacitive Soil Probe 1 | `GPIO 34` | ADC1 channel (Wi-Fi safe) |
| Capacitive Soil Probe 2 | `GPIO 35` | ADC1 channel (Wi-Fi safe) |
| YF-S201 Flow Pulse | `GPIO 27` | Hardware interrupt (`RISING`) |
| DHT22 Data | `GPIO 4` | `10kΩ` pull-up to 3.3V |
| 12V Solenoid Relay `IN` | `GPIO 26` | Place `1N4007` diode reverse-biased across solenoid coil |

---

## About Avesh Technologies

Built and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & engineering lab crafting 3D shadow projection lamps, custom 3D printed enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT hardware kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & Robotics Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Demos & Bench Tests:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
