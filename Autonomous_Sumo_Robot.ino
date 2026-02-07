#include <Servo.h>
#include <IRremote.h>

// ir_remote 
const uint8_t RECV_PIN = 2;


const uint32_t ON_CODE  = 0xFFA25D;
const uint32_t OFF_CODE = 0xFFE21D;
const uint32_t second_scenario = 0xFF629D;

IRrecv irrecv(RECV_PIN); 
decode_results results;

// edit time in test
bool openingMove = true; 
unsigned long openingStartTime = 0;
const unsigned long scenario2_openingDuration = 1500;
const unsigned long scenario1_openingDuration = 1000;

int programRunning = 3;

// servoes
Servo L_servo, R_servo;
const int L_servo_pin = 31;
const int R_servo_pin = 30;

// ultrasonic_sensors
const int FR_TRIG = 48, FR_ECHO = 49;
const int FL_TRIG = 50, FL_ECHO =51 ;
const int R_TRIG  = 47, R_ECHO  = 46;
const int L_TRIG  = 44, L_ECHO  = 45;
const int B_TRIG  = 42, B_ECHO  = 43;

// ir_sensors
const int ir_back_right  = 34;
const int ir_back_left   = 35;
const int ir_front_right = 39;
const int ir_front_left  = 38;

// drivers
// Left motor pins.
const int L_LPWM = 10;
const int L_RPWM = 9;
const int L_EN = 39;

// Right motor pins.
const int R_LPWM = 6;
const int R_RPWM = 5;
const int R_EN = 40;

// ================= Setup =================
void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();

  // servoes setup
  L_servo.attach(L_servo_pin);
  R_servo.attach(R_servo_pin);

  // ultrasonic setup
  int trigPins[] = {FR_TRIG, FL_TRIG, R_TRIG, L_TRIG, B_TRIG};
  int echoPins[] = {FR_ECHO, FL_ECHO, R_ECHO, L_ECHO, B_ECHO};

  for (int i = 0; i < 5; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
  }

  // ir setup
  pinMode(ir_back_right, INPUT);
  pinMode(ir_back_left, INPUT);

  pinMode(ir_front_right, INPUT);
  pinMode(ir_front_left, INPUT);

  // drivers setup
  pinMode(L_LPWM, OUTPUT);
  pinMode(L_RPWM, OUTPUT);
  pinMode(R_LPWM, OUTPUT);
  pinMode(R_RPWM, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(R_EN, OUTPUT);

  digitalWrite(L_EN, HIGH);
  digitalWrite(R_EN, HIGH);
}

// Servo controls
void Close_Servo() {
  L_servo.write(180);
  R_servo.write(0);
}

void Open_Servo() {
  L_servo.write(75);
  R_servo.write(98);
}

// Motor setup.
void setMotor(int lpwm, int rpwm, int speed, bool forward) {
  speed = constrain(speed, 0, 255);
  analogWrite(lpwm, forward ? speed : 0);
  analogWrite(rpwm, forward ? 0 : speed);
}

// Motor movements
void Move_Forward() {
  setMotor(L_LPWM, L_RPWM, 255, true);
  setMotor(R_LPWM, R_RPWM, 255, true);
}

void Move_Backward() {
  setMotor(L_LPWM, L_RPWM, 255, false);
  setMotor(R_LPWM, R_RPWM, 255, false);
}

void Turn_Right() {
  setMotor(L_LPWM, L_RPWM, 255, true);
  setMotor(R_LPWM, R_RPWM, 200, false);
}

void Turn_Left() {
  setMotor(L_LPWM, L_RPWM, 200, false);
  setMotor(R_LPWM, R_RPWM, 255, true);
}

void Small_Turn_Right(int l_speed, int r_speed) {
  setMotor(L_LPWM, L_RPWM, map(l_speed,0,100,0,255), true);
  setMotor(R_LPWM, R_RPWM, map(r_speed,0,100,0,255), false);
}

void Small_Turn_Left(int l_speed, int r_speed) {
  setMotor(L_LPWM, L_RPWM, map(l_speed,0,100,0,255), false);
  setMotor(R_LPWM, R_RPWM, map(r_speed,0,100,0,255), true);
}

