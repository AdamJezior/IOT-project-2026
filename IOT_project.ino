#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

const int colorR = 255;
const int colorG = 0;
const int colorB = 0;

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11in_PIN 12
#define DHT11ex_PIN 13

#include "Air_Quality_Sensor.h"

AirQualitySensor sensor(34);

const int MW_driver = 15;  //PWM MOTOR CONTROL for window
const int MWP_driver = 2;
const int MWS_driver = 0;

const int RAD = 5;

const int MF_driver = 4;  //PWM control for fan
const int MFP_driver = 16;
const int MFS_driver = 17;

const int UV_probe = 35;   //analog

const int OPEN_WIN_SAFE=5;
const int CLOSE_WIN_SAFE=6;

int handle_WIN(bool, bool, bool, uint8_t);
void open_WIN(int);
void close_WIN(int);
int CO2_sensor();
void fan(int, bool);
int UV_sense();
void LCD_print(int, String, String);
int DHT11inT();
int DHT11inH();
int DHT11exT();
int DHT11exH();
int co2_warn = 0, tempin_warn = 0, tempex_warn = 0, uv_warn = 0, humidin_warn = 0, humidex_warn = 0;
uint8_t window_deg=0, win_mem=0;
bool win_res = false, temp_res = false, night_res = false;


void setup() {
  // put your setup code here, to run once:
  lcd.begin(16, 2);
  lcd.setRGB(colorR, colorG, colorB);
  pinMode(RAD, OUTPUT);
  pinMode(MW_driver, OUTPUT);
  pinMode(MWP_driver, OUTPUT);
  pinMode(MWS_driver, OUTPUT);
  pinMode(MF_driver, OUTPUT);
  pinMode(MFP_driver, OUTPUT);
  pinMode(MFS_driver, OUTPUT);
  pinMode(UV_probe, OUTPUT);
  pinMode(OPEN_WIN_SAFE, INPUT);
  pinMode(CLOSE_WIN_SAFE, INPUT);
  
  Serial.begin(115200);
  Serial.begin(9600);
  while (!Serial);
  
  Serial.println("Waiting sensor to init...");
    delay(20000);

    if (sensor.init()) {
        Serial.println("Sensor ready.");
    } else {
        Serial.println("Sensor ERROR!");
    }
}

void loop(){
DHT11inT();
DHT11inH();
CO2_sensor();
UV_sense();
delay(3000);
}


/*
void loop() {
  co2_warn = CO2_sensor();
  uv_warn = UV_sense();
  tempin_warn = DHT11inT();
  tempex_warn = DHT11exT();
  humidin_warn = DHT11inH();
  humidex_warn = DHT11exH();

  attachInterrupt(digitalPinToInterrupt(OPEN_WIN_SAFE),handle_safe_O, LOW);
  attachInterrupt(digitalPinToInterrupt(CLOSE_WIN_SAFE),handle_safe_C, LOW);

  if (co2_warn >= 800 && co2_warn <= 1200) {  //carbon logic
    window_deg=30;
    win_mem+=handle_WIN(win_res, temp_res, true, window_deg);
  } else if (co2_warn >= 1200) {
    window_deg=45;
    win_mem+=handle_WIN(win_res, temp_res, true, window_deg);;
    fan(255, night_res);
  }

  if (tempin_warn >= 5 && tempin_warn >= -8) {  //internal temp logic
  window_deg=15;
  win_mem+=handle_WIN(win_res, temp_res, true, window_deg);
  } else if (tempin_warn <= -8) {
    window_deg=15;
    win_mem+=handle_WIN(win_res, temp_res, false, window_deg);
    analogWrite(RAD, 153);
    fan(120, night_res);
  }

  if (humidin_warn >= 15 && humidin_warn <= -10) {  //inernal humidity logic
    analogWrite(RAD, 102);
    fan(100, night_res);
  } else if (humidin_warn <= -10) {
    window_deg=25;
    win_mem+=handle_WIN(win_res, temp_res, true, window_deg);
    fan(100, night_res);
  }

  if (humidex_warn >= 90) {  //external warnings
    win_res = true;
  }
  if (tempex_warn <= .5) {
    temp_res = true;
  }
  if (uv_warn <= 4) {
    night_res = true;
  }
  delay(2000);
}

/*
reminder: check fan datasheet for fan speed to calculate PWM control to RPM ratio
*/
