#include <Wire.h>

#include <LiquidCrystal_I2C.h>

int counter = 0;
int loops = 0;

LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD address: 0x27 for 16x2, alt: 0x3F

void setup() {
  //Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
}
void loop() {
  lcd.setCursor(0, 0);
//lcd.print("0000000000000000");
  lcd.print("WORK   -  25 MIN");
  lcd.setCursor(13,1);
  lcd.print("1/4");
  lcd.setCursor(0,1);
  lcd.print(counter);
  counter = counter + 1;
  delay(1000);
  loops++;
  if (loops == 10){
    lcd.clear();
    thumbsup();
    delay(2000); 
    loops = 0;
    counter += 3;
    lcd.clear();
  }
}

void work(){
  int focusTime = 25; //minutes
  int ms = 60000; //1 min in ms

  while(focusTime > 0){
    lcd.setCursor(0, 0);
    lcd.print("WORK   -  25 MIN");
    
  }
}

void shortBreak(){

}

void longBreak(){

}

void studyCycle(){
  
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
