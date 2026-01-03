#include <math.h>
#include <Encoder.h>
#include <Wire.h>
#include <CytronMotorDriver.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40, Wire2);

// ===== SERVO CONFIG =====
#define SERVO_CHANNEL 1  // PCA9685 channel (0–15)
#define SERVO_MIN 150
#define SERVO_MAX 600

float servo_angle = 90;  // start position
float servo_step = 1;    // speed (degrees per press)

#define slave_addr 9

Encoder shoulder(36, 37);
Encoder wrist(40, 41);
Encoder elbow(39, 38);
Encoder turret(30, 31);

CytronMD motorShoulder(PWM_DIR, 2, 3);
CytronMD motorElbow(PWM_DIR, 7, 6);
CytronMD motorWrist(PWM_DIR, 5, 4);
CytronMD motorTurret(PWM_DIR, 0, 1);
CytronMD motorRoll(PWM_DIR, 8, 9);
CytronMD motorGrip(PWM_DIR, 11, 10);

float Shoulder;
float Elbow;
float Wrist;
float Turret;

float a1;
float a2;
float angle1;
float angle2;
float angle3;
float angle4;
float pos;  // z

float pwm = 0;

float d1;
float d2;

float A;
float B;

float x;
float y;
float x2;
float y2;
float x3;
float y3;

float length1 = 45;
float length2 = 48;
float length3 = 15;

float X;
float Y;

int8_t lx;
int8_t ly;
int8_t ry;
int8_t omegi;

uint8_t buttons;
// bool L1;
// bool R1;

double L_joystick_x;
double L_joystick_y;
double R_joystick_x;
double R_joystick_y;

bool right;
bool down;
bool up;
bool left;
bool square;
bool cross;
bool circle;
// bool triangle;
bool test

double k = 0.0002;

double x_target = 75;
double y_target = 22;
double z_target = 0;
double theta_target = 0;

double prev_x_target;
double prev_y_target;
double prev_z_target;
double prev_theta_target;

float error1 = 1, error2 = 1;
float prev1 = 0, prev2 = 0;

bool manual_turret = false;

float ticks = 0;

float old_z_target = 0;

float ne = 0;

float current = 0;

bool flag = false;

float pwm2, pwm3;

uint8_t data[5] = { 0 };


void move(float x, float y, float z, float theta) {

  find_ik_3(x, y, z, theta);
}

void find_ik_2(float x, float y, float angle) {

  x3 = x - (length3 * cos(radians(angle)));
  y3 = y - (length3 * sin(radians(angle)));

  d1 = sqrt(pow(x3, 2) + pow(y3, 2));

  a1 = degrees(atan2(y3, x3));
  a2 = degrees(acos((pow(d1, 2) + pow(length1, 2) - pow(length2, 2)) / (2 * d1 * length1)));
  angle1 = (a1 + a2);

  x2 = length1 * cos(radians(angle1));
  y2 = length1 * sin(radians(angle1));
  d2 = sqrt(pow(x - x2, 2) + pow(y - y2, 2));

  angle2 = (degrees(acos((pow(length2, 2) + pow(length1, 2) - pow(d1, 2)) / (2 * length2 * length1))));

  angle3 = angle - angle1 + 180.0 - angle2;
}

void find_ik_3(float x, float y, float z, float theta) {

  angle4 = degrees(atan2(z, x));
  find_ik_2(sqrt(pow(x, 2) + pow(z, 2)), y, theta);

  if (inside_ws()) {
    rotate();
  }

  else {

    x_target = prev_x_target;
    y_target = prev_y_target;
    z_target = prev_z_target;
    theta_target = prev_theta_target;

    Serial.println("coordinates out of workspace");
  }
}

bool inside_ws() {

  if (isnan(angle1) || isnan(angle2) || isnan(angle3) || isnan(angle4) || angle1 > 75 || angle2 > 160 || angle2 < 85) {

    Serial.println("coordinates out of workspace");
    motorShoulder.setSpeed(0);
    motorElbow.setSpeed(0);
    motorWrist.setSpeed(0);
    motorTurret.setSpeed(0);

    return false;
  }

  else {
    return true;
  }
}

void moveShoulder(float angle) {

  float error = angle - Shoulder;

  motorShoulder.setSpeed(constrain(-error * 200, -255, 255));
}

void moveElbow(float angle) {

  float error = angle - Elbow;

  motorElbow.setSpeed(constrain(-error * 200, -125, 125));
}

