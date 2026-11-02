int CO2_sensor(){
  int quality = sensor.slope();

    Serial.print("Sensor value: ");
    Serial.println(sensor.getValue());

    if (quality == AirQualitySensor::FORCE_SIGNAL) {
        Serial.println("High pollution! Force signal active.");
    } else if (quality == AirQualitySensor::HIGH_POLLUTION) {
        Serial.println("High pollution!");
    } else if (quality == AirQualitySensor::LOW_POLLUTION) {
        Serial.println("Low pollution!");
    } else if (quality == AirQualitySensor::FRESH_AIR) {
        Serial.println("Fresh air.");
    }

    delay(1000);
    return sensor.getValue();
}

/* float co_s=(analogRead(CO2_PROBE* .02875)-8.8);
  Serial.println("CO2 sensor: ");
  Serial.print(co_s);
  delay(1000);
  return co_s;*/