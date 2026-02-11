#include <Wire.h>
#include <SH1106Wire.h>

// ---------------- OLED ----------------
SH1106Wire display(0x3C, 4, 5);  // SDA = GPIO4, SCL = GPIO5

// ---------------- ADC ----------------
#define ADC_PIN A0

void setup() {
  Serial.begin(115200);
  delay(500);

  // OLED Init
  display.init();
  display.flipScreenVertically();
  display.setFont(ArialMT_Plain_10);

  display.clear();
  display.drawString(0, 0, "ADC Test Ready");
  display.display();
}

void loop() {

  // Read ADC Value (0–1023)
  int adcRaw = analogRead(ADC_PIN);

  // Convert to Voltage (ESP8266 ADC range = 0–1V)
  float voltage = (adcRaw / 1023.0) * 1.0;

  // Serial Output
  Serial.print("ADC Raw: ");
  Serial.print(adcRaw);
  Serial.print(" | Voltage: ");
  Serial.println(voltage, 3);

  // OLED Display Output
  display.clear();
  display.drawString(0, 0, "ESP8266 ADC Monitor");

  display.drawString(0, 18, "Raw Value:");
  display.drawString(80, 18, String(adcRaw));

  display.drawString(0, 36, "Voltage:");
  display.drawString(80, 36, String(voltage, 3) + " V");

  display.display();

  delay(500);
}
