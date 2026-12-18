#define red_led 2
#define yel_led 3
#define tri_pin 13
#define ech_pin 12

long duration;
int distance;

void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600);
  pinMode(red_led, OUTPUT);
  pinMode(yel_led, OUTPUT);
  pinMode(tri_pin, OUTPUT);
  pinMode(ech_pin, INPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(tri_pin, LOW);
  delayMicroseconds(2);

  digitalWrite(tri_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(tri_pin, LOW);

  duration = pulseIn(ech_pin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | ");

  if (distance > 0 && distance <= 10){
    Serial.println("STOP!!!");
    digitalWrite(red_led, HIGH);
    digitalWrite(yel_led, HIGH);
    delay(100);
  
    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, LOW);
    delay(100);
  }else if (distance > 10 && distance <= 30){
    Serial.println("Danger!!");
    digitalWrite(red_led, HIGH);
    digitalWrite(yel_led, LOW);
    delay(150);

    digitalWrite(red_led, LOW);
    delay(150);
  }else if (distance > 30 && distance <= 50){
    Serial.println("Warning!");
    digitalWrite(yel_led, HIGH);
    digitalWrite(red_led, LOW);
    delay(200);

    digitalWrite(yel_led, LOW);
    delay(200);
  }else {
    Serial.println("Safe");
    digitalWrite(yel_led, HIGH);
    digitalWrite(red_led, LOW);
    delay(500);

    digitalWrite(yel_led, LOW);
    delay(500);
  }

}
