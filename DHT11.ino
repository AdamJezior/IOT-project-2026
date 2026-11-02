
int DHT11inT() {
 DHT.read(DHT11in_PIN);
 Serial.println("temp: ");
 Serial.println(DHT.temperature);
 delay(1000);
 return DHT.temperature;
}
int DHT11inH() {
 DHT.read(DHT11in_PIN);
 Serial.println("humidity: ");
 Serial.println(DHT.humidity);
 delay(1000);
 return DHT.humidity;
}


int DHT11exT() {
 DHT.read(DHT11ex_PIN);
 Serial.println("temp: ");
 Serial.println(DHT.temperature);
 delay(1000);
 return DHT.temperature;
}
int DHT11exH() {
 DHT.read(DHT11ex_PIN);
 Serial.println("humidity: ");
 Serial.println(DHT.humidity);
 delay(1000);
 return DHT.humidity;
}