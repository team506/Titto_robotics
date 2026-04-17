//--------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-- Titto DIY App Firmware Version 13 with standard baudrate of 9600 for Bluetooth BLE modules.
//-- Titto DIY invests time and resources providing open source code and hardware,  
//-- please support by purchasing kits from (https://www.ottodiy.com)
//-- Make sure to have installed all libraries: https://github.com/TittoDIY/TittoDIYLib
//-----------------------------------------------------------------
//-- If you wish to use this software under Open Source Licensing, you must contribute all your source code to the community and all text above must be included in any redistribution
//-- in accordance with the GPL when your application is distributed. See http://www.gnu.org/copyleft/gpl.html
//---------------------
#include <SerialCommand.h>
SoftwareSerial BTserial = SoftwareSerial(11,12); // RX pin to 12 and TX pin to 11 on the board
SerialCommand SCmd(BTserial);
#include <Titto.h>
Titto Titto;

#define LeftLeg 2 
#define RightLeg 3
#define LeftFoot 4 
#define RightFoot 5 
#define Buzzer  13 
#define DIN A3 // Data In pin
#define CS A2  // Chip Select pin
#define CLK A1 // Clock pin
#define Orientation 1 // 8x8 LED Matrix orientation  Top  = 1, Bottom = 2, Left = 3, Right = 4 
#define PIN_Button   A0
#define PIN_ASSEMBLY    10

int T = 1000;
int moveId = 0;
int moveSize = 15;
volatile bool buttonPushed=false;
unsigned long int matrix;
void receiveStop() 
{ sendAck(); Titto.home(); sendFinalAck(); }
void receiveLED()
{ sendAck(); Titto.home(); unsigned long int matrix; char *arg; char *endstr; arg = SCmd.next(); if (arg != NULL) { matrix = strtoul(arg, &endstr, 2); Titto.putMouth(matrix, false); } else { Titto.putMouth(xMouth); delay(2000); Titto.clearMouth(); } sendFinalAck(); }
void recieveBuzzer() 
{ sendAck(); Titto.home(); bool error = false; int frec; int duration; char *arg; arg = SCmd.next(); if (arg != NULL) frec = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) duration = atoi(arg); else error = true; if (error == true) { Titto.putMouth(xMouth); delay(2000); Titto.clearMouth(); } else Titto._tone(frec, duration, 1); sendFinalAck(); }
void receiveTrims() 
{ sendAck(); Titto.home(); int trim_YL, trim_YR, trim_RL, trim_RR; bool error = false; char *arg; arg = SCmd.next(); if (arg != NULL) trim_YL = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) trim_YR = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) trim_RL = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) trim_RR = atoi(arg); else error = true; if (error == true) { Titto.putMouth(xMouth); delay(2000); Titto.clearMouth(); } else { Titto.setTrims(trim_YL, trim_YR, trim_RL, trim_RR); Titto.saveTrimsOnEEPROM(); } sendFinalAck(); }
void receiveServo() 
{ sendAck(); moveId = 30; bool error = false; char *arg; int servo_YL, servo_YR, servo_RL, servo_RR; arg = SCmd.next(); if (arg != NULL) servo_YL = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) servo_YR = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) servo_RL = atoi(arg); else error = true; arg = SCmd.next(); if (arg != NULL) { servo_RR = atoi(arg); } else error = true; if (error == true) { Titto.putMouth(xMouth); delay(2000); Titto.clearMouth(); } else { int servoPos[4] = {servo_YL, servo_YR, servo_RL, servo_RR}; Titto._moveServos(200, servoPos); } sendFinalAck(); }
void receiveMovement() 
{ sendAck(); if (Titto.getRestState() == true) Titto.setRestState(false); char *arg; arg = SCmd.next(); if (arg != NULL) moveId = atoi(arg); else { Titto.putMouth(xMouth); delay(2000); Titto.clearMouth(); moveId = 0; } arg = SCmd.next(); if (arg != NULL) T = atoi(arg); else T = 1000; arg = SCmd.next(); if (arg != NULL) moveSize = atoi(arg); else moveSize = 15; }
void move(int moveId) 
{ bool manualMode = false; switch (moveId) { case 0: Titto.home(); break; case 1: Titto.walk(1, T, 1); break; case 2: Titto.walk(1, T, -1); break; case 3: Titto.turn(1, T, 1); break; case 4: Titto.turn(1, T, -1); break; case 5: Titto.updown(1, T, moveSize); break; case 6: Titto.moonwalker(1, T, moveSize, 1); break; case 7: Titto.moonwalker(1, T, moveSize, -1); break; case 8: Titto.swing(1, T, moveSize); break; case 9: Titto.crusaito(1, T, moveSize, 1); break; case 10: Titto.crusaito(1, T, moveSize, -1); break; case 11: Titto.jump(1, T); break; case 12: Titto.flapping(1, T, moveSize, 1); break; case 13: Titto.flapping(1, T, moveSize, -1); break; case 14: Titto.tiptoeSwing(1, T, moveSize); break; case 15: Titto.bend(1, T, 1); break; case 16: Titto.bend(1, T, -1); break; case 17: Titto.shakeLeg(1, T, 1); break; case 18: Titto.shakeLeg(1, T, -1); break; case 19: Titto.jitter(1, T, moveSize); break; case 20: Titto.ascendingTurn(1, T, moveSize); break; default: manualMode = true; break; } if (!manualMode) sendFinalAck(); }
void receiveGesture()
{ sendAck(); Titto.home();  int gesture = 0; char *arg; arg = SCmd.next(); if (arg != NULL) gesture = atoi(arg); else     delay(2000); switch (gesture) { case 1: Titto.playGesture(TittoHappy); break; case 2: Titto.playGesture(TittoSuperHappy); break; case 3: Titto.playGesture(TittoSad); break; case 4: Titto.playGesture(TittoSleeping); break; case 5: Titto.playGesture(TittoFart); break; case 6: Titto.playGesture(TittoConfused); break; case 7: Titto.playGesture(TittoLove); break; case 8: Titto.playGesture(TittoAngry); break; case 9: Titto.playGesture(TittoFretful); break; case 10: Titto.playGesture(TittoMagic); break; case 11: Titto.playGesture(TittoWave); break; case 12: Titto.playGesture(TittoVictory); break; case 13: Titto.playGesture(TittoFail); break; default: break; } sendFinalAck(); }
void receiveSing() 
{ sendAck(); Titto.home(); int sing = 0; char *arg; arg = SCmd.next(); if (arg != NULL) sing = atoi(arg); else     delay(2000); switch (sing) { case 1: Titto.sing(S_connection); break; case 2: Titto.sing(S_disconnection); break; case 3: Titto.sing(S_surprise); break; case 4: Titto.sing(S_OhOoh); break; case 5: Titto.sing(S_OhOoh2); break; case 6: Titto.sing(S_cuddly); break; case 7: Titto.sing(S_sleeping); break; case 8: Titto.sing(S_happy); break; case 9: Titto.sing(S_superHappy); break; case 10: Titto.sing(S_happy_short); break; case 11: Titto.sing(S_sad); break; case 12: Titto.sing(S_confused); break; case 13: Titto.sing(S_fart1); break; case 14: Titto.sing(S_fart2); break; case 15: Titto.sing(S_fart3); break; case 16: Titto.sing(S_mode1); break; case 17: Titto.sing(S_mode2); break; case 18: Titto.sing(S_mode3); break; case 19: Titto.sing(S_buttonPushed); break; default: break; } sendFinalAck(); }
void sendAck() 
{ delay(30); Serial.print(F("&&")); Serial.print(F("A")); Serial.println(F("%%")); Serial.flush(); }
void sendFinalAck() 
{ delay(30); Serial.print(F("&&")); Serial.print(F("F")); Serial.println(F("%%")); Serial.flush(); }
void ButtonPushed()
{ if(!buttonPushed){ buttonPushed=true; Titto.putMouth(smallSurprise); } }

