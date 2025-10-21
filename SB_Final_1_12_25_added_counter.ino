/*
1/12/25: Added servo to drive counter and changed delay on 100 score to avoid double hitting

Wiring map:
Module 1, Black cable:
White/Blue:   +5V
Blue:         Ground
White/Orange: D9 Start Button
Orange:       D2 Ball release servo
White/Green:  Unused
Green:        Unused
White/Brown:  Unused
Brown:        Unused

Module 2, Blue cable:
White/Blue: +5V
Blue:       Ground
White/Orange: D4 Add 100 to score
Orange:       D5 Add 200 to score
White/Green:  D6 Add 400 to score
Green:        D7 Add 700 to score
White/Brown:  Connects to white/green on yellow cable for LED signal
Brown:        Unused

Module 3, Yellow cable:
White/Blue: +5V
Blue:       Ground
White/Orange: D8 Add 1000 to score
Orange:       D13 on Nano for LED signal 
White/Green:  Connects to white/brown on Blue cable for LED signal
Green:        Speaker
White/Brown:  Speaker
Brown:        Ground on Mega

*/



#include <Servo.h>
Servo myservo; 
Servo counterservo;
#include <FastLED.h>
#define NUM_LEDS 260
#define DATA_PIN 3
CRGB leds[NUM_LEDS];
#define BRIGHTNESS 255;
int i=0;
int GS=0; // GS is Game Score
int HS=0; // HS is High Score
int BR=9; // BC is Balls Remaining
int GST=0; // Game Score Tens
int GSO=0; // Game Score Ones   

void setup() {
  myservo.attach(22);
  counterservo.attach(44);
 Serial.begin(9600);
  FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, NUM_LEDS);
  pinMode(4,INPUT_PULLUP); // add 100 to score
  pinMode(5,INPUT_PULLUP); // add 200 to score
  pinMode(6,INPUT_PULLUP); // add 400 to score
  pinMode(7,INPUT_PULLUP); // add 700 to score
  pinMode(8,INPUT_PULLUP); // add 1000 to score
  pinMode(9,INPUT_PULLUP); // Start button
  pinMode(10, OUTPUT); //startup sound #0 T00
  digitalWrite(10, HIGH);
  pinMode(11, OUTPUT); //100 points sound #1 T01
  digitalWrite(11, HIGH);
  pinMode(12, OUTPUT); //200 points sound #2 T02
  digitalWrite(12, HIGH);
  pinMode(13, OUTPUT); //400 points sound #3 T03
  digitalWrite(13, HIGH);
  pinMode(14, OUTPUT); //700 points sound #4 T04
  digitalWrite(14, HIGH);
  pinMode(15, OUTPUT); //1000 points sound #5 T05
  digitalWrite(15, HIGH);
  pinMode(16, OUTPUT); //"Game over" sound #6 T06
  digitalWrite(16, HIGH);
    pinMode(17, OUTPUT); //High score sound #7 T07
  digitalWrite(17, HIGH);
    pinMode(18, OUTPUT); //Game ended sound #8 T08
  digitalWrite(18, HIGH);
  //Prepare Servo
    myservo.attach(2);  // attaches the servo on pin 2 to the Servo object
    // 25 is opening the door, 5 is closing it
  myservo.write(25); 

//Play startup sound

    fill_solid( leds, NUM_LEDS, CRGB::Black);
    FastLED.delay(500);
    fill_solid( leds, NUM_LEDS, CRGB::Green);
    FastLED.delay(5000);
    fill_solid( leds, NUM_LEDS, CRGB::Black);
  digitalWrite(10, LOW);
  delay(1000);
  digitalWrite(10, HIGH);
BR=9;
displayballsremaining ();
}

