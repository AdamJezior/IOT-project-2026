#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11in_PIN 32

const int UV_probe = 33;
#include <WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h"

char ssid[] = SECRET_SSID;  // your network SSID (name)
char pass[] = SECRET_PASS;  // your network password
int keyIndex = 0;           // your network key Index number (needed only for WEP)
WiFiClient client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char *myWriteAPIKey = SECRET_WRITE_APIKEY;
int Tex, Hex;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  pinMode(UV_probe, INPUT);

  if(WiFi.status() != WL_CONNECTED){
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED){
      WiFi.begin(ssid, pass); // Connect to WPA/WPA2 network. Change this line if using open or WEP network
      Serial.print(".");
      delay(5000);     
    } 
    Serial.println("\nConnected");
  }
}

void loop() {
  // put your main code here, to run repeatedly:
   DHT.read(DHT11in_PIN);
uint8_t UV = (analogRead(UV_probe) / 409);
Hex=DHT.humidity;
Tex=DHT.temperature;
ThingSpeak.setField(4, UV);
ThingSpeak.setField(6, Hex);
ThingSpeak.setField(7, Tex);
Serial.print(Hex)

int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating external ESP channel. HTTP error code " + String(x));
  }

delay(5000);
}
