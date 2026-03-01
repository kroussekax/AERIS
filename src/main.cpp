#include <Arduino.h>
#include <dht.h>>

#define TOTAL_SAMPLE 3

#define GPS_BAUDRATE 9600

float getGasPPM(int analogPin);

float triggerGas(float G_norm);
float triggerSurfaceTemp(float Ts);
float triggerHumidity(float H);
float triggerTemperature(float T);

float normalize(float value, float minVal, float maxVal);

float computeERI(float T, float H, float Ts, float G,
                 float adcClean, float adcMax);
const char* classifyRisk(float ERI);

// We're using float to optimize memory usgae.
struct SMA{
	float window[TOTAL_SAMPLE];
	void add(float val){
		int w2 = window[2];
		int w1 = window[1];
		int w0 = window[0];

		window[2] = val;
		window[1] = w2;
		window[0] = w1;
	};
	float getSMA(){
		float sum = 0;
		for (size_t i = 0; i < TOTAL_SAMPLE; ++i)
			sum += window[i];
		return (window[0] + window[1] + window[2]) / TOTAL_SAMPLE;
	}

};

int16_t count;
SMA T;
SMA Ts;
SMA G;
// gps loc
constexpr float wH  = 0.35;  // Humidity weight
constexpr float wTs = 0.30;  // Surface temperature weight
constexpr float wT  = 0.20;  // Ambient temperature weight
constexpr float wG  = 0.15;  // Gas proxy weight

constexpr int MQ2_APIN = 34;
constexpr int MQ2_DPIN = 4;

constexpr float adcClean = 1200;
constexpr float adcMax = 4095;

int raw_analog;
float voltage;

void setup() {
  Serial.begin(9600);

	count = 0;
		analogReadResolution(12);


	Serial.println("Satelite warming up (2 Seconds)");
	delay(2000);
}

void loop() {
	/*
	   Ambient temperature T and relative humidity HHH from BME280
	   Gas concentration proxy G from MQ-2
	   GPS coordinates from Quactel L80
	*/

	// calculate sma
	if(count >=3 ){
		Serial.print("G.getSMA() = ");
		Serial.println(G.getSMA());

		Serial.print("T.getSMA() = ");
		Serial.println(T.getSMA());

		float ERI = computeERI(T.getSMA(),
				Ts.getSMA(),
				G.getSMA(),
				adcClean,
				adcMax);

		Serial.print("ERI: ");
		Serial.println(ERI);

		Serial.print("Risk Level: ");
		Serial.println(classifyRisk(ERI));
	}

	// Gas concentration G
	G.add(getGasPPM(MQ2_APIN));

	// Temprature
	T.add(dht.readTemperature());

  delay(3000);
	count++;
}


float getGasPPM(int analogPin) {
	int raw = analogRead(analogPin);
	//Serial.println(raw);
	float voltage = raw * (3.3 / 4095.0);   
	//Serial.print("Voltage: ");
	//Serial.println(voltage);
	float gasPercent = (voltage / 3.3) * 100.0;
	//Serial.print("gas Percentage: ");
	//Serial.println(gasPercent);
	float proxyPPM = gasPercent * (400.0 / 100.0);
	Serial.print("proxy ppm: ");
	Serial.println(proxyPPM);
	return proxyPPM;
}


float triggerTemperature(float T) {
    if (T >= 45.0) return 1.0;
    if (T >= 35.0) return 0.5;
    return 0.0;
}

float triggerHumidity(float H) {
    if (H <= 20.0) return 1.0;
    if (H <= 35.0) return 0.5;
    return 0.0;
}

float triggerSurfaceTemp(float Ts) {
    if (Ts >= 60.0) return 1.0;
    if (Ts >= 45.0) return 0.5;
    return 0.0;
}

float triggerGas(float G_norm) {
    if (G_norm >= 0.7) return 1.0;
    if (G_norm >= 0.4) return 0.5;
    return 0.0;
}

float normalize(float value, float minVal, float maxVal) {
    if (value < minVal) value = minVal;
    if (value > maxVal) value = maxVal;
    return (value - minVal) / (maxVal - minVal);
}

float computeERI(float T, float H, float Ts, float G,
                 float adcClean, float adcMax)
{
    // Normalize parameters
    float Tn  = normalize(T,  -20.0, 60.0);
    float Hn  = 1.0 - normalize(H, 5.0, 100.0);   // inverse (low humidity = high risk)
    float Tsn = normalize(Ts, -20.0, 150.0);
    float Gn  = normalize(G, adcClean, adcMax);

    // Optional: apply trigger logic instead of raw normalized values
    float tT  = triggerTemperature(T);
    float tH  = triggerHumidity(H);
    float tTs = triggerSurfaceTemp(Ts);
    float tG  = triggerGas(Gn);

    // ERI from normalized values (recommended)
    float ERI = (wH * Hn) +
                (wTs * Tsn) +
                (wT * Tn) +
                (wG * Gn);

    // If you prefer trigger-based ERI instead:
    // float ERI = (wH * tH) + (wTs * tTs) + (wT * tT) + (wG * tG);

    return ERI;
}

const char* classifyRisk(float ERI) {
    if (ERI < 0.4) return "LOW";
    if (ERI < 0.7) return "ELEVATED";
    return "HIGH";
}