void loop() {
 //************************ start button ***************************************
    int start = digitalRead(9);
    if ((start == LOW) && (BR == 0)) {
      digitalWrite(10, LOW);
      delay(500);
      digitalWrite(10, HIGH);
    GS=0;
    BR=9;
    blackoutgamescore ();
    blackoutgamescorezeros ();
    blackoutballsremaining (); 
    displayballsremaining ();
    myservo.write(25);  
    //Activate counter
    counterservo.write(100);  
    delay(1000);
    counterservo.write(60); 
    delay(1000);
    }
  
 //**************************** Add 100 to score *******************************
  int hundred = digitalRead(4);
    if ((hundred == LOW) && (BR > 0)) {
      digitalWrite(11, LOW);
      delay(500);
      digitalWrite(11, HIGH);
      displaygamescorezeros ();
   GS = (GS+1);
    BR = (BR-1);
   blackoutballsremaining (); 
   blackoutgamescore (); 
   displaygamescore ();
   displayballsremaining (); 
    delay (2000); //changed to two seconds on 1/12/25 to eliminate 100 score bump if both switches are hit
    }
// ************************************* Add 200 to score *****************************************************8
  int twohundred = digitalRead(5);
    if ((twohundred == LOW) && (BR > 0)) {
      digitalWrite(12, LOW);
      delay(500);
      digitalWrite(12, HIGH);
      displaygamescorezeros ();
        GS = (GS+1); //1
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //2
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
    BR = (BR-1);
  blackoutballsremaining (); 
     displayballsremaining (); 
   delay (500);
    }

// ************************************* Add 400 to score *****************************************************8
  int threehundred = digitalRead(6);
    if ((threehundred == LOW) && (BR > 0)) {
      digitalWrite(13, LOW);
      delay(500);
      digitalWrite(13, HIGH);
      displaygamescorezeros ();
        GS = (GS+1); //1
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
       GS = (GS+1); //2
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
        GS = (GS+1); //3
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
        GS = (GS+1); //4
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
        GS = (GS+1); //1
    BR = (BR-1);
   blackoutballsremaining (); 
  displayballsremaining ();   
         
    delay (500);
    }

// ************************************* Add 700 to score *****************************************************8
  int sevenhundred = digitalRead(7);
    if ((sevenhundred == LOW) && (BR > 0)) {
      digitalWrite(14, LOW);
      delay(500);
      digitalWrite(14, HIGH);
      displaygamescorezeros ();
        GS = (GS+1); //1
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //2
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);   
     GS = (GS+1); //3
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //4
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //5
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //6
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //7
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);

    BR = (BR-1);
  blackoutballsremaining (); 
    displayballsremaining (); 
    delay (500);
    }
  
  // ************************************* Add 1000 to score *****************************************************8
  int thousand = digitalRead(8);
    if ((thousand == LOW) && (BR > 0)) {
      digitalWrite(15, LOW);
      delay(500);
      digitalWrite(15, HIGH);
      displaygamescorezeros ();
     GS = (GS+1); //1
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
      GS = (GS+1); //2
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //3
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //4
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
           GS = (GS+1); //5
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
       GS = (GS+1); //6
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //7
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //8
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
    GS = (GS+1); //9
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);
     GS = (GS+1); //10
//blackoutallscores ();
   blackoutgamescore ();
    displaygamescorezeros (); 
    displaygamescore ();
      delay(250);

  
    BR = (BR-1);
  
  blackoutballsremaining (); 
    displayballsremaining (); 
  delay (500);
    }

// ***************************** HIGH SCORE calculation ********************************************

 if ((GS >= HS) && (BR == 0)) {
  delay(2000);
   HS = GS;
         digitalWrite(17, LOW);
      delay(500);
      digitalWrite(17, HIGH);
    for (int i = 0; i <= 3; i++) {
  blackoutallscores ();
  delay(500);
  displayhighscore ();
  displaygamescore ();
  zerotensandones ();
  delay(500);}
  GS=1;
    }

// ******************************* End of game *****************************************
 if ((GS > 0) && (BR == 0)) { 
           digitalWrite(16, LOW);
      delay(500);
      digitalWrite(16, HIGH);
     // delay(1000);
     // digitalWrite(18, LOW);
     // delay(500);
     // digitalWrite(18, HIGH);
      GS=0;  }
//******************************** Close door *******************************************
if (BR == 3){
   myservo.write(5); 
}


}

