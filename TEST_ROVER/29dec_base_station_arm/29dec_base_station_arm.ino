#include <PS4Controller.h>
#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>

#define NAV_SLAVE_ADDR 8
#define size 5   // FIXED (was 8, but index 8 is used)

// LoRa pins
#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 4

#define LORA_FREQ 433E6
#define LORA_SF 7
#define LORA_SYNC 0xA5

byte ps4Data[size]  = {0};
byte sendData[size] = {0};
uint8_t nav_data[2] = {0};

#define chooseButton_0 B11101111  //choose the button which needs to be used;  0: not to be used; 1: to be used
#define chooseButton_1 B00000000  //choose the button which needs to be used;  0: not to be used; 1: to be used
#define chooseButton_2 B01101100  //choose the button which needs to be used;  0: not to be used; 1: to be used
#define buttonMode_0   B00000000  // 0: on press; 1: on click
#define buttonMode_1   B10111111  // 0: on press; 1: on click
#define buttonDown_0   B11111111  // 0: button released; 1: button pressed
#define buttonDown_1   B11111111  // 0: button released; 1: button pressed
#define printData_0    B00000001  // choose which button data to be printed
#define printData_1    B00000000  // choose which button data to be printed
#define printData_2    B00000000  // choose which button data to be printed
int bytesToSend =      0;
int l2, r2, diff;
int val;

volatile bool safeMode = false;   // FIXED

void handleToggle() {
  if (PS4.event.button_down.cross) {
    Serial.println("CROSS EVENT FIRED");

    safeMode = !safeMode;

    if (safeMode) {
      PS4.setLed(255, 0, 0);
      Serial.println("SAFE MODE");
    } else {
      PS4.setLed(0, 0, 255);
      Serial.println("NORMAL MODE");
    }

    PS4.sendToController();
  }
}


