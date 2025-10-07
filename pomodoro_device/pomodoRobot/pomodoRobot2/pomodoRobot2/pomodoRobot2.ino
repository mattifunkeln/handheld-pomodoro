#include <LiquidCrystal_I2C.h>

#include <ezButton.h>

#define LOOP_STATE_STOPPED 0
#define LOOP_STATE_STARTED 1

#define SETUP_STATE_STOPPED 0
#define SETUP_STATE_STARTED 1

#define REDPIN 14
#define GREENPIN 27
#define BLUEPIN 26

ezButton startButton(33);
ezButton setupButton(32);

int loopState = LOOP_STATE_STOPPED;
int setupState = SETUP_STATE_STOPPED;

int sec = 1000; //SET TO 1000, 10 FOR TESTING
int focusTime = 25;

// int grannySmithApple[3] = {185, 251, 192}; // #B9FBC0
// int lavenderPink[3] = {207, 186, 240}; // #CFBAF0
// int lavenderPink[3] = {219, 83, 117}; // # not lavender
//int laserLemon[3] = {255, 255, 102}; // #FFFF66


int red[3] = {255, 0, 0}; // #FF0000
int green[3] = {0, 255, 0}; // #00FF00
int blue[3] = {0, 0, 255}; // #FF0000
int yellow[3] = {255, 200, 0}; // #FFC800
//int neonYellow[3] = {255, 200, 31}; // #FFF01F
int violet[3] = {119, 0, 200}; // #7700C8



int color1[3] = {green[0], green[1], green[2]};
int color2[3] = {red[0], red[1], red[2]};
int color3[3] = {blue[0], blue[1], blue[2]};
int color4[3] = {yellow[0], yellow[1], yellow[2]};


LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD address: 0x27 for 16x2, alt: 0x3F


void setup() {
  //Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  //startButton.setDebounceTime(50); //buggy
  //setupButton.setDebounceTime(50); //buggy
}

void loop() {
  //++++++++++++++++++++++++++++ main menu ++++++++++++++++++++++++++++
  printMainMenu();
 //check for setup-button press
  setupButton.loop();
  if (setupButton.isPressed()) {
    if (setupState == SETUP_STATE_STOPPED)
      setupState = SETUP_STATE_STARTED;
    else
      setupState = SETUP_STATE_STOPPED;
  }
  delay(50); //check every ~50 ms if setup is pressed

  //++++++++++++++++++++++++++++ setup menu ++++++++++++++++++++++++++++
  if (setupState == SETUP_STATE_STARTED) { // condition to enter menu
    setupState = SETUP_STATE_STOPPED;
    lcd.clear();
    printSetupMenu();
    int timeIndicator = 0; //0=25, 1=60
    int setupEnd = 0;
    while(setupEnd == 0){
      //select duration
      setupButton.loop();
      if(setupButton.isPressed()){
        timeIndicator = changeSetupTime(timeIndicator);
      }
      //confirm choise
      startButton.loop();
      if (startButton.isPressed()){
        if(timeIndicator == 0){
          focusTime = 25;
        }else{
          focusTime = 60;
        }
        setupEnd = 1;
        clear2ndRow();
      }
    }
  }

  //++++++++++++++++++++++++++++ focus time ++++++++++++++++++++++++++++
  //check for start-button press
  startButton.loop();
  if (startButton.isPressed()) {
    if (loopState == LOOP_STATE_STOPPED)
      loopState = LOOP_STATE_STARTED;
    else // if(loopState == LOOP_STATE_STARTED)
      loopState = LOOP_STATE_STOPPED;
  }
  // real loop() funtion
  if (loopState == LOOP_STATE_STARTED) {
    lcd.clear();
    studyCycle();
  }
}

//++++++++++++++++++++++++++++ methods ++++++++++++++++++++++++++++

//light methods

void setRGB(int value, int colorPin){ //one pin
  int reverseValue = value - 255; //needed bc anode rgb led
  if (reverseValue < 0){
    reverseValue *= -1;
  }

  analogWrite(colorPin, reverseValue);
}

void setLEDColor(int color[]){ // all 3 pins
  setRGB(color[0], REDPIN);
  setRGB(color[1], GREENPIN);
  setRGB(color[2], BLUEPIN);
  delay(2);
}

void ledOff(){
  analogWrite(REDPIN, 255);
  analogWrite(GREENPIN, 255);
  analogWrite(BLUEPIN, 255);
}

