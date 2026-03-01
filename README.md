# 🌍 AERIS Environmental Telemetry Node

Simple ESP32-based environmental sensing prototype.

Collects:

* Gas concentration proxy (MQ-2)
* Temperature (DHT sensor)
* Moving average smoothing (SMA)

Designed for low-bandwidth telemetry preprocessing (e.g., CubeSat / remote node concept).

---

## 📦 Hardware Used

### 🔥 MQ-2 Gas Sensor

![Image](https://quartzcomponents.com/cdn/shop/products/MQ-2-Smoke-Gas-Sensor_grande.jpg?v=1655189096)

![Image](https://cdn.shopify.com/s/files/1/0300/6424/6919/files/MQ2_Gas_Sensor_600x600.jpg?v=1586598425)

![Image](https://docs.sunfounder.com/projects/umsk/en/latest/_images/Lesson_04_MQ2_Module_esp32_bb.png)

![Image](https://esp32io.com/images/cover/esp32-mq2-gas-sensor.jpg)

* Analog output → ESP32 GPIO 34
* Digital output → ESP32 GPIO 4 (unused in this code)
* Used for gas concentration proxy

---

### 🌡️ DHT Temperature Sensor

![Image](https://digiwarestore.com/14780/dht22-humidity-temperature-sensor-kelembaban-suhu-arduino-291014.jpg)

![Image](https://m.media-amazon.com/images/I/61oK9y53c9L._AC_UF1000%2C1000_QL80_.jpg)

![Image](https://cdn.shopify.com/s/files/1/0559/1970/6265/files/44_ac058f59-92b2-4a2d-8156-d555015a108d_480x480.png?v=1697544660)

![Image](https://circuitdigest.com/sites/default/files/circuitdiagram_mic/ESP32-interfacing-with-dht11.png)

* Used for temperature readings
* `dht.readTemperature()` is called every loop
* Humidity not used in this version

---

### 🧠 Microcontroller

![Image](https://www.az-delivery.de/cdn/shop/products/esp-32-dev-kit-c-v4-895689.jpg?v=1679398546)

![Image](https://docs.zephyrproject.org/latest/_images/doit_esp32_devkit_v1.webp)

![Image](https://www.upesy.com/cdn/shop/files/doc-esp32-pinout-reference-wroom-devkit.png)

![Image](https://www.electronicwings.com/storage/PlatformSection/TopicContent/424/icon/ESP32%20GPIO%20Banner%20Image.jpg)

* 12-bit ADC resolution (`analogReadResolution(12)`)
* 0–4095 ADC range
* 3.3V reference

---

# ⚙️ How It Works

## 1️⃣ Gas Concentration Proxy

```cpp
float getGasPPM(int analogPin)
```

Steps:

1. Read raw ADC value (0–4095)
2. Convert to voltage
3. Convert voltage → percentage of 3.3V
4. Scale percentage to proxy PPM (0–400 range)

Formula used:

```
voltage = raw * (3.3 / 4095.0)
gasPercent = (voltage / 3.3) * 100
proxyPPM = gasPercent * 4
```

⚠️ This is **NOT real calibrated PPM**.
It is only a linear proxy value for simulation/testing.

---

## 2️⃣ Simple Moving Average (SMA)

```cpp
#define TOTAL_SAMPLE 3
```

A rolling 3-sample window is used.

Structure:

```cpp
struct SMA {
    float window[3];
}
```

Each loop:

* New value inserted
* Old values shifted
* Average calculated

Formula:

```
SMA = (w0 + w1 + w2) / 3
```

Smoothing helps reduce sensor noise before telemetry transmission.

---

## 🔁 Main Loop Flow

Every 3 seconds:

1. Read gas proxy PPM
2. Read temperature
3. Add values to SMA buffers
4. After 3 samples → print SMA results

Output example:

```
proxy ppm: 173.24
G.getSMA() = 168.12
T.getSMA() = 29.87
```

---

# 🛰️ Intended Architecture

Conceptually designed for:

* Onboard environmental sensing
* Local filtering (SMA)
* Reduced-noise telemetry transmission
* Future integration with:

  * GPS (e.g., Quectel L80)
  * Humidity sensing
  * Risk scoring logic

---

# 📊 Why Use SMA?

Advantages:

* Very low computational cost
* Minimal memory usage
* Good noise reduction
* Ideal for embedded systems

Tradeoff:

* Adds slight latency (window size dependent)

---

# 🚧 Current Limitations

* MQ-2 values are not calibrated
* No real PPM curve conversion (Rs/R0 method not implemented)
* DHT object not fully defined in snippet
* No GPS integration yet
* No packet encoding or radio transmission

---

# 🔮 Future Improvements

* Implement proper MQ-2 logarithmic PPM calculation
* Store clean-air baseline (R0)
* Add humidity
* Add GPS coordinates
* Encode structured telemetry packet
* Add anomaly detection / wildfire risk scoring

---

# 🛠 Build Notes

* Requires:

  * Arduino framework
  * DHT library
* Serial baud rate: `9600`
* ADC resolution: `12-bit`