//######################### END OF VOID LOOP #####################################################33
  /*
  ****************** Game Score ****************************************
  ****************** Tens place ****************************************
   __   top: 8, 9, 10, 11
   | |  left: 12, 13, 14, 15  right: 4, 5, 6, 7
   __   middle: 0, 1, 2, 3
   | |  left: 17, 18, 19, 20   right: 25, 26, 27, 28
   __   bottom: 21, 22, 23, 24
   ***************** Ones place **************************************
 __   top: 37, 38, 39, 40
   | |  left: 41, 42, 43, 44  right: 33, 34, 35, 36
   __   middle: 29, 30, 31, 32
   | |  left: 46, 47, 48, 49   right: 54, 55, 56, 57
   __   bottom: 50, 51, 52, 53
 ********************* first zero ************************************
   __   top: 66, 67, 68, 69
   | |  left: 70, 71, 72, 73  right: 62, 63, 64, 65
   __   middle: 58, 59, 60, 61
   | |  left: 75, 76, 77, 78   right: 83, 84, 85, 86
   __   bottom: 79, 80, 81 ,82
 ********************** last zero ***************************************
__   top: 95, 96, 97, 98
   | |  left: 99, 100, 101, 102  right: 91, 92, 93, 94
   __   middle: 87, 88, 89, 90
   | |  left: 104, 105, 106, 107   right: 112, 113, 114, 115
   __   bottom: 108, 109, 110, 111

   
  ****************** High Score ****************************************
  ****************** Tens place ****************************************
   __   top: 124, 125, 126, 127
   | |  left: 128, 129, 130, 131  right: 120, 121, 122, 123
   __   middle: 116, 117, 118, 119
   | |  left: 133, 134, 135, 136   right: 141, 142, 143, 144
   __   bottom: 137, 138, 139, 140
   ***************** Ones place **************************************
 __   top: 153, 154, 155, 156
   | |  left: 157, 158, 159, 160  right: 149, 150, 151, 152
   __   middle: 145, 146, 147, 148
   | |  left: 162, 163, 164, 165   right: 170, 171, 172, 173
   __   bottom: 166, 167, 168, 169
 ********************* first zero ************************************
   __   top: 182, 183, 184, 185
   | |  left: 186, 187, 188, 189  right: 178, 179, 180, 181
   __   middle: 174, 175, 176, 177
   | |  left: 191, 192, 193, 194   right: 199, 200, 201, 202
   __   bottom: 195, 196, 197, 198
 ********************** last zero ***************************************
   __   top: 211, 212, 213, 214
   | |  left: 215, 216, 217, 218  right: 207, 208, 209, 210
   __   middle: 203, 204, 205, 206
   | |  left: 220, 221, 222, 223   right: 228, 229, 230, 231
   __   bottom: 224, 225, 226, 227

************************* Balls remaining ******************************
   __   top: 240, 241, 242, 243
   | |  left: 244, 245, 246, 247  right: 236, 237, 238, 239
   __   middle: 232, 233, 234, 235
   | |  left: 249, 250, 251, 252   right: 257, 258, 259, 260
   __   bottom: 253, 254, 255, 256
*/


