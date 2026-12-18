#define potPin A0
int minldr = 1023;
int maxldr = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // 1. อ่านค่าแสงปัจจุบัน
  int ldrValue = analogRead(potPin);

  // 2. เก็บค่าต่ำสุดและสูงสุดที่วัดได้
  minldr = min(minldr, ldrValue);
  maxldr = max(maxldr, ldrValue);

  // 3. ป้องกันการหารด้วย 0 ในรอบแรกสุดที่ค่า min ยังเท่ากับ max
  int percent = 0;
  if (maxldr > minldr) {
    percent = map(ldrValue, minldr, maxldr, 0, 100);
  }

  // 4. แสดงผลออกทาง Serial Monitor
  Serial.print("LDR = ");
  Serial.print(ldrValue);
  Serial.print(" | Min = ");
  Serial.print(minldr);
  Serial.print(" | Max = ");
  Serial.print(maxldr);
  Serial.print(" | Light = ");
  Serial.print(percent);
  Serial.println("%");

  delay(500);
}