void smoothColorChange(int color[], int newColor[]){
  int intervall = 10;
  int colorChange[3];
  int stepsR = (returnDifference(color[0], newColor[0])) / intervall;
  int stepsG = (returnDifference(color[1], newColor[1])) / intervall;
  int stepsB = (returnDifference(color[2], newColor[2])) / intervall;

  setLEDColor(color);
  colorChange[0] = color[0];
  colorChange[1] = color[1];
  colorChange[2] = color[2];

  for (int i = 0; i < intervall; i++){
    colorChange[0] = smoothChangeHelper(colorChange[0], newColor[0], stepsR);
    colorChange[1] = smoothChangeHelper(colorChange[1], newColor[1], stepsG);
    colorChange[2] = smoothChangeHelper(colorChange[2], newColor[2], stepsB);
    setLEDColor(colorChange);
    // setRGB(smoothChangeHelper(color[0], newColor[0], stepsR), REDPIN);
    // setRGB(smoothChangeHelper(color[1], newColor[1], stepsG), GREENPIN);
    // setRGB(smoothChangeHelper(color[2], newColor[2], stepsB), BLUEPIN);
    delay(80);
  }

  setLEDColor(newColor);
}

int smoothChangeHelper(int first, int second, int step){
  if (first < second){
    return first+step;
  }else{
    return first-step;
  }
}

int returnDifference(int first, int second){
  if (first < second){
    return second-first;
  }else{
    return first-second;
  }
}

void blinkLED(int repetitions, int color[], int newColor[]){
  int count = 0;
  while (count < repetitions){
    smoothColorChange(color, newColor);
    delay(500);
    ledOff();
    delay(500);
    count++;
  }
}

//LCD methods

void printMainMenu(){
  lcd.setCursor(0, 0);
  lcd.print("POMODORO");
  lcd.setCursor(11, 0);
  lcd.print("m");
  lcd.setCursor(0, 1);
  lcd.print("  setup  start  ");
  lcd.setCursor(9, 0);
  lcd.print(focusTime);
}

void printSetupMenu(){
  lcd.setCursor(0, 0);
  lcd.print("  setup:   m    ");
  lcd.setCursor(9, 0);
  lcd.print("25");
  printEmptyProgressBar(25);
}

int changeSetupTime(int timeIndicator){ //switch between 25m and 60m in setup menu
  //60
  if (timeIndicator == 0){
    updateSetupTime(60);
    printEmptyProgressBar(60);
    //timeIndicator = 1;
    return 1;
  }else{
    updateSetupTime(25);
    printEmptyProgressBar(25);
    //timeIndicator = 0;
    return 0;
  }
}

void updateSetupTime(int minutes){
  lcd.setCursor(9, 0);
  lcd.print(minutes);
}

void clear2ndRow(){
  lcd.setCursor(0,1);
  lcd.print("                ");
}

void printEmptyProgressBar(int minutes){
  int blocks = minutes / 5;
  clear2ndRow();
  for (int i = 0; i < blocks; i++){
    progressBar(i,1,0);
    delay(5); //needed?
  }
}

void timer(int minutes){
  int currentTime = minutes;
  int progbarBar = 0; //0-5 displays minutes 
  int progbarChunk = 0; // displays chunks of 5 min each, "column"
  //print start min, check if 0 min -> skip
  displayCurrentMinute(currentTime);
  //print start seconds
  lcd.setCursor(14, 0);
  lcd.print("0");
  currentTime--;
  //print empty progress bar
  printEmptyProgressBar(minutes);
  // wait first second
  delay(sec);

  //update time loop
  while(currentTime >= 0){
    displayCurrentMinute(currentTime);
    count60Seconds();
    currentTime--;
    //prog bar
    progbarBar++;
    progressBar(progbarChunk, 1, progbarBar);
    if (progbarBar == 5){
      progbarBar = 0;
      progbarChunk++;
    }
  }
}

void count60Seconds(){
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
}

void displayCurrentMinute(int minute){
   if (minute < 10){
      lcd.setCursor(9, 0);
      lcd.print(" ");
      lcd.setCursor(10, 0);
      lcd.print(minute);    
    }else{
      lcd.setCursor(9, 0);
      lcd.print(minute);    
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
  //int chunks = 30 / 5;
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
    setLEDColor(color1);
    gz();
    blinkLED(3, color1, color2);
    shortBreak();
    blinkLED(5, color3, color4);
  }
  cycleBar(4);
  work(focusTime);
  setLEDColor(color1);
  gz();
  blinkLED(3, color1, color2);
  longBreak();
  blinkLED(5, color3, color4);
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
