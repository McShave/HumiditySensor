/*
 * Created by ArduinoGetStarted.com
 *
 * This example code is in the public domain
 *
 * Tutorial page: https://arduinogetstarted.com/tutorials/arduino-dht22
 */

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLECharacteristic.h>
#include "DHT.h"


#define DHT22_PIN         4
#define SERVICE_UUID      "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define HUMIDITY_UUID     "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define TEMPC_UUID        "beb5483e-36e1-4688-b7f5-ea07361b26a8"

BLEServer *pServer;
BLEService *pService;
BLECharacteristic *humidityCharacteristic;
BLECharacteristic *tempCCharacteristic;
BLEAdvertising *pAdvertising;


DHT dht22(DHT22_PIN, DHT22);


bool deviceConnected = false;

class MyServerCallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
  };
  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    pServer->startAdvertising();
  }
};

void setup() {
  Serial.begin(9600);
  dht22.begin(); // initialize the DHT22 sensor

  Serial.println("Starting BLE work!");

  if (!BLEDevice::init("Humidity Sensor")) {
    Serial.println("BLE initialization failed!");
    return;
  }

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());


  pService = pServer->createService(SERVICE_UUID);


  humidityCharacteristic =
    pService->createCharacteristic(HUMIDITY_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  BLEDescriptor humidityDescriptor2901(BLEUUID((uint16_t)0x2901));
  BLEDescriptor humidityDescriptor2902(BLEUUID((uint16_t)0x2902));
  humidityDescriptor2901.setValue("Humidity");
  humidityCharacteristic->addDescriptor(&humidityDescriptor2901);
  humidityCharacteristic->addDescriptor(&humidityDescriptor2902);

  tempCCharacteristic =
    pService->createCharacteristic(TEMPC_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  BLEDescriptor tempCDescriptor2901(BLEUUID((uint16_t)0x2901));
  BLEDescriptor tempCDescriptor2902(BLEUUID((uint16_t)0x2902));
  tempCDescriptor2901.setValue("Temperature C");
  tempCCharacteristic->addDescriptor(&tempCDescriptor2901);
  tempCCharacteristic->addDescriptor(&tempCDescriptor2902);

  pService->start();
  // BLEAdvertising *pAdvertising = pServer->getAdvertising();  // this still is working for backward compatibility
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections issue
  pAdvertising->setMaxPreferred(0x12);
  BLEDevice::startAdvertising();
  Serial.println("Characteristic defined! Connected to client.");
}

void loop() {
  // wait a few seconds between measurements.
  delay(5000);

  // read humidity
  float humi  = dht22.readHumidity();
  // read temperature as Celsius
  float tempC = dht22.readTemperature();
  // read temperature as Fahrenheit
  float tempF = dht22.readTemperature(true);

  // check if any reads failed
  if (isnan(humi) || isnan(tempC) || isnan(tempF)) {
    Serial.println("Failed to read from DHT22 sensor!");
  } else {
    // Serial.print("DHT22# Humidity: ");
    // Serial.print(humi);
    // Serial.print("%");

    // Serial.print("  |  "); 

    // Serial.print("Temperature: ");
    // Serial.print(tempC);
    // Serial.print("°C ~ ");
    // Serial.print(tempF);
    // Serial.println("°F");


    char humidityStr[15] = "Humidity: ";
    char tempCStr[21] = "Temperature °C: ";

    Serial.printf("%s %s\n", humidityStr, String(humi));
    Serial.printf("%s %s\n\n", tempCStr, String(tempC));
    
    
    humidityCharacteristic->setValue(String(humi));
    tempCCharacteristic->setValue(String(tempC));
    humidityCharacteristic->notify();
    tempCCharacteristic->notify();

  }


}
