#include <LiquidCrystal_I2C.h>

#include <ezButton.h>

#define LOOP_STATE_STOPPED 0
#define LOOP_STATE_STARTED 1

#define SETUP_STATE_STOPPED 0
#define SETUP_STATE_STARTED 1

ezButton startButton(33);
ezButton setupButton(32);

int loopState = LOOP_STATE_STOPPED;
int setupState = SETUP_STATE_STOPPED;

int sec = 10; //SET TO 1000, 10 FOR TESTING
int focusTime = 25;

LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD address: 0x27 for 16x2, alt: 0x3F


void setup() {
  //Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  //startButton.setDebounceTime(50);
  //setupButton.setDebounceTime(50);
}


void loop() {
  //print main menu
  lcd.setCursor(0, 0);
  lcd.print("POMODORO");
  lcd.setCursor(11, 0);
  lcd.print("m");
  lcd.setCursor(0, 1);
  lcd.print("  setup  start  ");
  lcd.setCursor(9, 0);
  lcd.print(focusTime);
 //check for setup press
  setupButton.loop();
  if (setupButton.isPressed()) {
    if (setupState == SETUP_STATE_STOPPED)
      setupState = SETUP_STATE_STARTED;
    else
      setupState = SETUP_STATE_STOPPED;
  }
  delay(50);
  //setup menu
  if (setupState == SETUP_STATE_STARTED) { // condition to enter menu
    setupState = SETUP_STATE_STOPPED;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  setup:   m    ");
    lcd.setCursor(9, 0);
    lcd.print("25");
    for (int i = 0; i < 5; i++){
      progressBar(i,1,0);
      delay(5);
      }
    int indicator = 0;
    int end = 0;

    while(end == 0){
      //60
      setupButton.loop();
      if(setupButton.isPressed()){
        //60
        if (indicator == 0){
          //update time
          lcd.setCursor(9, 0);
          lcd.print("60");
          //update progress bar
          lcd.setCursor(0,1);
          lcd.print("                ");
          for (int i = 0; i < 12; i++){
            progressBar(i,1,0);
            //delay(2);
            }
          indicator = 1;
         }else{
          //update time
          lcd.setCursor(9, 0);
          lcd.print("25");
          //update progress bar
          lcd.setCursor(0,1);
          lcd.print("                ");
          for (int i = 0; i < 5; i++){
            progressBar(i,1,0);
            //delay(2);
            }
          indicator = 0;
        }
      }
      //confirm
      startButton.loop();
      if (startButton.isPressed()){
        if(indicator == 0){
          focusTime = 25;
        }else{
          focusTime = 60;
        }
        end = 1;
        lcd.setCursor(0,1);
        lcd.print("                ");
      }
    }
  }
  //check for start press
  startButton.loop();
  if (startButton.isPressed()) {
    if (loopState == LOOP_STATE_STOPPED)
      loopState = LOOP_STATE_STARTED;
    else // if(loopState == LOOP_STATE_STARTED)
      loopState = LOOP_STATE_STOPPED;
  }
  //start focus time
  //real loop() funtion
  if (loopState == LOOP_STATE_STARTED) {
    lcd.clear();
    // while(true){              //TEST
    //   gz();
    // }
    studyCycle();
  }
}


void timer(int minutes){
  int time = minutes; //minutes
  int chunks = minutes / 5;
  int progbarBar = 0;
  int progbarChunk = 0;
  //print start min, check if 0 min -> skip
  if (time < 10){     
      lcd.setCursor(10, 0);
      lcd.print(time);    
    }else{
      lcd.setCursor(9, 0);
      lcd.print(time);    
    }
    lcd.setCursor(14, 0);
    lcd.print("0");
    time--;
  //print empty progress bar
  lcd.setCursor(0,1);
  lcd.print("               ");
  for (int i = 0; i < chunks; i++){
     progressBar(i,1,0);
  }
  //update time
  while(time >= 0){
    //display minutes
    if (time < 10){
      lcd.setCursor(9, 0);
      lcd.print(" ");
      lcd.setCursor(10, 0);
      lcd.print(time);    
    }else{
      lcd.setCursor(9, 0);
      lcd.print(time);    
    }
    //display seconds
    for(int i = 59; i >= 0; i--){
      if(i < 10){
        lcd.setCursor(13, 0);
        lcd.print(" ");
        lcd.setCursor(14, 0);
        lcd.print(i);
      }else{
        lcd.setCursor(13, 0);
        lcd.print(i);
      }
      delay(sec);
    }
    time--;
    //prog bar
    progbarBar++;
    progressBar(progbarChunk, 1, progbarBar);
    if (progbarBar == 5){
      progbarBar = 0;
      progbarChunk++;
    }
  }
}

void work(int time){
  int chunks = time / 5;
  lcd.setCursor(0, 0);
  lcd.print("work       m   s");
  timer(time);
}

void shortBreak(){
  lcd.setCursor(0, 0);
  lcd.print("rest       m   s");
  timer(5);
}

