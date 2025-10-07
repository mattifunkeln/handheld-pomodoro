//anode rgb led
//pin order: red, common(+), green, blue

int redPin = 15;
int greenPin = 2;
int bluePin = 4;
//int startButton = 7;


void setup() {
  Serial.begin(115200);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  //pinMode(7, INPUT); //button
}

// void colourChange(int pin, int newPin){
//   //Serial.printf("%1 -> %2",pin, newPin); //??
//   int prevColour = 0;
//   int colour = 255;
//   for(; colour >= 0;){ 
//     analogWrite(newPin, colour);
//     delay(40);
//     colour -= 8;
//     }
//   for(;prevColour <= 255;){
//     analogWrite(pin, prevColour);
//     prevColour--;
//     delay(40);
//     prevColour += 8;
//   }
//   //Serial.printf("%1", newPin); //??
// }

void tinyColourChange(int pin, int newPin, int timeInMinutes){
  int oldColour = 0;
  int newColour = 255;

  int intervall = timeInMinutes * 60 / 6; //every 10 sec
  int breakTime = timeInMinutes * 60000  / intervall;
  int colourChangeAmount = 255 / intervall;
  int totalIntervalls = intervall;
  int intervallsPassed = 0;

  while(intervall > 0){
      analogWrite(newPin, newColour);
      //vdelay(40);
      newColour -= colourChangeAmount;

      analogWrite(pin, oldColour);
      delay(40);
      oldColour += colourChangeAmount;

      delay(breakTime);
      intervallsPassed++;
      Serial.print(intervallsPassed);
      Serial.print("/");
      Serial.print(totalIntervalls);
      if(intervall > 1){
        Serial.print(", ");
      }

      intervall--;
  }
  Serial.println(".");
}

// void colourRed(){
//   analogWrite(blue, 255);
//   analogWrite(red, 0);
//   analogWrite(green, 255);  
//   Serial.println("red");
//   delay(10);

// }

// void colourGreen(){
//   analogWrite(blue, 255);
//   analogWrite(red, 255);
//   analogWrite(green, 0);
//   Serial.println("green");
//   delay(10);
// }

// void colourBlue(){
//   analogWrite(blue, 0);
//   analogWrite(red, 255);
//   analogWrite(green, 255);  
//   Serial.println("blue");
//   delay(10);
// }

void setColourRGB(int redValue, int greenValue, int blueValue){
  int r = redValue -255;
  if (r < 0){
    r *= (-1);
    }
  int g = greenValue -255;
  if (g < 0){
    g *= (-1);
    }
  int b = blueValue -255;
  if (b < 0){
    b *= (-1);
    }

  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
  delay(10);
}

void ledOff(){
  setColourRGB(0, 0, 0);  
  delay(10);
}

void startSignal(int r, int g, int b){
  for(int i = 0; i < 3; i++){
    setColourRGB(r, g, b);
    delay(2000);
    ledOff();
    delay(1000);
  }
  setColourRGB(r, g, b);
  delay(10);
}

void endSignal(int r, int g, int b){
    for(int i = 0; i < 10; i++){
      setColourRGB(r, g, b);
      delay(200);
      ledOff();
      delay(100);
    }
}

void workTimer(int timeInMinutes){
  delay(10);
  Serial.print("work session starts now. ");
  Serial.print(timeInMinutes);
  Serial.println(" min.");

  startSignal(255, 0, 0); //red
  tinyColourChange(redPin, bluePin, timeInMinutes);
  endSignal(255, 0, 0); //red
}

void breakTimer(int timeInMinutes){
  Serial.print("break starts now. ");
  Serial.print(timeInMinutes);
  Serial.println(" min.");

  startSignal(0, 255, 0); //green
  tinyColourChange(greenPin, redPin, timeInMinutes);
  endSignal(0, 255, 0); //green
}



void loop() {
  workTimer(1);
  delay(3000);
  breakTimer(1);
  delay(3000); 

// test
  // Serial.println("red");
  // setColourRGB(255, 0, 0); //red
  // delay(3000); 

  // Serial.println("green");
  // setColourRGB(0, 255, 0); //green
  // delay(3000); 
  
  // Serial.println("blue");
  // setColourRGB(0, 0, 255); //red
  // delay(3000); 
}

//todo: wait for start button; buzzer sound?