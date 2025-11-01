#include <WiFi.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

BLECharacteristic *ssidChar;
BLECharacteristic *passChar;
BLECharacteristic *statusChar;

#define SERVICE_UUID        "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define SSID_UUID           "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define PASS_UUID           "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
#define STATUS_UUID         "6E400004-B5A3-F393-E0A9-E50E24DCCA9E"

String ssid = "";
String password = "";

class WiFiConfigCallback : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) override {
    String uuid = pCharacteristic->getUUID().toString();
    String raw = pCharacteristic->getValue();
    String value = String(raw.c_str());

    Serial.print("Write event from UUID: ");
    Serial.println(uuid);
    Serial.print("Value: ");
    Serial.println(value);

    if (uuid.equalsIgnoreCase(SSID_UUID)) {
      ssid = value;
      Serial.println("SSID received.");
    } else if (uuid.equalsIgnoreCase(PASS_UUID)) {
      password = value;
      Serial.println("Password received.");
      connectToWiFi();
    }
  }

  void connectToWiFi() {
    Serial.println("Resetting WiFi config...");
    WiFi.disconnect(true, true);
    delay(200);
    WiFi.mode(WIFI_STA);
    delay(100);
    WiFi.begin(ssid.c_str(), password.c_str());
    Serial.printf("Connecting to WiFi SSID: %s\n", ssid.c_str());

    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries++ < 20) {
      delay(500);
      Serial.print(".");
      Serial.print("WiFi.status()=");
      Serial.println(WiFi.status());
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi Connected!");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
      statusChar->setValue("CONNECTED");
    } else {
      Serial.println("WiFi Failed!");
      statusChar->setValue("FAILED");
    }
    statusChar->notify();
  }
};

void setup() {
  // ------------ setup BLE and Wi-Fi -------------
  Serial.begin(9600);
  BLEDevice::init("ESP32C3_Config");
  delay(500);
  
  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  ssidChar = pService->createCharacteristic(SSID_UUID, BLECharacteristic::PROPERTY_WRITE);
  passChar = pService->createCharacteristic(PASS_UUID, BLECharacteristic::PROPERTY_WRITE);
  statusChar = pService->createCharacteristic(STATUS_UUID, BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ);

  ssidChar->setCallbacks(new WiFiConfigCallback());
  passChar->setCallbacks(new WiFiConfigCallback());
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  BLEDevice::startAdvertising();

  Serial.println("BLE Config Service started!");
}
