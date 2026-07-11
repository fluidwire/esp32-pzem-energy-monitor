# ESP32-PZEM-ENERGY-MONITOR — read AC voltage/current/power from a PZEM-004T meter

IoT example by [Fluidwire](https://fluidwire.com/).

The ESP32 reads live mains electrical parameters from a **PZEM-004T v3.0** energy meter over a hardware UART and prints them to the serial monitor. The PZEM-004T is the cheap, ubiquitous module behind most DIY power-monitoring builds — it measures voltage, current, active power, accumulated energy, line frequency and power factor on a single conductor and exposes them over a simple serial link. This is a staple of energy-monitoring capstone and thesis projects.

## What it does

- Talks to the PZEM-004T on hardware UART2 at its fixed 9600 baud, 8N1
- Polls the meter every 2 seconds and reads all six live values in one pass
- Prints voltage (V), current (A), active power (W), energy (kWh), frequency (Hz) and power factor
- Checks every reading for `NaN` and prints a clear diagnostic on a failed read
- Needs no WiFi and carries no secrets, so there is **no `config.h`**

| Value | Unit | Notes |
|-------|------|-------|
| Voltage | V | RMS line voltage |
| Current | A | RMS line current |
| Power | W | active power |
| Energy | kWh | accumulated since the last meter reset |
| Frequency | Hz | line frequency (≈50 Hz in PH, 60 Hz elsewhere) |
| Power factor | – | 0.00 – 1.00 |

## ⚠️ Mains safety

The measurement side of the PZEM-004T connects **directly to live AC**: its voltage terminals go to line/neutral and the current coil clamps the live conductor. Wire it while de-energised, keep the 5V TTL side isolated from the mains side, and never touch the board while it is connected to mains. If you are not comfortable working with mains voltage, get someone who is. The ESP32 and its USB link stay on the safe TTL side only.

## Required hardware

- 1× classic ESP32 dev board (DevKitC, NodeMCU-32, WROOM — uses hardware UART2)
- 1× PZEM-004T **v3.0** module with its split-core current transformer (the v3.0 revision is the one with the TTL UART; older v1.0 boards differ)
- A safely built mains connection to the meter's voltage terminals and CT clamp

## Required libraries

Install via **Arduino Library Manager**:

- `PZEM004Tv30` by Jakub Mandula

Everything else (`HardwareSerial` / `Serial2`) ships with the **ESP32 Arduino core** (Boards Manager → `esp32` by Espressif Systems).

## Wiring

| ESP32 | PZEM-004T (TTL header) | Notes |
|-------|------------------------|-------|
| GPIO16 (RX2) | TX | meter data out to ESP32 |
| GPIO17 (TX2) | RX | ESP32 data out to meter |
| 5V | 5V | powers the TTL side; logic is 3.3V-safe |
| GND | GND | **common ground is mandatory** |

The four-pin TTL header (5V, RX, TX, GND) is the low-voltage side and is safe to handle. The separate screw terminals and the CT clamp are the mains side — see the safety note above.

## How to use

1. Open `esp32-pzem-energy-monitor.ino` in the Arduino IDE.
2. **Tools → Board → ESP32 Dev Module**, pick the COM port, click **Upload**.
3. Open **Tools → Serial Monitor**, baud **115200**.
4. With mains energised (safely), watch the live readings stream in.

## Expected output

```
ESP32 PZEM-004T energy monitor started.
Reading meter on UART2 (RX=16, TX=17) at 9600 baud.
PZEM address: 0xF8
V=230.4 V  I=0.412 A  P=88.6 W  E=1.234 kWh  f=50.0 Hz  PF=0.93
V=230.2 V  I=0.415 A  P=89.1 W  E=1.234 kWh  f=50.0 Hz  PF=0.93
V=230.5 V  I=0.408 A  P=87.9 W  E=1.234 kWh  f=50.0 Hz  PF=0.92
```

## Notes and tweaks

- **Resetting the energy counter** — the accumulated `energy` value is stored on the module and survives power cycles. Call `pzem.resetEnergy()` (e.g. once in `setup()`) if you want to start a run from zero.
- **Changing pins** — any free UART-capable GPIO pair works; edit `PIN_RX2` / `PIN_TX2` at the top of the sketch. Keep RX↔TX crossed (ESP32 RX to PZEM TX).
- **Multiple meters** — each PZEM-004T can be assigned a unique address with `pzem.setAddress(...)`, letting several share one bus. This sketch uses the single-device default.

## Troubleshooting

- **Every read prints "Read failed"** — nothing is replying. Check the common ground, confirm RX/TX are crossed (not straight-through), and make sure the meter has mains applied — with no AC on the measurement side some firmware returns nothing.
- **Voltage reads but current/power are 0** — the current transformer isn't clamped around the live conductor, or it's clamped around both line and neutral (which cancels out). Clamp the single live wire only.
- **Frequency shows ~60 Hz where you expect 50 Hz (or vice-versa)** — that's just your grid; both are normal depending on region.
- **Garbled values or intermittent reads** — usually a flaky 5V supply or a long/noisy UART run. Keep the TTL wires short and the 5V rail solid.
- **Won't compile, error mentioning `PZEM004Tv30.h`** — install `PZEM004Tv30` by Jakub Mandula from Library Manager, and make sure an ESP32 board is selected so `Serial2` exists.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [fluidwire.com](https://fluidwire.com/) — we ship IoT building blocks and are happy to help.