void psData(){

  handleToggle();
  memset(ps4Data, 0, size);

  if (safeMode) {
    return;
  }

  //Buttons data
  if(buttonMode_0 & 1 && chooseButton_0 & 1){                //up button
    ps4Data[0] |= buttonDown_0 & 1 ? PS4.event.button_down.up : PS4.event.button_up.up;
    if(printData_0 & 1 && ps4Data[0] & 1) Serial.println("Up click");
  }
  else if(chooseButton_0 & 1){
    ps4Data[0] |=  PS4.Up();
    if(printData_0 & 1 && ps4Data[0] & 1) Serial.println("Up press");
  }
  
  if(buttonMode_0 & 1 << 1 && chooseButton_0 & 1 << 1){      //right button
    ps4Data[0] |= (buttonDown_0 & 1 << 1 ? PS4.event.button_down.right : PS4.event.button_up.right) << 1;
    if(printData_0 & 1 << 1 && ps4Data[0] & 1 << 1) Serial.println("Right click");
  }
  else if(chooseButton_0 & 1 << 1){
    ps4Data[0] |=  PS4.Right() << 1;
    if(printData_0 & 1 << 1 && ps4Data[0] & 1 << 1) Serial.println("Right press");
  }
  if(buttonMode_0 & 1 << 2 && chooseButton_0 & 1 << 2){      //down button
    ps4Data[0] |= (buttonDown_0 & 1 << 2 ? PS4.event.button_down.down : PS4.event.button_up.down) << 2;
    if(printData_0 & 1 << 2 && ps4Data[0] & 1 << 2) Serial.println("Down click");
  }else if(chooseButton_0 & 1 << 2){
    ps4Data[0] |=  PS4.Down() << 2;
    if(printData_0 & 1 << 2 && ps4Data[0] & 1 << 2) Serial.println("Down press");
  }
  if(buttonMode_0 & 1 << 3 && chooseButton_0 & 1 << 3){      //left button
    ps4Data[0] |= (buttonDown_0 & 1 << 3 ? PS4.event.button_down.left : PS4.event.button_up.left) << 3;
    if(printData_0 & 1 << 3 && ps4Data[0] & 1 << 3) Serial.println("Left click");
  }
  else if(chooseButton_0 & 1 << 3){
    ps4Data[0] |=  PS4.Left() << 3;
    if(printData_0 & 1 << 3 && ps4Data[0] & 1 << 3) Serial.println("Left press");
  }
  if(buttonMode_0 & 1 << 4 && chooseButton_0 & 1 << 4){      //triangle button
    ps4Data[0] |= (buttonDown_0 & 1 << 4 ? PS4.event.button_down.triangle : PS4.event.button_up.triangle) << 4;
    if(printData_0 & 1 << 4 && ps4Data[0] & 1 << 4) Serial.println("Triangle click");
  }
  else if(chooseButton_0 & 1 << 4){
    ps4Data[0] |=  PS4.Triangle() << 4;
    if(printData_0 & 1 << 4 && ps4Data[0] & 1 << 4) Serial.println("Triangle press");
  }
  if(buttonMode_0 & 1 << 5 && chooseButton_0 & 1 << 5){      //circle button
    ps4Data[0] |= (buttonDown_0 & 1 << 5 ? PS4.event.button_down.circle : PS4.event.button_up.circle) << 5;
    if(printData_0 & 1 << 5 && ps4Data[0] & 1 << 5) Serial.println("Circle click");
  }
  else if(chooseButton_0 & 1 << 5){
    ps4Data[0] |=  PS4.Circle() << 5;
    if(printData_0 & 1 << 5 && ps4Data[0] & 1 << 5) Serial.println("Circle press");
  }
  if(buttonMode_0 & 1 << 6 && chooseButton_0 & 1 << 6){      //cross button
    ps4Data[0] |= (buttonDown_0 & 1 << 6 ? PS4.event.button_down.cross : PS4.event.button_up.cross) << 6;
    if(printData_0 & 1 << 6 && ps4Data[0] & 1 << 6) Serial.println("Cross click");
  }
  else if(chooseButton_0 & 1 << 6){
    ps4Data[0] |=  PS4.Cross() << 6;
    if(printData_0 & 1 << 6 && ps4Data[0] & 1 << 6) Serial.println("Cross press");
  }
  if(buttonMode_0 & 1 << 7 && chooseButton_0 & 1 << 7){        //square button
    ps4Data[0] |= (buttonDown_0 & 1 << 7 ? PS4.event.button_down.square : PS4.event.button_up.square) << 7;
    if(printData_0 & 1 << 7 && ps4Data[0] & 1 << 7) Serial.println("Square click");
  }
  else if(chooseButton_0 & 1 << 7){
    ps4Data[0] |=  PS4.Square() << 7;
    if(printData_0 & 1 << 7 && ps4Data[0] & 1 << 7) Serial.println("Square press");
  }
  if(buttonMode_1 & 1 && chooseButton_1 & 1){                //L1 button
    ps4Data[1] |= (buttonDown_1 & 1? PS4.event.button_down.l1 : PS4.event.button_up.l1);
    if(printData_1 & 1 && ps4Data[1] & 1) Serial.println("L1 click");
  }
  else if(chooseButton_1 & 1){
    ps4Data[1] |=  PS4.L1();
    if(printData_1 & 1 && ps4Data[1] & 1) Serial.println("L1 press");
  }
  if(buttonMode_1 & 1 << 1 && chooseButton_1 & 1 << 1){      //R1 button
    ps4Data[1] |= (buttonDown_1 & 1 << 1 ? PS4.event.button_down.r1 : PS4.event.button_up.r1) << 1;
    if(printData_1 & 1 << 1 && ps4Data[1] & 1 << 1) Serial.println("R1 click");
  }
  else if(chooseButton_1 & 1 << 1){
    ps4Data[1] |=  PS4.R1() << 1;
    if(printData_1 & 1 << 1 && ps4Data[1] & 1 << 1) Serial.println("R1 press");
  }
  if(buttonMode_1 & 1 << 2 && chooseButton_1 & 1 << 2){      //L3 button
    ps4Data[1] |= (buttonDown_1 & 1 << 2 ? PS4.event.button_down.l3 : PS4.event.button_up.l3) << 2;
    if(printData_1 & 1 << 2 && ps4Data[1] & 1 << 2) Serial.println("L3 click");
  }
  else if(chooseButton_1 & 1 << 2){
    ps4Data[1] |=  PS4.L3() << 2;
    if(printData_1 & 1 << 2 && ps4Data[1] & 1 << 2) Serial.println("L3 press");
  }
  if(buttonMode_1 & 1 << 3 && chooseButton_1 & 1 << 3){      //R3 button
    ps4Data[1] |= (buttonDown_1 & 1 << 3 ? PS4.event.button_down.r3 : PS4.event.button_up.r3) << 3;
    if(printData_1 & 1 << 3 && ps4Data[1] & 1 << 3) Serial.println("R3 click");
  }
  else if(chooseButton_1 & 1 << 3){
    ps4Data[1] |=  PS4.R3() << 3;
    if(printData_1 & 1 << 3 && ps4Data[1] & 1 << 3) Serial.println("R3 press");
  }
  if(buttonMode_1 & 1 << 4 && chooseButton_1 & 1 << 4){      //share button
    ps4Data[1] |= (buttonDown_1 & 1 << 4 ? PS4.event.button_down.share : PS4.event.button_up.share) << 4;
    if(printData_1 & 1 << 4 && ps4Data[1] & 1 << 4) Serial.println("Share click");
  }
  else if(chooseButton_1 & 1 << 4){
    ps4Data[1] |=  PS4.Share() << 4;
    if(printData_1 & 1 << 4 && ps4Data[1] & 1 << 4) Serial.println("Share press");
  }
  if(buttonMode_1 & 1 << 5 && chooseButton_1 & 1 << 5){      //options button
    ps4Data[1] |= (buttonDown_1 & 1 << 5 ? PS4.event.button_down.options : PS4.event.button_up.options) << 5;
    if(printData_1 & 1 << 5 && ps4Data[1] & 1 << 5) Serial.println("Option click");
  }
  else if(chooseButton_1 & 1 << 5){
    ps4Data[1] |=  PS4.Options() << 5;
    if(printData_1 & 1 << 5 && ps4Data[1] & 1 << 5) Serial.println("Option press");
  }
  if(buttonMode_1 & 1 << 6 && chooseButton_1 & 1 << 6){      //touchpad button
    ps4Data[1] |= (buttonDown_1 & 1 << 6 ? PS4.event.button_down.touchpad : PS4.event.button_up.touchpad) << 6;
    if(printData_1 & 1 << 6 && ps4Data[1] & 1 << 6) Serial.println("Touchpad click");
  }
  else if(chooseButton_1 & 1 << 6){
    ps4Data[1] |=  PS4.Touchpad() << 6;
    if(printData_1 & 1 << 6 && ps4Data[1] & 1 << 6) Serial.println("Touchpad press");
  }
  if(buttonMode_1 & 1 << 7 && chooseButton_1 & 1 << 7){      //ps button
    ps4Data[1] |= (buttonDown_1 & 1 << 7 ? PS4.event.button_down.ps : PS4.event.button_up.ps) << 7;
    if(printData_1 & 1 << 7 && ps4Data[1] & 1 << 7) Serial.println("PS click");
  }
  else if(chooseButton_1 & 1 << 7){
    ps4Data[1] |=  PS4.PSButton() << 7;
    if(printData_1 & 1 << 7 && ps4Data[1] & 1 << 7) Serial.println("PS press");
  }
  // if(buttonMode_1 & 1 << 7 && chooseButton_1 & 1 << 7){      //battery option
  //   ps4Data[1] |= (buttonDown_1 & 1 << 7 ? PS4.event.button_down.ps : PS4.event.button_up.ps) << 7;
  //   if(printData_1 & 1 << 7 && ps4Data[1] & 1 << 7) Serial.println("PS click");
  // }
  // else if(chooseButton_1 & 1 << 7){
  //   ps4Data[1] |=  PS4.PSButton() << 7;
  //   if(printData_1 & 1 << 7 && ps4Data[1] & 1 << 7) Serial.println("PS press");
  // }

  if(chooseButton_2 & 1){
    val = PS4.L2Value();
     if(abs(val) < 10)
      val = 0;
    ps4Data[2] = val;
    if(printData_2 & 1) Serial.print(ps4Data[2] + String("  "));
  }
  if(chooseButton_2 & 1 << 1){
    val = PS4.R2Value();
    if(abs(val) < 10)
    val = 0;
    ps4Data[3] = val;
    if(printData_2 & 1 << 1) Serial.print(ps4Data[3] + String("  "));
  }
  if(chooseButton_2 & 1 << 2){
    val = PS4.LStickX();
    if(abs(val) < 10)
      val = 0;
    ps4Data[4] = val;
    if(printData_2 & 1 << 2) Serial.print(ps4Data[4] + String("  "));
  }
  if(chooseButton_2 & 1 << 3){
    val = PS4.LStickY();
    if(abs(val) < 10)
      val = 0;
    ps4Data[5] = val;
    if(printData_2 & 1 << 3) Serial.print(ps4Data[5] + String("  "));
  }
  if(chooseButton_2 & 1 << 4){
    val = PS4.RStickX();
       if(abs(val) < 10)
      val = 0;
     ps4Data[6] = val;
    if(printData_2 & 1 << 4) Serial.print(ps4Data[6] + String("  "));
  }
  if(chooseButton_2 & 1 << 5){
    val = PS4.RStickY();
    if(abs(val) < 10)
      val = 0;
    ps4Data[7] = val;

    if(printData_2 & 1 << 5) Serial.print(ps4Data[7] + String("  "));
  }
  if(chooseButton_2 & 1 << 6){
    r2 = PS4.R2Value();
    l2 = PS4.L2Value();
    diff = r2 - l2;
    diff = map(diff, -255, 255, -127, 128);
    if(abs(diff) < 10)
      diff = 0;

    // Serial.println((String)r2 + "   " + l2+"    "+diff);
    ps4Data[8] = diff; 
    if(printData_2 & 1 << 6) Serial.print(ps4Data[8] + String("  "));
  }

  // Serial.println();
}




