//----------------------------------------------------------------
//-- Titto All moves test
//-- Titto DIY invests time and resources providing open source code and hardware, 
//-- please support by purchasing kits from https://www.ottodiy.com/
//-- Make sure to have installed all libraries: https://github.com/TittoDIY/TittoDIYLib
//-----------------------------------------------------------------
#include <Titto.h>
Titto Titto;  //This is Titto!

#define LeftLeg 2 
#define RightLeg 3
#define LeftFoot 4 
#define RightFoot 5 
#define Buzzer  13 
#define DIN A3 // Data In pin
#define CS A2  // Chip Select pin
#define CLK A1 // Clock pin
#define Orientation 1 // 8x8 LED Matrix orientation  Top  = 1, Bottom = 2, Left = 3, Right = 4 

///////////////////////////////////////////////////////////////////
//-- Setup ------------------------------------------------------//
///////////////////////////////////////////////////////////////////
void setup(){
  Titto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer); //Set the servo pins and Buzzer pin
  Titto.initMATRIX( DIN, CS, CLK, Orientation);
  Titto.sing(S_connection); //Titto wake up!
  Titto.home();
    delay(50);
  Titto.playGesture(TittoHappy);
}

///////////////////////////////////////////////////////////////////
//-- Principal Loop ---------------------------------------------//
///////////////////////////////////////////////////////////////////
void loop() { 
  Titto.walk(2,1000,1); //2 steps, "TIME". IF HIGHER THE VALUE THEN SLOWER (from 600 to 1400), 1 FORWARD
  Titto.walk(2,1000,-1); //2 steps, T, -1 BACKWARD 
  Titto.turn(2,1000,1);//3 steps turning LEFT
  Titto._tone(10, 3, 1);
  Titto.bendTones (100, 200, 1.04, 10, 10);
    Titto.home();
    delay(100);  
  Titto.turn(2,1000,-1);//3 steps turning RIGHT 
  Titto.bend (1,500,1); //usually steps =1, T=2000
  Titto.bend (1,2000,-1);     
  Titto.shakeLeg (1,1500, 1);
    Titto.home();
    delay(100);
  Titto.shakeLeg (1,2000,-1);
  Titto.moonwalker(3, 1000, 25,1); //LEFT
  Titto.moonwalker(3, 1000, 25,-1); //RIGHT  
  Titto.crusaito(2, 1000, 20,1);
  Titto.crusaito(2, 1000, 20,-1);
    delay(100); 
  Titto.flapping(2, 1000, 20,1);
  Titto.flapping(2, 1000, 20,-1);
    delay(100);        
  Titto.swing(2, 1000, 20);
  Titto.tiptoeSwing(2, 1000, 20);
  Titto.jitter(2, 1000, 20); //(small T)
  Titto.updown(2, 1500, 20);  // 20 = H "HEIGHT of movement"T 
  Titto.ascendingTurn(2, 1000, 50);
  Titto.jump(1,500); // It doesn't really jumpl ;P
  Titto.home();
     delay(100); 
  Titto.sing(S_cuddly);
  Titto.sing(S_OhOoh);
  Titto.sing(S_OhOoh2);
  Titto.sing(S_surprise);
  Titto.sing(S_buttonPushed);       
  Titto.sing(S_mode1);        
  Titto.sing(S_mode2);         
  Titto.sing(S_mode3);  
  Titto.sing(S_sleeping);
  Titto.sing(S_fart1);
  Titto.sing(S_fart2);
  Titto.sing(S_fart3);
  Titto.sing(S_happy);
  Titto.sing(S_happy_short);                   
  Titto.sing(S_superHappy);   
  Titto.sing(S_sad);               
  Titto.sing(S_confused);
  Titto.sing(S_disconnection);
    delay(100);  
  Titto.playGesture(TittoHappy);
  Titto.playGesture(TittoSuperHappy);
  Titto.playGesture(TittoSad);
  Titto.playGesture(TittoVictory); 
  Titto.playGesture(TittoAngry); 
  Titto.playGesture(TittoSleeping);
  Titto.playGesture(TittoFretful);
  Titto.playGesture(TittoLove);
  Titto.playGesture(TittoConfused);        
  Titto.playGesture(TittoFart);
  Titto.playGesture(TittoWave);
  Titto.playGesture(TittoMagic);
  Titto.playGesture(TittoFail);
    Titto.home();
    delay(100);  
  Titto.putMouth(zero);
  delay(100);
  Titto.putMouth(one);
  delay(100);
  Titto.putMouth(two);
  delay(100);
  Titto.putMouth(three);
  delay(100);
  Titto.putMouth(four);
  delay(100);
  Titto.putMouth(five);
  delay(100);
  Titto.putMouth(6);
  delay(100);
  Titto.putMouth(7);
  delay(100);
  Titto.putMouth(8);
  delay(100);
  Titto.putMouth(9);
  delay(100);
  Titto.putMouth(smile);
  delay(100);
  Titto.putMouth(happyOpen);
  delay(100);
  Titto.putMouth(happyClosed);
  delay(100);
  Titto.putMouth(heart);
  delay(100);
  Titto.putMouth(angry);
  delay(100);
  Titto.putMouth(smallSurprise);
  delay(100);
  Titto.putMouth(bigSurprise);
  delay(100);
  Titto.putMouth(tongueOut);
  delay(100);
  Titto.putMouth(confused);
  delay(100);
  Titto.putMouth(21); //diagonal
  delay(100);
  Titto.putMouth(27); //interrogation
  delay(100);
  Titto.putMouth(23); //sad open
  delay(100);
  Titto.putMouth(24); //sad closed
  delay(100);
  Titto.putMouth(vamp1);
  delay(100);
  Titto.putMouth(vamp2);
  delay(100);
  Titto.putMouth(xMouth);
  delay(100);
  Titto.putMouth(okMouth);
  delay(100);
  Titto.putMouth(thunder);
  delay(100);
  Titto.putMouth(lineMouth);
  delay(100);
  Titto.putMouth(culito);
    delay(100); 
  Titto.putAnimationMouth(littleUuh,0);
  delay(1000); 
  Titto.putAnimationMouth(dreamMouth, 0);
  delay(1000); 
  Titto.putAnimationMouth(dreamMouth, 1);
  delay(1000); 
  Titto.putAnimationMouth(dreamMouth, 2);
  delay(1000); 
}
