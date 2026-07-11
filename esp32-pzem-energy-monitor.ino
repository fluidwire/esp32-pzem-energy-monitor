/*
 * ESP32 PZEM-004T energy monitor
 * ------------------------------
 * Reads AC mains electrical parameters from a PZEM-004T v3.0 energy meter over
 * a hardware UART and prints them to the serial monitor. The PZEM-004T is the
 * cheap, ubiquitous module behind most DIY power-monitoring and energy-metering
 * builds: it measures voltage, current, active power, accumulated energy, line
 * frequency and power factor on a single live conductor, and exposes them over
 * a simple Modbus-RTU-style serial link.
 *
 * The v3.0 module speaks 9600 baud 8N1 on its TTL UART. This sketch uses the
 * ESP32's hardware UART2 so the USB serial (UART0) stays free for the monitor.
 *
 * Wiring (ESP32 <-> PZEM-004T v3.0 TTL header):
 *   ESP32 GPIO16 (RX2) -> PZEM TX
 *   ESP32 GPIO17 (TX2) -> PZEM RX
 *   ESP32 5V           -> PZEM 5V   (the TTL side is 5V; logic is 3.3V-safe)
 *   ESP32 GND          -> PZEM GND  (common ground is mandatory)
 *
 *   !!! MAINS WARNING !!!  The measurement side of the PZEM-004T is wired into
 *   live AC. Its voltage terminals connect directly to line/neutral and the
 *   current coil clamps the live conductor. Wire it de-energised, keep the TTL
 *   side isolated, and do not touch the board while mains is connected. If you
 *   are not comfortable working with mains voltage, get someone who is.
 *
 * Required library (install via Arduino Library Manager):
 *   - PZEM004Tv30 by Jakub Mandula
 * No WiFi and no secrets, so there is no config.h for this example.
 *
 * Board: any classic ESP32 dev board (uses hardware UART2).
 *
 * (c) 2026 Fluidwire. Released under the MIT License.
 * https://github.com/fluidwire
 */

#include <Arduino.h>
#include <PZEM004Tv30.h>

// ---- User settings -------------------------------------------------------
const uint8_t  PIN_RX2         = 16;    // ESP32 RX2 <- PZEM TX
const uint8_t  PIN_TX2         = 17;    // ESP32 TX2 -> PZEM RX
const uint32_t POLL_INTERVAL_MS = 2000; // how often to read the meter
// --------------------------------------------------------------------------

// The PZEM004Tv30 library drives the module on hardware UART2. On the ESP32 the
// constructor takes the serial port plus the RX/TX pins; it configures the port
// at the PZEM's fixed 9600 baud 8N1 for you.
PZEM004Tv30 pzem(Serial2, PIN_RX2, PIN_TX2);

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("ESP32 PZEM-004T energy monitor started.");
  Serial.printf("Reading meter on UART2 (RX=%u, TX=%u) at 9600 baud.\n",
                PIN_RX2, PIN_TX2);

  // The module keeps its own I2C-style address; the default is 0xF8 (broadcast
  // for a single device). Print it once so a mis-wired bus is obvious at boot.
  Serial.printf("PZEM address: 0x%02X\n", pzem.readAddress());
}

void loop() {
  // Each getter returns NAN if that reading could not be fetched (bad wiring,
  // no reply, or no mains connected), so check every value before using it.
  float voltage   = pzem.voltage();     // volts
  float current   = pzem.current();     // amps
  float power      = pzem.power();      // watts (active power)
  float energy    = pzem.energy();      // kWh accumulated since last reset
  float frequency = pzem.frequency();   // Hz
  float pf         = pzem.pf();         // power factor 0.00 - 1.00

  if (isnan(voltage) || isnan(current) || isnan(power) ||
      isnan(energy)  || isnan(frequency) || isnan(pf)) {
    Serial.println("Read failed - check wiring, common ground, and that mains is on.");
  } else {
    Serial.printf("V=%.1f V  I=%.3f A  P=%.1f W  E=%.3f kWh  f=%.1f Hz  PF=%.2f\n",
                  voltage, current, power, energy, frequency, pf);
  }

  delay(POLL_INTERVAL_MS);
}
