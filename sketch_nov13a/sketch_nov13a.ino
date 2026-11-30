#include "rgb_lcd.h"

rgb_lcd lcd;

const int colorR = 255;
const int colorG = 0;
const int colorB = 0;

#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11in_PIN 12


void setup(){
  lcd.begin(16, 2);
 lcd.setRGB(colorR, colorG, colorB);
}

void loop(){
  tempin_warn = DHT11inT();
string a;
a="temp: "+ tempin_warn;
LCD_print(a,"");
}


void LCD_print(String a,String b){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(a);
    lcd.setCursor(0,1);
    lcd.print(b);
    return;
}

int DHT11inT() {
 DHT.read(DHT11in_PIN);
 Serial.println("temp: ");
 Serial.println(DHT.temperature);
 delay(1000);
 return DHT.temperature;
}