void displayballsremaining(){
    // *********************** Balls remaining ***********************************
if (BR == 0)
{{int BRD[ ] = {236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260};  // count 24
  for (i = 0; i < 24; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 1)
{{int BRD[ ] = {236, 237, 238, 239, 257, 258, 259, 260};  // count 8
  for (i = 0; i < 8; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 2)
{{int BRD[ ] = {232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 253, 254, 255, 256, 249, 250, 251, 252}; // count 20
  for (i = 0; i < 20; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 3)
{{int BRD[ ] = {232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 253, 254, 255, 256, 257, 258, 259, 260}; // count 20
  for (i = 0; i < 20; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 4)
{{int BRD[ ] = {232, 233, 234, 235, 236 ,237, 238, 239, 244, 245, 246, 247, 257, 258, 259, 260};  // count 16
  for (i = 0; i < 16; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 5)
  {{int BRD[ ] = {232, 233, 234, 235, 240, 241, 242, 243, 244, 245, 246, 247, 253, 254, 255, 256, 257, 258, 259, 260}; // count 20
  for (i = 0; i < 20; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 6)

  {{int BRD[ ] = {232, 233, 234, 235, 240, 241, 242, 243, 244, 245, 246, 247, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260};  // count 24
  for (i = 0; i < 24; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 7)

  {{int BRD[ ] = {236, 237, 238, 239, 240, 241, 242, 243, 257, 258, 259, 260}; // count 12
  for (i = 0; i < 12; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 8)
  {{int BRD[ ] = {232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260}; // count 28
  for (i = 0; i < 28; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}

if (BR == 9)
  {{int BRD[ ] = {232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 253, 254, 255, 256, 257, 258, 259, 260}; // count 24
  for (i = 0; i < 24; i++) 
  leds[BRD[i] ] = CRGB::Red;}
  FastLED.show();}
}



void displaygamescore(){
  int GSO = (GS / 1U) % 10;
int GST = (GS / 10U) % 10;
  if (GST == 0)
    {{int BlackoutGST[ ] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28}; // count 28
    for (i = 0; i < 28; i++) 
    leds[BlackoutGST[i] ] = CRGB::Black;}
    FastLED.show();}

if (GST == 1)
{{int GSTD[ ] = {4, 5, 6, 7, 25, 26, 27, 28};  // count 8
  for (i = 0; i < 8; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 2)
{{int GSTD[ ] = {8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3, 17, 18, 19, 20, 21, 22, 23, 24}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 3)
{{int GSTD[ ] = {8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3, 25, 26, 27, 28, 21, 22, 23, 24}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 4)
{{int GSTD[ ] = {12, 13, 14, 15, 4, 5, 6, 7, 0, 1, 2, 3, 25, 26, 27, 28};  // count 16in
  for (i = 0; i < 16; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 5)
  {{int GSTD[ ] = {0, 1, 2, 3, 8, 9, 10, 11, 12, 13, 14, 15, 21, 22, 23, 24, 25, 26, 27, 28}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 6)
    {{int GSTD[ ] = {8, 9 , 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 17, 18, 19, 20, 25, 26, 27, 28, 21, 22, 23, 24};  // count 24
  for (i = 0; i < 24; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 7)
    {{int GSTD[ ] = {8, 9 ,10, 11, 4, 5, 6, 7, 25, 26, 27, 28}; // count 12
  for (i = 0; i < 12; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 8)
  {{int GSTD[ ] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28}; // count 28
  for (i = 0; i < 28; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GST == 9)
  {{int GSTD[ ] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 ,15, 21, 22, 23, 24, 25, 26, 27 ,28}; // count 24
  for (i = 0; i < 24; i++) 
  leds[GSTD[i] ] = CRGB::Red;}
  FastLED.show();}
// ****************************** Game score ones *******************************************************
if (GSO == 0)
    {{int GSOD[ ] = {33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57}; // count 24
    for (i = 0; i < 24; i++) 
     leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 1)
{{int GSOD[ ] = {33, 34, 35, 36, 54, 55, 56, 57};  // count 8
  for (i = 0; i < 8; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 2)
{{int GSOD[ ] = {37, 38, 39, 40, 33, 34, 35, 36, 29, 30, 31, 32, 46, 47, 48, 49, 50, 51, 52, 53}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 3)
{{int GSOD[ ] = {29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 50, 51, 52, 53, 54, 55, 56, 57}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 4)
{{int GSOD[ ] = {29, 30, 31, 32, 33, 34, 35, 36, 41, 42, 43, 44, 54, 55, 56, 57};  // count 16in
  for (i = 0; i < 16; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 5)
  {{int GSOD[ ] = {29, 30, 31, 32, 37, 38, 39, 40, 41, 42, 43, 44, 50, 51, 52, 53, 54, 55, 56, 57}; // count 20
  for (i = 0; i < 20; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 6)
  {{int GSOD[ ] = {29, 30, 31, 32, 37, 38, 39, 40, 42, 42, 43, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57};  // count 24
  for (i = 0; i < 24; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 7)
  {{int GSOD[ ] = {33, 34, 35, 36, 37, 38, 39, 40, 54, 55, 56, 57}; // count 12
  for (i = 0; i < 12; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 8)
  {{int GSOD[ ] = {29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56 ,57}; // count 28
  for (i = 0; i < 28; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (GSO == 9)
  {{int GSOD[ ] = {29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 50, 51, 52, 53, 54, 55, 56, 57}; // count 24
  for (i = 0; i < 24; i++) 
  leds[GSOD[i] ] = CRGB::Red;}
  FastLED.show();}

}

void blackoutballsremaining ()
         {{int BlackoutBR[ ] = {232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260}; // count 28
    for (i = 0; i < 28; i++) 
    leds[BlackoutBR[i] ] = CRGB::Black;}
    FastLED.show();}

void blackoutgamescore ()
      {{int Blackoutones[ ] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28}; // count 28
    for (i = 0; i < 28; i++) 
    leds[Blackoutones[i] ] = CRGB::Black;}
    {int Blackouttens[ ] = {29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56 ,57}; // count 28
    for (i = 0; i < 28; i++) 
    leds[Blackouttens[i] ] = CRGB::Black;}
    FastLED.show();}

void blackouthighscore ()
        // ************** Blackout High score ***************************************************
      {{int Blackouthsones[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173}; // count 28
    for (i = 0; i < 28; i++) 
    leds[Blackouthsones[i] ] = CRGB::Black;}
     {int Blackouthstens[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144}; // count 28
    for (i = 0; i < 28; i++) 
    leds[Blackouthstens[i] ] = CRGB::Black;}
    FastLED.show();}

    void displayhighscore (){
// *********************** High score Tens ***********************************
int HSO = (HS / 1U) % 10;
int HST = (HS / 10U) % 10;
// Blackout highscore
blackouthighscore ();
if (HST == 0)
    {{int BlackoutGST[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144}; // count 28
    for (i = 0; i < 28; i++) 
    leds[BlackoutGST[i] ] = CRGB::Black;}
    FastLED.show();}

if (HST == 1)
{{int HSTD[ ] = {120, 121, 122, 123, 141, 142, 143, 144};  // count 8
  for (i = 0; i < 8; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 2)
{{int HSTD[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 133, 134, 135, 136, 137, 138, 139, 140}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 3)
{{int HSTD[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 137, 138, 139, 140, 141, 142, 143, 144}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 4)
{{int HSTD[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 128, 129, 130, 131, 141, 142, 143, 144};  // count 16in
  for (i = 0; i < 16; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 5)
  {{int HSTD[ ] = {116, 117, 118, 119, 124, 125, 126, 127, 128, 129, 130, 131, 137, 138, 139, 140, 141, 142, 143, 144}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 6)

  {{int HSTD[ ] = {116, 117, 118, 119, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144};  // count 24
  for (i = 0; i < 24; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 7)

  {{int HSTD[ ] = {120, 121, 122, 123, 124, 125, 126, 127, 141, 142, 143, 144}; // count 12
  for (i = 0; i < 12; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 8)
  {{int HSTD[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144}; // count 28
  for (i = 0; i < 28; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HST == 9)
  {{int HSTD[ ] = {116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 137, 138, 139, 140, 141, 142, 143, 144}; // count 24
  for (i = 0; i < 24; i++) 
  leds[HSTD[i] ] = CRGB::Red;}
  FastLED.show();}

  // *********************** High score Ones ***********************************
if (HSO == 0)
{{int HSOD[ ] = {149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173};  // count 24
  for (i = 0; i < 24; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 1)
{{int HSOD[ ] = {149, 150, 151, 152, 170, 171, 172, 173};  // count 8
  for (i = 0; i < 8; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 2)
{{int HSOD[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 162, 163, 164, 165, 166, 167, 168, 169}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 3)
{{int HSOD[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 166, 167, 168, 169, 170, 171, 172, 173}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 4)
{{int HSOD[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 157, 158, 159, 160, 170, 171, 172, 173};  // count 16in
  for (i = 0; i < 16; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 5)
  {{int HSOD[ ] = {145, 146, 147, 148, 153, 154, 155, 156, 157, 158, 159, 160, 166, 167, 168, 169, 170, 171, 172, 173}; // count 20
  for (i = 0; i < 20; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 6)

  {{int HSOD[ ] = {145, 146, 147, 148, 153, 154, 155, 156, 157, 158, 159, 160, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173};  // count 24
  for (i = 0; i < 24; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 7)

  {{int HSOD[ ] = {149, 150, 151, 152, 153, 154, 155, 156, 170, 171, 172, 173}; // count 12
  for (i = 0; i < 12; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 8)
  {{int HSOD[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173}; // count 28
  for (i = 0; i < 28; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}

if (HSO == 9)
  {{int HSOD[ ] = {145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 166, 167, 168, 169, 170, 171, 172, 173}; // count 24
  for (i = 0; i < 24; i++) 
  leds[HSOD[i] ] = CRGB::Red;}
  FastLED.show();}
}

void zerotensandones ()
{ //Make tens and ones always zero
  int gstz[ ] = {62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86 }; // count 24
  int gsoz[ ] = {91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115 }; // count 24
  int hstz[ ] = {178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202}; // count 24
  int hsoz[ ] = {207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231}; // count 24
// ******************* Display game score 10s zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[gstz[i] ] = CRGB::Red;}
// ******************* Display game score ones zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[gsoz[i] ] = CRGB::Red;}
// ******************* Display high score 10s zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[hstz[i] ] = CRGB::Red;}
// ******************* Display high score ones zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[hsoz[i] ] = CRGB::Red;}
 // {{int HSOD[ ] = {149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173};  // count 24
 // for (i = 0; i < 24; i++) 
 // leds[HSOD[i] ] = CRGB::Red;}
 // FastLED.show();}
    FastLED.show();}

  void blackoutallscores ()
 {for(i = 0; i<=231;i++){ leds[i] = CRGB::Black; } FastLED.show();}

 void displaygamescorezeros ()
 { int gstz[ ] = {62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86 }; // count 24
  int gsoz[ ] = {91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115 }; // count 24
  // ******************* Display game score 10s zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[gstz[i] ] = CRGB::Red;}
// ******************* Display game score ones zero *****************************************
for (i = 0; i < 24; i++) 
  {leds[gsoz[i] ] = CRGB::Red;}
    FastLED.show();}

  void blackoutgamescorezeros ()
 {for(i = 0; i<=115;i++){ leds[i] = CRGB::Black; } FastLED.show();}