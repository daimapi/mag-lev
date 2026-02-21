// ================= PIN =================
const int hallPin = A5;
const int pwmPin  = 3;

// ================= STATE =================
enum State {
  WAIT_MAGNET,
  CONTROL
};

State state = WAIT_MAGNET;

// ================= PARAM =================
const int START_PWM = 70;
const int MAGNET_THRESHOLD = 5;

float Kp = 2;

int pwmValue = 0;
float target = 70;

// PWM → Hall lookup (INT16 saves RAM)
int16_t hallLUT[256];
int16_t hallOffset = 508;
int c = 0;

// ================= SETUP =================
void setup() {

  pinMode(pwmPin, OUTPUT);
  Serial.begin(115200);
}

// ================= LOOP =================
void loop() {
  float sumhall = 0;
  float sumhallraw = 0;
  for (int j=0;j<10;j++) {
    sumhall += analogRead(hallPin) + (pwmValue*1.2006) - 500.0;
    sumhallraw += analogRead(hallPin);
    delay(10);
  }
  float avghall = sumhall/10.0*-1;
  float avghallraw = sumhallraw/10.0;
  float error = 0;

  switch(state) {
    
    case WAIT_MAGNET:

      analogWrite(pwmPin,0);

      if (abs(avghall) > MAGNET_THRESHOLD) {
        pwmValue = START_PWM;
        //analogWrite(pwmPin,pwmValue);
        state = CONTROL;
        delay(50);
      }
      break;

    case CONTROL:

      error = target - avghall;

      int p = constrain(pwmValue,1,254);

      float deltaPWM = Kp * error;
      //deltaPWM = constrain(deltaPWM,-5,5);

      pwmValue += deltaPWM;
      pwmValue = constrain(pwmValue,0,255);

      analogWrite(pwmPin,pwmValue);

      if (abs(avghall) < MAGNET_THRESHOLD/2) {
        analogWrite(pwmPin,0);
        pwmValue = 0;
        state = WAIT_MAGNET;
      }

      // ===== DEBUG PRINT =====
      break;
  }
  Serial.print("DATA,DATE,TIME,");
  Serial.print(c);
  Serial.print(',');
  Serial.print(avghallraw);
  Serial.print(",");
  Serial.print(avghall);
  Serial.print(',');
  Serial.print(pwmValue);
  Serial.print(',');
  Serial.println(error);
  delay(10);
  c++;
  delay(2);
}

// =======================================
// detect magnet direction
// =======================================