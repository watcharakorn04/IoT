#define potPin A0
#define r_led 8
#define y_led 7
#define g_led 2

int minldr = 1023;
int maxldr = 0;

void setup(){

  Serial.begin(9600);

  pinMode(r_led, OUTPUT);
  pinMode(y_led, OUTPUT);
  pinMode(g_led, OUTPUT);
}

void loop(){

  int ldrValue = analogRead(potPin);
  minldr = min(minldr, ldrValue);
  maxldr = max(maxldr, ldrValue);

  int percent = 0;
  if (maxldr > minldr) {
    percent = map(ldrValue, minldr, maxldr, 0, 100);
  }

  Serial.print("LDR = ");
  Serial.print(ldrValue);
  Serial.print(" | Light = ");
  Serial.print(percent);
  Serial.println("%");

  if(percent <= 30){
    digitalWrite(g_led, LOW);
    digitalWrite(r_led, LOW);

    digitalWrite(y_led, HIGH);
    delay(500);
    digitalWrite(y_led, LOW);
    delay(500);
  }else if(percent <= 60){
    digitalWrite(r_led, LOW);
    digitalWrite(y_led, LOW);

    digitalWrite(g_led, HIGH);
    delay(200);
  }else{
    digitalWrite(y_led, LOW);
    digitalWrite(g_led, LOW);

    digitalWrite(r_led, HIGH);
    delay(100);
    digitalWrite(r_led, LOW);
    delay(100);
  }

  delay(500);
  
}