int dataToSend(){
    int i = 0;
    // if(ps4Data[0] || ps4Data[1] || ps4Data[2] || ps4Data[3] || ps4Data[4] || ps4Data[5] || ps4Data[6] || ps4Data[7] || ps4Data[8] ){
    //    ps4Data[0] |= (1 << 4);
    //    Serial.println("high bit!!");
    // }

    // else {
    //   ps4Data[0] &= ~(1 << 4);
    // }

    if(chooseButton_0){
      sendData[i] = ps4Data[0];
      i++;
    }
    if(chooseButton_1){
      sendData[i] = ps4Data[1];
      i++;
    }
    if(chooseButton_2 & 1){
      sendData[i] = ps4Data[2];
      i++;
    }
    if(chooseButton_2 & 1 << 1){
      sendData[i] = ps4Data[3];
      i++;
    }
    if(chooseButton_2 & 1 << 2){
      sendData[i] = ps4Data[4];
      i++;
    }
    if(chooseButton_2 & 1 << 3){
      sendData[i] = ps4Data[5];
      i++;
    }
    if(chooseButton_2 & 1 << 4){
      sendData[i] = ps4Data[6];
      i++;
    }
    if(chooseButton_2 & 1 << 5){
      sendData[i] = ps4Data[7];
      i++;
    }
    if(chooseButton_2 & 1 << 6){
      sendData[i] = ps4Data[8];
      i++;
    }
    // Serial.println(i);
    return i;
  
}

