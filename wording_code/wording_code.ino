#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "homepage.h"
#include "secrets.h"

const char *ssid = SECRET_SSID;
const char *password = SECRET_PASS;

WebServer server(80);

void handleRoot() {
  String message = homePagePart_home + homePagePart_css;
  server.send(200, "text/html", message);
}

void handleNotFound() {
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(404, "text/plain", message);
}

#include <Wire.h>
#include "rgb_lcd.h"
rgb_lcd lcd;

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11in_PIN 12

#include "Air_Quality_Sensor.h"
AirQualitySensor sensor(33);
int E1W = 16;
int E2F = 17;

const int RAD = 5;
bool fan_stat;
int RPM;

#include "secrets.h"
#include "ThingSpeak.h"

//char ssid[] = SECRET_SSID;  // your network SSID (name)
char pass[] = SECRET_PASS;  // your network password
int keyIndex = 0;           // your network key Index number (needed only for WEP)
WiFiClient client;
int field[8] = {1,2,3,4,5,6,7,8};

unsigned long myChannelNumber = SECRET_CH_ID;
const char *myWriteAPIKey = SECRET_WRITE_APIKEY;

int Tin = 0, Hin = 0, CO2 = 0, LS = 0, Hex=0, Tex=0;
bool test;

void setup() {  // put your setup code here, to run once:
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);

  analogWrite(E1W, 60);
  pinMode(RAD, OUTPUT);
  Serial.begin(9600);
  lcd.begin(16, 2);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("");

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }

  server.on("/", handleRoot);
  server.on("/inline", []() {
    server.send(200, "text/plain", "this works as well");
  });
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {  // put your main code here, to run repeatedly:
  server.handleClient();
  delay(2);
  Serial.print("Attempting to connect to SSID: ");
  Serial.println(SECRET_SSID);
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);  // Connect to WPA/WPA2 network. Change this line if using open or WEP network
    Serial.print(".");
    delay(5000);
  }
  Serial.println("\nConnected.");
  sensor_in();
  if (LS < 6) {
    test = true;
  } else {
    test = false;
  }
  if (Tin <= 22) {
    digitalWrite(RAD, HIGH);
  } else if (Tin >= 24) {
    fan(200, test);
  }
  if (CO2 >= 200) {
    fan(125, test);
  }
  if (Hin >= 53) {
    digitalWrite(RAD, HIGH);
    fan(200, test);
  }

  if (Tin > 22 && Tin < 24 && Hin < 70 && CO2 < 400) {
    fan_off();
    RPM = 0;
    digitalWrite(RAD, LOW);
  }
}

void sensor_in() {
  uint8_t RADS;
  statusCode = ThingSpeak.readMultipleFields(weatherStationChannelNumber);
    
    if(statusCode == 200)
    {
      Hex=ThingSpeak.getFieldAsInt(field[6]);
      Tex=ThingSpeak.getFieldAsInt(field[7]);
      LS=ThingSpeak.getFieldAsInt(field[3]);
    }
  DHT.read(DHT11in_PIN);
  int quality = sensor.slope();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("inT: ");
  lcd.print(DHT.temperature);
  lcd.print("C,");
  lcd.setCursor(10, 0);
  lcd.print("inH:");
  if (DHT.humidity > 99) {
    lcd.print("99");
  } else {
    lcd.print(DHT.humidity);
  }
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("CO2: ");
  lcd.print(sensor.getValue());
  lcd.setCursor(10, 1);
  lcd.print("UV: ");
  
  lcd.print(UV_value);
  if (quality == AirQualitySensor::FORCE_SIGNAL) {
    Serial.print("High pollution!, Force signal active.");
  } else if (quality == AirQualitySensor::HIGH_POLLUTION) {
    Serial.print("High\n");
  } else if (quality == AirQualitySensor::LOW_POLLUTION) {
    Serial.print("Low\n");
  } else if (quality == AirQualitySensor::FRESH_AIR) {
    Serial.print("Fresh\n");
  }

  Tin = DHT.temperature;
  Hin = DHT.humidity;
  CO2 = sensor.getValue();
  LS = UV_value;
if(RAD==HIGH){
  RADS=1;
}
else{
  RADS=0;
}
  ThingSpeak.setField(1, Tin);
  ThingSpeak.setField(2, Hin);
  ThingSpeak.setField(3, CO2);
  ThingSpeak.setField(5, RPM);
  ThingSpeak.setField(8, RADS);
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  
  delay(1000);
}

void fan(int x, bool test) {
  uint8_t a;
  fan_stat = true;
  if (test == true) {
    a = x / 2;
  } else {
    a = x;
  }
  analogWrite(E2F, a);
  RPM = 9.149*a;  //RPM max: 2333
  return;
}

void fan_off() {
  analogWrite(E2F, 0);
  fan_stat = false;
}