void longBreak(){
  int chunks = 30 /5;
  lcd.setCursor(0, 0);
  lcd.print("rest       m   s");
  timer(30);
}

void gz(){
  lcd.clear();
  thumbsup();
  for (int i = 0; i < 5; i++){
    lcd.setCursor(8, 1);
    lcd.print("NICE!");
    delay(500);
    thumbsupHigh();
    delay(500);
    lcd.setCursor(8,1);
    lcd.print("     ");
    delay(200);
    thumbsup();
  }
  lcd.clear();
}

void studyCycle(){
  for(int i = 1; i < 4; i++){
    cycleBar(i);
    work(focusTime);
    gz();
    shortBreak();
  }
  cycleBar(4);
  work(focusTime);
  gz();
  longBreak();
}

void progressBar(int col, int row, int state){
  byte bar0[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00000,B11111};
  byte bar1[8] = {B10000,B10000,B10000,B10000,B10000,B10000,B10000,B11111};
  byte bar2[8] = {B11000,B11000,B11000,B11000,B11000,B11000,B11000,B11111};
  byte bar3[8] = {B11100,B11100,B11100,B11100,B11100,B11100,B11100,B11111};
  byte bar4[8] = {B11110,B11110,B11110,B11110,B11110,B11110,B11110,B11111};
  byte bar5[8] = {B11111,B11111,B11111,B11111,B11111,B11111,B11111,B11111};
  lcd.createChar(0, bar0);
  lcd.createChar(1, bar1);
  lcd.createChar(2, bar2);
  lcd.createChar(3, bar3);
  lcd.createChar(4, bar4);
  lcd.createChar(5, bar5);
  lcd.setCursor(col, row);
  lcd.write(state);
}

void cycleBar(int state){
  byte cyc1[8] = {B00000,B11000,B11000,B00000,B00000,B00000,B00000,B00000};
  byte cyc2[8] = {B00000,B11011,B11011,B00000,B00000,B00000,B00000,B00000};
  byte cyc3[8] = {B00000,B11011,B11011,B00000,B00000,B11000,B11000,B00000};
  byte cyc4[8] = {B00000,B11011,B11011,B00000,B00000,B11011,B11011,B00000};
  lcd.createChar(6, cyc1);
  lcd.createChar(7, cyc2);
  lcd.createChar(8, cyc3);
  lcd.createChar(9, cyc4);
  lcd.setCursor(15, 1);
  lcd.write(state + 5);
}

void thumbsup() {
  //1 3 5
  //0 2 4
  byte thumb0[8] = {B00100,B00011,B00100,B00011,B00100,B00011,B00010,B00001};
  byte thumb1[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00000,B00011};
  byte thumb2[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00001,B11110};
  byte thumb3[8] = {B00000,B01100,B10010,B10010,B10001,B01000,B11110,B00000};
  byte thumb4[8] = {B00010,B00010,B00010,B00010,B00010,B01110,B10000,B00000};
  byte thumb5[8] = {B00000,B00000,B00000,B00000,B00000,B10000,B01000,B00110};
  lcd.createChar(0, thumb0);
  lcd.createChar(1, thumb1);
  lcd.createChar(2, thumb2);
  lcd.createChar(3, thumb3);
  lcd.createChar(4, thumb4);
  lcd.createChar(5, thumb5);
  lcd.setCursor(3,1);
  lcd.write(0);
  lcd.setCursor(3,0);
  lcd.write(1);
  lcd.setCursor(4,1);
  lcd.write(2);
  lcd.setCursor(4,0);
  lcd.write(3);
  lcd.setCursor(5,1);
  lcd.write(4);
  lcd.setCursor(5,0);
  lcd.write(5);
}

void thumbsupHigh() {
  //1 3 5
  //0 2 4
  byte thumb0[8] = {B00011,B00100,B00011,B00100,B00011,B00010,B00001,B00000};
  byte thumb1[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00011,B00100};
  byte thumb2[8] = {B00000,B00000,B00000,B00000,B00000,B00001,B11110,B00000};
  byte thumb3[8] = {B01100,B10010,B10010,B10001,B01000,B11110,B00000,B00000};
  byte thumb4[8] = {B00010,B00010,B00010,B00010,B01110,B10000,B00000,B00000};
  byte thumb5[8] = {B00000,B00000,B00000,B00000,B10000,B01000,B00110,B00010};
  lcd.createChar(0, thumb0);
  lcd.createChar(1, thumb1);
  lcd.createChar(2, thumb2);
  lcd.createChar(3, thumb3);
  lcd.createChar(4, thumb4);
  lcd.createChar(5, thumb5);
  lcd.setCursor(3,1);
  lcd.write(0);
  lcd.setCursor(3,0);
  lcd.write(1);
  lcd.setCursor(4,1);
  lcd.write(2);
  lcd.setCursor(4,0);
  lcd.write(3);
  lcd.setCursor(5,1);
  lcd.write(4);
  lcd.setCursor(5,0);
  lcd.write(5);
}