void moveWrist(float angle) {

  float error = angle - Wrist;

  motorWrist.setSpeed(constrain(error * 12, -30, 30));
}

void moveTurret(float angle) {

  float error = angle - Turret;

  motorTurret.setSpeed(constrain(error * 30, -70, 70));
}

void getAngles() {

  Shoulder = 75.0 - (shoulder.read() * (360.0 / 8192.0));
  Elbow = 85.0 + (elbow.read() * (360.0 / 8192.0));
  Wrist = (wrist.read() * (360.0 / 8192.0));
  Turret = (turret.read() * (360.0 / 460000.0));
  current = turret.read();
}

void rotate() {

  getAngles();

  /* Serial.print("angle 1 = ");
  Serial.print(angle1);
  Serial.print("      ");
  Serial.print("angle 2 = ");
  Serial.print(angle2);
  Serial.print("      ");
  Serial.print("angle3 = ");
  Serial.print(angle3);
  Serial.print("      ");
  Serial.print("angle4 = ");
  Serial.println(angle4);*/

  moveShoulder(angle1);
  moveElbow(angle2);
  moveWrist(-angle3);

  if (!manual_turret) {
    moveTurret(angle4);
  }

  //moveMotor(l7, l8, constrain(pos2, -50, 50));
}

void get_value() {
  int i = 0;

  while (Wire1.available() >= 5) {
    Wire1.readBytes(data, 5);
    buttons = data[0];
    lx = data[1];
    ly = data[2];
    ry = data[3];
    omegi = data[4];
    // Serial.println((String) " "  + lx + "  " + ly +"  "+ry+"  "+ omegi);
  }

  // buttons = data[0];
  //   lx = data[1];
  //   l_joystick_y = data[2];
  //   r_joystick_y = data[3];

  // buttons = Wire1.read();
  // l_joystick_x = Wire1.read();
  // l_joystick_y = Wire1.read();
  // r_joystick_y = Wire1.read();
  // omega = Wire1.read();

  // r_joystick_x = Wire.read();
  // L2 = Wire.read();
  // R2 = Wire.read();
  // L1 = Wire.read();
  // R1 = Wire.read();

  up = ((buttons & (1 << 0)) ? 1 : 0);
  right = ((buttons & (1 << 1)) ? 1 : 0);
  down = ((buttons & (1 << 2)) ? 1 : 0);
  left = ((buttons & (1 << 3)) ? 1 : 0);
  test = ((buttons & (1 << 4)) ? 1 : 0);
  circle = ((buttons & (1 << 5)) ? 1 : 0);
  cross = ((buttons & (1 << 6)) ? 1 : 0);
  square = ((buttons & (1 << 7)) ? 1 : 0);

  L_joystick_x = map(lx, -127, 127, -65, 65);
  L_joystick_y = map(ly, -127, 127, -100, 100);
  R_joystick_y = map(ry, -127, 127, -230, 230);

  // R_joystick_x = map(r_joystick_x, 0, 255, -75, 75);
  // L2 = map(L2, 0, 255, 0, 100);
  // R2 = map(R2, 0, 255, 0, 100);
}


void home() {

  while (error1 != 0) {

    Serial.println("shoulder going to home");
    float a = shoulder.read();
    motorShoulder.setSpeed(-255);

    delay(2000);
    float b = shoulder.read();
    error1 = a - b;
  }

  Serial.println("shoulder is now in home");

  motorShoulder.setSpeed(0);


  delay(500);

  while (error2 != 0) {

    Serial.println("elbow going to home");
    float a = elbow.read();
    motorElbow.setSpeed(125);
    delay(2000);

    float b = elbow.read();

    error2 = a - b;
  }

  Serial.println("elbow is now in home");

  motorElbow.setSpeed(0);
  motorShoulder.setSpeed(0);

  delay(100);

  shoulder.write(0);
  elbow.write(0);

  delay(100);
}

uint16_t angleToPulse(float angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}

void controlServo() {

  if (up) {
    servo_angle += servo_step;
    delay(10);
  }

  if (down) {
    servo_angle -= servo_step;
    delay(10);
  }

  servo_angle = constrain(servo_angle, 0, 180);

  uint16_t pulse = angleToPulse(servo_angle);
  pca.setPWM(SERVO_CHANNEL, 0, pulse);
}

