# 🌱 AgriSense – Smart Greenhouse Monitoring System (ESP32)

AgriSense is an IoT-based intelligent greenhouse automation and monitoring system that measures and controls key environmental parameters such as temperature, humidity, soil moisture, and light intensity using an ESP32 microcontroller. The system automatically controls devices like a cooling fan and water pump and displays real-time data on a Blynk mobile application through cloud connectivity.

## 🎯 Objective
To develop a smart greenhouse solution using IoT and cloud connectivity for real-time monitoring and automatic control, enabling sustainable and precision-based agriculture.

## 🔧 Components Used
- ESP32 Microcontroller  
- DHT22 – Temperature & Humidity Sensor  
- Soil Moisture Sensor  
- LDR – Light Sensor  
- Cooling Fan (Red LED in simulation)  
- Water Pump (Blue LED in simulation)  
- WiFi Module (ESP32 built-in)  
- Blynk IoT Mobile Application  

## ⚙️ Working
1. Sensors measure temperature, humidity, soil moisture, and light intensity.
2. The ESP32 reads and processes all sensor values.
3. Based on threshold conditions:
   - The cooling fan is turned ON/OFF.
   - The water pump is turned ON/OFF.
4. All sensor data and control status are sent to the Blynk Cloud.
5. The Blynk mobile app displays real-time values and allows remote monitoring and control.

## 📱 Blynk Mobile Dashboard
The Blynk app shows:
- Temperature gauge  
- Humidity gauge  
- Soil moisture level  
- Light intensity level  
- Fan ON/OFF control  
- Pump ON/OFF control  

Virtual Pins Used:
- V0 – Temperature  
- V1 – Humidity  
- V2 – Soil Moisture  
- V3 – Light Intensity  
- V4 – Fan Control  
- V5 – Pump Control  

## 🧪 Simulation
The complete system is simulated using **Wokwi** with:
- ESP32
- DHT22 Sensor
- LDR Sensor
- Soil Moisture Sensor
- LEDs representing fan and pump

## 📂 Files in this Repository
- `sketch.ino` – ESP32 program  
- `diagram.json` – Wokwi circuit  
- `libraries.txt` – Required libraries  
- `Agrisense greenhouse monitor.pdf` – Project presentation  
- `README.md` – Project documentation  
