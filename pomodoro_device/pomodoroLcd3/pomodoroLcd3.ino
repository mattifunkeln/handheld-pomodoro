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

int focusTime = 25;

int loading = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD address: 0x27 for 16x2, alt: 0x3F


void setup() {
  //Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  startButton.setDebounceTime(50);

  
}


void loop() {

  lcd.setCursor(0, 0);
  lcd.print(" PRESS TO START ");
  lcd.setCursor(0, 1);
  lcd.print(" setup      min ");
  lcd.setCursor(9, 1);
  lcd.print(focusTime);

  setupButton.loop();

  //check for setup
  if (setupButton.isPressed()) {
    if (setupState == SETUP_STATE_STOPPED)
      setupState = SETUP_STATE_STARTED;
    else
      setupState = SETUP_STATE_STOPPED;
  }

  // change time
  if (setupState == SETUP_STATE_STARTED) {
    setupState = SETUP_STATE_STOPPED;
    lcd.setCursor(0, 0);
    lcd.print("     SETUP:     ");
    lcd.setCursor(0, 1);
    lcd.print("     25 MIN     ");
    int indicator = 0;
    int end = 0;
    while(end == 0){
      setupButton.loop();
      if(setupButton.isPressed()){
        if (indicator == 0){
          lcd.setCursor(0, 1);
          lcd.print("     60 MIN     ");
          focusTime = 60;
          indicator = 1;
        }else{
          lcd.setCursor(0, 1);
          lcd.print("     25 MIN     ");
          focusTime = 25;
          indicator = 0;
        }
      }
      delay(50);
      startButton.loop();
      if (startButton.isPressed()){
        end = 1;
      }
    }
  }
  

  startButton.loop();

  //check for start
  if (startButton.isPressed()) {
    if (loopState == LOOP_STATE_STOPPED)
      loopState = LOOP_STATE_STARTED;
    else // if(loopState == LOOP_STATE_STARTED)
      loopState = LOOP_STATE_STOPPED;
  }

  // if (loading == 0){
  //   lcd.setCursor(0, 1);
  //   lcd.print("o");
  //   loading++;
  // }
  // if (loading == 10){
  //   lcd.setCursor(0, 1);
  //   lcd.print(" ");
  //   loading++;
  // }
  // if(loading == 20){
  //   loading = 0;
  // }
  // delay(50);


//start study time
  if (loopState == LOOP_STATE_STARTED) {
    lcd.clear();
    work(focusTime);

    lcd.clear();
    thumbsup();
    delay(3000);
    lcd.clear();

    shortBreak();
  }

}


void timer(int minutes){
  int time = minutes; //minutes

//print start min, check if 0 min -> skip    
  if (time < 10){
      lcd.setCursor(11, 0);
      lcd.print(time);    
    }else{
      lcd.setCursor(10, 0);
      lcd.print(time);    
    }
    time--;
  
  while(time >= 0){
    //display minutes
    if (time < 10){
      lcd.setCursor(10, 1);
      lcd.print(" ");
      lcd.setCursor(11, 0);
      lcd.print(time);    
    }else{
      lcd.setCursor(10, 0);
      lcd.print(time);    
    }

    //display seconds
    for(int i = 59; i >= 0; i--){
      if(i < 10){
        lcd.setCursor(10, 1);
        lcd.print(" ");
        lcd.setCursor(11, 1);
        lcd.print(i);
      }else{
        lcd.setCursor(10, 1);
        lcd.print(i);
      }
      delay(1000);
    }
    time--;
  }
}

void work(int time){
  lcd.setCursor(0, 0);
  lcd.print("WORK   -     MIN");
  lcd.setCursor(13, 1);
  lcd.print("SEC");
  timer(time);
}

void shortBreak(){
  lcd.setCursor(0, 0);
  lcd.print("BREAK  -     MIN");
  lcd.setCursor(13, 1);
  lcd.print("SEC");
  timer(5);
}

void longBreak(){
  lcd.setCursor(0, 0);
  lcd.print("BREAK  -     MIN");
  lcd.setCursor(13, 1);
  lcd.print("SEC");
  timer(30);
}

void studyCycle(){
  for(int i = 0; i < 4; i++){
    work(focusTime);
    shortBreak();
  }
  work(focusTime);
  longBreak();
}

void thumbsup() {
  byte thumb1[8] = {B00100,B00011,B00100,B00011,B00100,B00011,B00010,B00001};
  byte thumb2[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00000,B00011};
  byte thumb3[8] = {B00000,B00000,B00000,B00000,B00000,B00000,B00001,B11110};
  byte thumb4[8] = {B00000,B01100,B10010,B10010,B10001,B01000,B11110,B00000};
  byte thumb5[8] = {B00010,B00010,B00010,B00010,B00010,B01110,B10000,B00000};
  byte thumb6[8] = {B00000,B00000,B00000,B00000,B00000,B10000,B01000,B00110};
  lcd.createChar(0, thumb1);
  lcd.createChar(1, thumb2);
  lcd.createChar(2, thumb3);
  lcd.createChar(3, thumb4);
  lcd.createChar(4, thumb5);
  lcd.createChar(5, thumb6);
  lcd.setCursor(4,1);
  lcd.write(0);
  lcd.setCursor(4,0);
  lcd.write(1);
  lcd.setCursor(5,1);
  lcd.write(2);
  lcd.setCursor(5,0);
  lcd.write(3);
  lcd.setCursor(6,1);
  lcd.write(4);
  lcd.setCursor(6,0);
  lcd.write(5);
}
