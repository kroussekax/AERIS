#include <Arduino.h>

#define TOTAL_SAMPLE 3

#define GPS_BAUDRATE 9600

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

constexpr int MQ2_APIN = 34;
constexpr int MQ2_DPIN = 4;

int raw_analog;
float voltage;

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
	   Surface infrared temperature Ts from MLX90614
	   Gas concentration proxy G from MQ-2
	   GPS coordinates from Quactel L80
	*/

	// calculate sma
	if(count >=3 ){
		Serial.print("G.getSMA() = ");
		Serial.println(G.getSMA());
	}

	// Gas concentration G
	G.add(getGasPPM(MQ2_APIN));

  delay(3000);
	count++;
}
