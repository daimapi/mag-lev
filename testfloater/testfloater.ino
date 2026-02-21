// ==================== 腳位設定 ====================
const int hallPin  = A5;   // SS49E
const int shuntPin = A6;   // 分流電阻
const int pwmPin   = 3;    // MOSFET Gate
int pwmValue = 60;
const float SHUNT_R = 0.1;
int c = 0;


void setup() {
  // put your setup code here, to run once:
  pinMode(pwmPin, OUTPUT);
  Serial.begin(115200);
  Serial.println("CLEARDATA");
}

void loop() {
  // put your main code here, to run repeatedly:

  analogWrite(pwmPin, pwmValue);
  // for (int i=0;i<20;i++) {
  //   int hallRaw  = analogRead(hallPin);
  //   int shuntRaw = analogRead(shuntPin);
  //   float vShunt = shuntRaw * (50 / 1023.0);
  //   float Icoil  = vShunt / SHUNT_R;
  //   int hallcor = hallRaw + (pwmValue*1.2848);
  //   Serial.print("DATA,DATE,TIME,");
  //   Serial.print(c);
  //   Serial.print(",");
  //   Serial.print(Icoil);
  //   Serial.print(",");
  //   Serial.print(pwmValue);
  //   Serial.print(",");
  //   Serial.print(hallRaw);
  //   Serial.print(",");
  //   Serial.println(hallcor);

  //   c++;
  //   delay(100);
  // }
  for (int i=0;i<100;i++) {
    float aIcoil[10];
    int ahallRaw[10];
    int ahallcor[10];
    for (int j=0;j<10;j++) {
      int hallRaw  = analogRead(hallPin);
      int shuntRaw = analogRead(shuntPin);
      float vShunt = shuntRaw * (50 / 1023.0);
      float Icoil  = vShunt / SHUNT_R;
      int hallcor = hallRaw + (pwmValue*1.2006);
      delay(10);
      aIcoil[j] = Icoil;
      ahallRaw[j] = hallRaw;
      ahallcor[j] = hallcor;
    }
    float sumIcoil = 0;
    int sumhallRaw = 0;
    int sumhallcor = 0;
    for (int j=0;j<10;j++) {
      sumIcoil += aIcoil[j];
      sumhallRaw += ahallRaw[j];
      sumhallcor += ahallcor[j];
    }
    Serial.print("DATA,DATE,TIME,");
    Serial.print(c);
    Serial.print(",");
    Serial.print(sumIcoil/10.0);
    Serial.print(",");
    Serial.print(pwmValue);
    Serial.print(",");
    Serial.print(sumhallRaw/10.0);
    Serial.print(",");
    Serial.println(sumhallcor/10.0);

    c++;
    delay(100);
  }
  //delay(100);
  while(pwmValue >= 255){}
  pwmValue++;
}