void setup() {

  Serial.begin(115200);
  Wire1.begin(9);
  Wire1.onReceive(get_value);
  Wire2.begin();
  pca.begin();
  pca.setPWMFreq(50);
  delay(10);

  pca.setPWM(SERVO_CHANNEL, 0, angleToPulse(servo_angle));

  Serial.println("start");

  pinMode(13, OUTPUT);
  digitalWrite(13, HIGH);

  home();
}

void loop() {

  get_value();
  controlServo();

  if(test == 1){

  if (L_joystick_x > 20 || L_joystick_x < -20) {
    x_target += L_joystick_x * k;
  }

  if (L_joystick_y > 20 || L_joystick_y < -20) {
    y_target += L_joystick_y * k;
  }

  // if (L2 > 20) {
  //   z_target += L2 * k;
  // }

  // if (R2 > 20) {
  //   z_target -= R2 * k;
  // }


  if (R_joystick_y > 20 || R_joystick_y < -20) {
    theta_target += R_joystick_y * k;
  }


  /* if (L1) {
    manual_turret = true;
    pwm += 0.15;
   motorTurret.setSpeed(pwm);
   flag = true;
    delay(2);
    z_target = 0;
  }



   if (R1) {
    manual_turret = true;
    pwm -= 0.15;
   motorTurret.setSpeed(pwm);
   flag = true;
    delay(2);
    z_target = 0; 
  }



  else if(!R1 && !L1){
    manual_turret = false;
    pwm = 0;
    if(flag){
      turret.write(0);
      motorTurret.setSpeed(0);
    }

    flag = false;


    }*/


  if (square || circle) {
    manual_turret = true;

    if (square) pwm = 40;
    if (circle) pwm = -40;
    motorTurret.setSpeed(pwm);
    flag = true;
    z_target = 0;

  }

  else {
    manual_turret = false;
    pwm = 0;

    if (flag) {
      turret.write(0);
      motorTurret.setSpeed(0);
    }

    flag = false;
  }


  if (left) {
    //  pwm2 += 0.1;
    motorRoll.setSpeed(30);
  }

  else if (right) {
    motorRoll.setSpeed(-30);
  }

  else {

    motorRoll.setSpeed(0);
  }

  // if (triangle) {
  //   pwm3 += 0.2;
  //   motorGrip.setSpeed(constrain(pwm3, -50, 50));
  //   delay(2);
  // }

  // else if (cross) {
  //   pwm3 -= 0.2;
  //   motorGrip.setSpeed(constrain(pwm3, -50, 50));
  //   delay(2);
  // }

  // else {

  //   pwm3 = 0;
  //   motorGrip.setSpeed(pwm3);
  // }

  }
  

  Serial.print("X Target = ");
  Serial.print(x_target);
  Serial.print("       ");
  Serial.print("Y Target = ");
  Serial.print(y_target);
  Serial.print("       ");
  Serial.print("wrist ");
  Serial.print(Wrist);
  Serial.print("   ");
  Serial.print("shoulder ");
  Serial.print(Shoulder);
  Serial.print("   ");
  Serial.print("elbow ");
  Serial.print(Elbow);
  Serial.print("   ");
  Serial.print("Turret ");
  Serial.println(Turret);

  /*Serial.print(z_target);
  Serial.print("       ");
  Serial.print("theta Target = ");
  Serial.print(theta_target);
   Serial.print("       ");
  Serial.print("servo = ");
  Serial.print(servo_angle);
   Serial.print("       ");
   Serial.print("roll pwm = ");
  Serial.print(pwm2);
   Serial.print("       ");
  Serial.print("turret pwm = ");
  Serial.print(pwm);
  Serial.print("       ");
   Serial.print("omegi = ");
  Serial.print(omegi);
  Serial.println("               ");*/


  /* Serial.print("circle ");
  Serial.print(circle);
   Serial.print("       ");
  Serial.print("triangle ");
   Serial.print( triangle);
   Serial.print("       ");
    Serial.print("left ");
  Serial.print(left);
   Serial.print("       ");
  Serial.print("right ");
   Serial.println( right);*/

  /*Serial.print("z target ");
    Serial.print(z_target);
    Serial.print("   ");
    Serial.print("pwm ");
    Serial.print(pwm);
    Serial.print("   ");
    Serial.print("angle4 ");
    Serial.print(angle4);
    Serial.print("   ");
    Serial.print("ticks ");
    Serial.print(current);
    Serial.println("   ");*/
if(test == 1){
  move(x_target, y_target, z_target, theta_target);

  prev_x_target = x_target;
  prev_y_target = y_target;
  prev_z_target = z_target;
  prev_theta_target = theta_target;
}

  delay(10);
}