void Stop() {
  setMotor(L_LPWM, L_RPWM, 0, true);
  setMotor(R_LPWM, R_RPWM, 0, true);
}

// IR sensor checks
bool check_back_ir() {
  return digitalRead(ir_back_right) && digitalRead(ir_back_left);
}

bool check_front_ir() {
  return digitalRead(ir_front_right) && digitalRead(ir_front_left);
}

bool check_left_ir() {
  return digitalRead(ir_front_left) || digitalRead(ir_back_left);
}

bool check_right_ir() {
  return digitalRead(ir_front_right) || digitalRead(ir_back_right);
}

// Ultrasonic sensors
long microsecondsToCentimeters(long microseconds) {
  return microseconds  / 29 / 2;
}

double Check_ultra(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 12000); 
  if (duration == 0) return -1; 
  return (double)microsecondsToCentimeters(duration);
}

double Check_Front_Left_Ultra()  { return Check_ultra(FL_TRIG, FL_ECHO); }
double Check_Front_Right_Ultra() { return Check_ultra(FR_TRIG, FR_ECHO); }
double Check_Right_Ultra()       { return Check_ultra(R_TRIG,  R_ECHO);  }
double Check_Left_Ultra()        { return Check_ultra(L_TRIG,  L_ECHO);  }
double Check_Back_Ultra()        { return Check_ultra(B_TRIG,  B_ECHO);  }

// Detect objects
bool ultra_detect(double distance){
  return (distance > 0 && distance < 100);
}


bool right_target_detected(){
  return ultra_detect(Check_Right_Ultra());
}

bool front_right_detected() {
  return ultra_detect(Check_Front_Right_Ultra());
}

bool front_left_detected() {
  return ultra_detect(Check_Front_Left_Ultra());
}

bool left_target_detected(){
  return ultra_detect(Check_Left_Ultra());
}

bool back_target_detected(){
  return ultra_detect(Check_Back_Ultra());
}


//Logic 
char state = 'R';
void EnemyDetected()
{
    if (front_right_detected() && front_left_detected()) {
      Move_Forward();
    }
    else if (front_right_detected()) {
      Small_Turn_Right(80, 50);
    }
    else if (front_left_detected()) {
      Small_Turn_Left(50, 80);
    }
    else if (right_target_detected() || back_target_detected()) {
        Turn_Right();
        state = 'R';
    }
    else if (left_target_detected()) {
        Turn_Left();
        state = 'L';
    }
    else
    {
        if (state == 'R') {
            // spin right
            setMotor(L_LPWM, L_RPWM, 128, true);
            setMotor(R_LPWM, R_RPWM, 128, false);
        }
        else if (state == 'L') {
            // spin left
            setMotor(L_LPWM, L_RPWM, 128, false);
            setMotor(R_LPWM, R_RPWM, 128, true);
        }
    }
}



bool EdgeAvoidance() {
  if (!check_front_ir()) { Move_Backward(); return true; }
  if (!check_back_ir())  { Move_Forward();  return true; }
  if (!check_left_ir())  { Turn_Right();    return true; }
  if (!check_right_ir()) { Turn_Left();     return true; }
  return false;
}

void Opening_Move(int time) {
  if (openingStartTime == 0)
     openingStartTime = millis();
  Move_Forward();

  if (millis() - openingStartTime >= time) 
  {
    openingMove = false;
    openingStartTime = 0;
  }
}

// check ir_remote signal
void Check_ir_remote() 
{
  if (irrecv.decode(&results)) {
    uint32_t code = results.value;

    if (code == ON_CODE) { programRunning = 1; Open_Servo(); }
    if (code == second_scenario) { programRunning = 2; Open_Servo(); }
    if (code == OFF_CODE) { programRunning = 3; Close_Servo(); Stop();}

    irrecv.resume();
  }
}


void loop(){
  Check_ir_remote();
  if(programRunning ==1 || programRunning==2) {
     Serial.println("start");
    if(programRunning == 2 && openingMove){
      Opening_Move(scenario2_openingDuration);
      Serial.println("scenario2 started");
      return;  
    }

    if(programRunning == 1 && openingMove){
      Opening_Move(scenario1_openingDuration);
      Serial.println("scenario1 started");
      return;  
    }


    if(!EdgeAvoidance()) {
        EnemyDetected();
    }
  }
}