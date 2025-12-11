//Leds
const int green1 = 10;
const int green2 = 11;
const int red1 = 12;
const int red2 = 13;
const int speaker = 9;



//ultrasonic
const int trig_pin = 8;
const int echo_pin = 7;

long duration;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(echo_pin, INPUT);
  pinMode(trig_pin, OUTPUT);

  

  pinMode(green1, OUTPUT);
  pinMode(green2, OUTPUT);
  pinMode(red1, OUTPUT);
  pinMode(red2, OUTPUT);
  pinMode(speaker, OUTPUT);
  
  digitalWrite(trig_pin, LOW);
  digitalWrite(green1, LOW);
  digitalWrite(green2, LOW);
  digitalWrite(red1, LOW);
  digitalWrite(red2, LOW);
}

void loop() {
  // --- Trigger correctly ---
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(5);

  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);

  // --- Read echo with timeout ---
  duration = pulseIn(echo_pin, HIGH, 25000);
  if (duration == 0) {
    distance = 999;  // no reading → treat as far away
  } else {
    distance = duration * 0.034 / 2;
  }

  Serial.print("Distance: ");
  Serial.println(distance);

  // --- LED logic ---
  if (distance <= 20) {
    digitalWrite(red1, HIGH);
    digitalWrite(red2, HIGH);
    digitalWrite(green1, LOW);
    digitalWrite(green2, LOW);
    tone(speaker, 1000);
  } else {
    digitalWrite(green1, HIGH);
    digitalWrite(green2, HIGH);
    digitalWrite(red1, LOW);
    digitalWrite(red2, LOW);
    noTone(speaker);
  }
}


