#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

const int colorR = 255;
const int colorG = 0;
const int colorB = 0;

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11in_PIN 12

#include "Air_Quality_Sensor.h"
AirQualitySensor sensor(34);

int E1W = 16;
int E2F = 17;
int a,b,c;
bool fan_stat;
int RPM;

void setup() {
  // put your setup code here, to run once:

Serial.begin(9600);
}

void loop() {
  co2_warn = CO2_sensor();
  uv_warn = UV_sense();
  tempin_warn = DHT11inT();
  tempex_warn = DHT11exT();
  humidin_warn = DHT11inH();
  humidex_warn = DHT11exH();
  // put your main code here, to run repeatedly:
fan2(125,false);
delay(5000);
sensor_in();
if (Serial.available()) {
        // wait a bit for the entire message to arrive
        delay(100);
        // clear the screen
        lcd.clear();
        // read all the available characters
        while (Serial.available() > 0) {
            // display each character to the LCD
            lcd.write(Serial.read());
        }
    }
delay(5000);
if(a>=80 || b>=25||c>=150){
fan(125,false);
delay(5000);
fan_off();
delay(5000);
}
}


void sensor_in() {
 DHT.read(DHT11in_PIN);
 Serial.println("");
 Serial.print("inT:");
 Serial.print(DHT.temperature);
 Serial.print("C, ihH:"); 
 Serial.print(DHT.humidity);


  int quality = sensor.slope();
    Serial.print("\n");
    Serial.print("CO2: ");
    Serial.print(sensor.getValue());

    if (quality == AirQualitySensor::FORCE_SIGNAL) {
        lcd.clear();
        Serial.print(", High pollution!\nForce signal active.");
    } else if (quality == AirQualitySensor::HIGH_POLLUTION) {
        Serial.print(", High");
    } else if (quality == AirQualitySensor::LOW_POLLUTION) {
        Serial.print(", Low");
    } else if (quality == AirQualitySensor::FRESH_AIR) {
        Serial.print(", Fresh");
    }

    delay(1000);
}

void fan(int x, bool test) {
  uint8_t a;
  fan_stat=true;
  if (test == true) {
    a = x / 2;
  } else {
    a = x;
  }
  analogWrite(E2F, a);
  RPM=;                         //make equation for fan RPM
  return;
}

void fan_off(){
  analogWrite(E2F, 0);
  fan_stat=false;
}

void fan2(int x, bool test) {
  uint8_t a;
  if (test == true) {
    a = x / 2;
  } else {
    a = x;
  }
  analogWrite(E1W, a);
  return;
}

void fan2_off(){
  analogWrite(E1W, 0);
}