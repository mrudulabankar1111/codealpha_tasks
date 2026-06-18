/*
    Connections
       For OLED
         VCC- 3v
         GND- GND
         SCL- A5
         SDA- A4
      For DTH Sensor
         VCC- 3V
         GND- GND
         OUT- Pin 2
*/

#include "DHT.h"      // Download Library
#include "U8glib.h"   // Download Library

U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NONE | U8G_I2C_OPT_DEV_0);

#define DHTPIN 2        // what pin we're connected to
#define DHTTYPE DHT11   // DHT 11 Sensor

DHT dht(DHTPIN, DHTTYPE, 6);

char str[10];

void drawTest(void) {
  u8g.setFont(u8g_font_unifont);
  u8g.drawStr(0, 20, "MRUDU'S STUDIO");
}

void setup() {
  Serial.begin(9600);
  Serial.println("DHTxx test!");

  dht.begin();
  u8g.firstPage();
  do {
    drawTest();
  } while (u8g.nextPage());
}

void loop() {
  delay(2000);
  float h = dht.readHumidity();
  // Read temperature as Celsius
  float t = dht.readTemperature();

  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  float hi = dht.computeHeatIndex(h);

  Serial.print("Humidity: ");
  Serial.print(h);
  Serial.print(" %\t");

  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.print(" *C ");

  Serial.print("Heat index: ");
  Serial.print(hi);
  Serial.println(" *F");

  Serial.print("MRUDU'S STUDIO");
  Serial.println();

  // Machine-readable line for the Python bridge server.
  // Format: DATA,<humidity>,<temperature>,<heatindex>
  Serial.print("DATA,");
  Serial.print(h);
  Serial.print(",");
  Serial.print(t);
  Serial.print(",");
  Serial.println(hi);

  // picture loop
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_helvB08);

    u8g.drawStr(0, 15, "Humidity:");
    u8g.drawStr(80, 15, dtostrf(h, 5, 2, str));
    u8g.drawStr(120, 15, "%");

    u8g.drawStr(0, 30, "Temperature:");
    u8g.drawStr(80, 30, dtostrf(t, 5, 2, str));
    u8g.drawStr(120, 30, "\260C");

    u8g.drawStr(0, 50, "Heat index:");
    u8g.drawStr(80, 50, dtostrf(hi, 5, 2, str));
    u8g.drawStr(120, 50, "\260F");

    u8g.drawStr(30, 60, "MRUDU'S STUDIO");

  } while (u8g.nextPage());
}