void read_navigation_data() 
{
    Wire.requestFrom(NAV_SLAVE_ADDR, 3);

    int i = 0;
    while (Wire.available() && i < 3)
    {
        nav_data[i] = Wire.read();
        i++;
    }
    // if(abs(nav_data[0])  <DEADZONE) nav_data[0] = 0;
    // if(abs(nav_data[1])  <DEADZONE) nav_data[1] = 0;
    // if(abs(nav_data[2])  <DEADZONE) nav_data[2] = 0;
    // if(abs(nav_data[3])  <DEADZONE) nav_data[3] = 0;

 Serial.println((String)"   ||    NAV -> BTNS: " + nav_data[0] +"  || X: " + nav_data[1] + " Y : " + nav_data[2] );

}


void send_lora_packet(int len) {
  LoRa.beginPacket();
  LoRa.write((uint8_t*)nav_data,3);
  LoRa.write(sendData, len);   // FIXED
  digitalWrite(15, HIGH);
  LoRa.endPacket();
  memset(ps4Data, 0, size);
}

// void onConnect(){
//   Serial.println("Connected");
//   // PS4.setLed(150,0,50);
//   PS4.sendToController();
// }

void setup() {
  Serial.begin(115200);
  pinMode(15, OUTPUT);

  Wire.begin();

  PS4.begin();
  PS4.attach(psData);
  // PS4.attachOnConnect(onConnect);
  while (!PS4.isConnected());
  // delay(1000);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  LoRa.setSyncWord(LORA_SYNC);
}

void loop() {
  if (!PS4.isConnected()) return;

  read_navigation_data();

  bytesToSend = dataToSend();

  if (safeMode) {
    memset(sendData, 0, bytesToSend);
  }

  send_lora_packet(bytesToSend);

  delay(10);
  //  Serial.println((String)"   ||    NAV -> X: " + nav_data[0] +"  || Y: " + nav_data[1] );
  digitalWrite(15, LOW);

}