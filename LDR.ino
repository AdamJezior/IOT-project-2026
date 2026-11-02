int UV_sense()
{
  float UV_value=(analogRead(UV_probe)/67.3-.09);
  Serial.println("UV index: ");
  Serial.println(UV_value);
  delay(1000);
  return UV_value;
}