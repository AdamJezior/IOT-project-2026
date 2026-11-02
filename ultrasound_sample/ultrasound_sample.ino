const int TRIG_PIN=5;
const int ECHO_PIN=18;
long duration;
float cms, inch;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration= pulseIn(ECHO_PIN, HIGH);

  cms= (duration/2)/29.1;
  inch= (duration/2)/74;

  Serial.print(inch);
  Serial.print("inch,");
  Serial.print(cms);
  Serial.print("cm");
  Serial.println();

  delay(250);
}
