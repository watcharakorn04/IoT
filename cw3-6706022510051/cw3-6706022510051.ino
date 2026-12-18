#define gre_led 2
#define yel_led 3
#define red_led 4
#define btn_pin 8

int pressCount = 0;

void setup()
{
  Serial.begin(9600);

  pinMode(btn_pin, INPUT_PULLUP);
  pinMode(gre_led, OUTPUT);
  pinMode(yel_led, OUTPUT);
  pinMode(red_led, OUTPUT);
}

void loop(){
  int btnState = digitalRead(btn_pin);

  if (btnState == LOW){
    pressCount = 1;
    delay(200);

    for (int i = 0; i < 100; i++){
      if (digitalRead(btn_pin) == LOW){
        pressCount++;
        delay(200);
      }
      delay(10);
    }
  }

  if (pressCount > 3){
    pressCount = 0;
  } 

  if (pressCount == 1){
    digitalWrite(red_led, HIGH);
    digitalWrite(yel_led, LOW);
    digitalWrite(gre_led, LOW);

    Serial.print("Red ON : ");
  } else if (pressCount == 2){
    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, HIGH);
    digitalWrite(gre_led, LOW);

    Serial.print("Yellow ON : ");
  } else if (pressCount == 3){
    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, LOW);
    digitalWrite(gre_led, HIGH);

    Serial.print("Green ON : ");
  } else {
    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, LOW);
    digitalWrite(gre_led, LOW);
  }

  Serial.println(pressCount);
  delay(50);
}