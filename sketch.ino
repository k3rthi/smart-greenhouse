// Blynk Template Details
#define BLYNK_TEMPLATE_ID   "TMPL3l23Jej-0"
#define BLYNK_TEMPLATE_NAME "Agrisense Greenhouse Monitor"
#define BLYNK_AUTH_TOKEN    "p96tuV4sfv2pC1IBW76We7tmduTqygJK"

#define BLYNK_PRINT Serial

//Includes 
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

// WiFi (Wokwi)
char ssid[] = "Wokwi-GUEST";
char pass[] = "";  // no password

//Pins 
#define DHTPIN   15
#define DHTTYPE  DHT22       // temperature and humidity
#define SOIL_PIN 34          // potentiometer(soil)
#define LDR_PIN  35          // LDR(light sensor)
#define FAN_PIN  5           // fan LED
#define PUMP_PIN 18          // pump LED

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Thresholds 
float TEMP_HIGH = 30.0;   // °C -> above this fan ON
int   SOIL_DRY  = 40;     // %  -> below this pump ON

bool fanState = false;
bool pumpState = false;

// Blynk button handlers 
BLYNK_WRITE(V4) {   // Fan control from app
  int value = param.asInt();  // 0 or 1
  fanState = value;
  digitalWrite(FAN_PIN, fanState ? HIGH : LOW);
}

BLYNK_WRITE(V5) {   // Pump control from app
  int value = param.asInt();
  pumpState = value;
  digitalWrite(PUMP_PIN, pumpState ? HIGH : LOW);
}

//  Send sensor data & auto control 
void sendSensorData() {
  // DHT22
  float humidity = dht.readHumidity();     
  float tempC    = dht.readTemperature(); 

  if (isnan(humidity) || isnan(tempC)) {
    Serial.println("DHT read failed");
    return;
  }

  // Soil moisture from potentiometer (0-100%)
  int soilRaw = analogRead(SOIL_PIN);   // 0-4095
  int soilPercent = map(soilRaw, 0, 4095, 100, 0);
  // 100 = wet, 0 = dry 

  // Light from LDR (0-100%)
  int ldrRaw = analogRead(LDR_PIN);     // 0-4095
  int lightPercent = map(ldrRaw, 0, 4095, 0, 100);

  // Auto control: Fan
  if (tempC > TEMP_HIGH) {
    fanState = true;
  } else {
    fanState = false;
  }
  digitalWrite(FAN_PIN, fanState ? HIGH : LOW);
  Blynk.virtualWrite(V4, fanState);   // reflect in button

  // Auto control: Pump 
  if (soilPercent < SOIL_DRY) {
    pumpState = true;
  } else {
    pumpState = false;
  }
  digitalWrite(PUMP_PIN, pumpState ? HIGH : LOW);
  Blynk.virtualWrite(V5, pumpState);

  // Send values to Blynk 
  Blynk.virtualWrite(V0, tempC);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, soilPercent);
  Blynk.virtualWrite(V3, lightPercent);

  // Debug on Serial
  Serial.print("Temp: "); Serial.print(tempC);
  Serial.print("  Hum: ");  Serial.print(humidity);
  Serial.print("  Soil: "); Serial.print(soilPercent);
  Serial.print("  Light: "); Serial.println(lightPercent);
}

void setup() {
  Serial.begin(115200);

  pinMode(FAN_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);

  dht.begin();

  // Start Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Calls send SensorData every 2 seconds
  timer.setInterval(2000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}