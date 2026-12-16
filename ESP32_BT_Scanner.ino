#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <BluetoothSerial.h>

namespace {

constexpr int OLED_SDA_PIN = 21;
constexpr int OLED_SCL_PIN = 22;
constexpr uint8_t OLED_I2C_ADDR = 0x3C;
constexpr int TOUCH_DO_PIN = 27;

U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
BluetoothSerial SerialBT;

void showStatus(const char* line1, const char* line2 = "") {
  display.clearBuffer();
  display.setFont(u8g2_font_6x10_tf);
  display.drawStr(0, 12, "BT Classic Scanner");
  display.drawHLine(0, 15, 128);
  display.drawStr(0, 32, line1);
  if (line2[0] != '\0') {
    display.drawStr(0, 46, line2);
  }
  display.sendBuffer();
}

void runScan() {
  Serial.println();
  Serial.println(F("[SCAN] Scanning Bluetooth Classic devices (10s)..."));
  showStatus("Scanning (10s)...", "Put BT in pair mode");

  std::vector<BluetoothSerial::DiscoveryResult> results = SerialBT.discover(10000);
  if (results.empty()) {
    Serial.println(F("[SCAN] No Bluetooth Classic devices found."));
    showStatus("0 devices found", "Tap GPIO27 to retry");
    return;
  }

  Serial.print(F("[SCAN] Found "));
  Serial.print(results.size());
  Serial.println(F(" device(s):"));

  display.clearBuffer();
  display.setFont(u8g2_font_5x7_tf);
  display.drawStr(0, 8, "BT Devices Found:");
  display.drawHLine(0, 10, 128);

  int row = 0;
  for (size_t i = 0; i < results.size(); i++) {
    const auto& dev = results[i];
    String name = dev.name.length() > 0 ? dev.name : String("(no name)");
    String addr = dev.address.toString();

    Serial.print(F("  "));
    Serial.print(i + 1);
    Serial.print(F(". Name: \""));
    Serial.print(name);
    Serial.print(F("\" | MAC: "));
    Serial.print(addr);
    Serial.print(F(" | RSSI: "));
    Serial.println(dev.rssi);

    if (row < 5) {
      String line = String(i + 1) + ": " + name.substring(0, 21);
      display.drawStr(0, 20 + row * 10, line.c_str());
      row++;
    }
  }
  display.sendBuffer();
  Serial.println(F("[SCAN] Done. Tap touch sensor (GPIO 27) to scan again."));
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(400);

  pinMode(TOUCH_DO_PIN, INPUT);

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  display.setI2CAddress(OLED_I2C_ADDR << 1);
  display.setBusClock(400000);
  display.begin();

  Serial.println();
  Serial.println(F("=========================================="));
  Serial.println(F(" ESP32 Bluetooth Classic Scanner"));
  Serial.println(F("=========================================="));

  if (!SerialBT.begin("ESP32_Scanner")) {
    Serial.println(F("[ERR] Failed to initialize Bluetooth!"));
    showStatus("BT init failed!");
    return;
  }

  runScan();
}

void loop() {
  if (digitalRead(TOUCH_DO_PIN) == HIGH) {
    delay(200);
    runScan();
  }
  delay(50);
}
