#include <Wire.h>
// #include "BTS7960.h"
#include "TA_CYTRON.h"

#define ESP_ADDR 8      // ESP32 Rover address
#define ARM_TEENSY_ADDR 9 // Arm Teensy I2C address
#define PWM_MAX 95
#define DEADZONE 30

bool pwmFlag = false;

// LEFT MOTORS
#define LF_PWM 0
#define LF_DIR 1
#define LM_PWM 7
#define LM_DIR 6
#define LR_PWM 5
#define LR_DIR 4

// RIGHT MOTORS
#define RF_PWM 8
#define RF_DIR 9
#define RM_PWM 10
#define RM_DIR 11
#define RR_PWM 22
#define RR_DIR 23

// Motor Objects
TA_Cytron motorLF(LF_PWM, LF_DIR, 1);
TA_Cytron motorLM(LM_PWM, LM_DIR, 0);
TA_Cytron motorLR(LR_PWM, LR_DIR, 1);

TA_Cytron motorRF(RF_PWM, RF_DIR, 1);
TA_Cytron motorRM(RM_PWM, RM_DIR, 1);
TA_Cytron motorRR(RR_PWM, RR_DIR, 1);


uint8_t rx_data[8];

// Navigation bytes
uint8_t nav_data[3];   // BUTTONS,NAV_X, NAV_Y

// Arm bytes to forward
uint8_t arm_data[5];   // Remaining 9 bytes

int8_t x = 0, y = 0;
int8_t prev_x, prev_y = 0;
uint8_t buttons;
bool test;

//-----------------------------------------------------
void stopMotors() {
  motorLF.rotate(0);
  motorLM.rotate(0);
  motorLR.rotate(0);
  motorRF.rotate(0);
  motorRM.rotate(0);
  motorRR.rotate(0);
}

void setLeftMotors(int speed) {
  motorLF.rotate(speed);
  motorLM.rotate(speed);
  motorLR.rotate(speed);
}

void setRightMotors(int speed) {
  motorRF.rotate(speed);
  motorRM.rotate(speed);
  motorRR.rotate(speed);
}

//-----------------------------------------------------
void setup() {
  Serial.begin(115200);
  Wire1.begin();
  Wire2.begin();

  stopMotors();

  pinMode(13,OUTPUT);
  digitalWrite(13,HIGH);

  Serial.println("Ganpati Bappa Morya!!");
}

//-----------------------------------------------------
void loop() {

  // Request ALL 13 BYTES from Rover ESP
  Wire2.requestFrom(ESP_ADDR, 8);

  int i = 0;
  if(Wire2.available()){
    while (Wire2.available() && i < 8) {
      pwmFlag = true;
      rx_data[i] = Wire2.read();
      i++;

      // digitalWrite(33, HIGH);
    }
  }
 else{
    pwmFlag = false;
    Serial.println("BYTE SKIPPING!!");
  }

  // Extract NAV bytes
  nav_data[0] = rx_data[0]; // ASTRO BUTTONS
  nav_data[1] = rx_data[1]; // X
  nav_data[2] = rx_data[2];// Y

  buttons = nav_data[0];

  test = ((buttons & (1 << 0)) ? 1 : 0);
  // right = ((buttons & (1 << 1)) ? 1 : 0);
  // down = ((buttons & (1 << 2)) ? 1 : 0);
  // left = ((buttons & (1 << 3)) ? 1 : 0);
  // triangle = ((buttons & (1 << 4)) ? 1 : 0);
  // circle = ((buttons & (1 << 5)) ? 1 : 0);
  // cross = ((buttons & (1 << 6)) ? 1 : 0);
  // square = ((buttons & (1 << 7)) ? 1 : 0);
  

  // Extract ARM bytes (9 bytes)
  for (int j = 0; j < 5; j++) {
    arm_data[j] = rx_data[3 + j];
  }

  // Send arm data to second Teensy using ONE LINE
  Wire1.beginTransmission(ARM_TEENSY_ADDR);
  Wire1.write(arm_data, 5);   // ***
  Wire1.endTransmission();

  // Convert joystick values
  int X = nav_data[1];
  int Y = nav_data[2];

  x = (X > 127) ? X - 256 : X;
  y = (Y > 127) ? Y - 256 : Y;

  // Deadzone
  if (abs(x) < DEADZONE) x = 0;
  if (abs(y) < DEADZONE) y = 0;

  // Differential drive mixing
  int leftSpeed  = constrain(map(y + x, -127, 127, -PWM_MAX, PWM_MAX), -PWM_MAX, PWM_MAX);
  int rightSpeed = constrain(map(y - x, -127, 127, -PWM_MAX, PWM_MAX), -PWM_MAX, PWM_MAX);

   if (x == 0 && y == 0) {
    stopMotors();
  } 
  else if (!pwmFlag){
    // stopMotors();
    x = prev_x;
    y = prev_y;
    Serial.println("asdfghjk");
    }
  else {
    if(test == 1){
    setLeftMotors(leftSpeed);
    setRightMotors(rightSpeed);
    }
    else{
      stopMotors();
    }
  }

  // DEBUG
  Serial.print((String)"X : "+ x + " Y:  "+y + " L : "  +leftSpeed +" R : " + rightSpeed + "     || ARM :   || " );

  for(int i = 0; i<5; i++){
    Serial.print(arm_data[i]);
    Serial.print("    ");
  }
  Serial.println();

  prev_x = x;
  prev_y = y;


  delay(20);
}