void setup() {
  Serial.begin(9600);
  BTserial.begin(9600);
  Titto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer); //Set the servo pins and Buzzer pin
  Titto.initMATRIX( DIN, CS, CLK, Orientation);
  Titto.matrixIntensity(7);
  pinMode(PIN_ASSEMBLY, INPUT_PULLUP);
  pinMode(PIN_Button, INPUT);

SCmd.addCommand("S", receiveStop);
SCmd.addCommand("L", receiveLED);
SCmd.addCommand("T", recieveBuzzer);
SCmd.addCommand("M", receiveMovement);
SCmd.addCommand("H", receiveGesture);
SCmd.addCommand("K", receiveSing);
SCmd.addCommand("C", receiveTrims);
SCmd.addCommand("G", receiveServo);
SCmd.addDefaultHandler(receiveStop);

Titto.sing(S_connection);
Titto.home();
for (int i = 0; i < 2; i++) {
  for (int i = 0; i < 8; i++) {
  Titto.putAnimationMouth(littleUuh, i);
  delay(150);
  }
}
Titto.putMouth(smile);
Titto.sing(S_happy);
delay(200);
Titto.putMouth(happyOpen);

while (digitalRead(PIN_ASSEMBLY) == LOW) {
  Titto.home();
  Titto.sing(S_happy_short);   // sing every 5 seconds so we know OTTO is still working
delay(5000);}
}

void loop() {
  SCmd.readSerial();     
  if (Titto.getRestState()==false){ move(moveId); }
}
