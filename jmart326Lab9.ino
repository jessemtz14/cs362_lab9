/*
Jesse Martinez, 658653608, jmart326
TA - Jonathan
Lab 9 - RGB LED
Description - This project is allows you to change the color on the RGB LED with a joystick. Also, depending on the values that are read in from the joystick, 
              it will either dim or brighten the other LED lights to show that which colors are being used to make the color on the RGB LED. The red and green LED 
              are controlled by the joystick and the blue led is controlled by the potentiometer. So if the potentiometer reading is low, then the blue led is off,
              if high, then the blue LED is brightly lit. 
Assumtions - While i was working on this lab, I assumed that conecting the regular LEDs to non PWM connections would not change the result. However, after trial and error,
             I realized that it needed to be connected to the PWM pins because those values needed to be constantly updated for the brightness values. 
References - https://howtomechatronics.com/tutorials/arduino/how-to-use-a-rgb-led-with-arduino/
             https://arduinogetstarted.com/tutorials/arduino-rgb-led
             https://docs.arduino.cc/tutorials/generic/secrets-of-arduino-pwm/
             https://projecthub.arduino.cc/semsemharaz/interfacing-rgb-led-with-arduino-b59902
             https://howtomechatronics.com/tutorials/arduino/how-to-use-a-rgb-led-with-arduino/
             https://arduinogetstarted.com/tutorials/arduino-rgb-led
*/
const int joyStickXPin = A0;
const int joyStickYPin = A1;
const int potentiometerPin = A2;

const int redRGB = 5;
const int greenRGB = 6;
const int blueRGB = 9;

const int redLED = 10;
const int greenLED = 3;
const int blueLED = 11;

int joyStickXVal, joyStickYVal, potentiometerVal;

unsigned long prevMillis = 0;
const long interval = 10; //10 milliseconds

void setup(){
  Serial.begin(9600);

  pinMode(redRGB, OUTPUT);
  pinMode(greenRGB, OUTPUT);
  pinMode(blueRGB, OUTPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
}
void loop(){
  unsigned long currMillis = millis();
  
  if(currMillis - prevMillis >= interval){
    prevMillis = currMillis;

    //READ FROM JOYSTICK AND POTENTIOMETER
    joyStickXVal = analogRead(joyStickXPin);
    joyStickYVal = analogRead(joyStickYPin);
    potentiometerVal = analogRead(potentiometerPin);

    //range from 0-255, dividing by 4 gets the proper rgb values
    int newRedRGB = joyStickXVal / 4;
    int newGreenRGB = joyStickYVal / 4;
    int newBlueRGB = potentiometerVal / 4;

    //update the rgb values
    analogWrite(redRGB, newRedRGB);
    analogWrite(greenRGB, newGreenRGB);
    analogWrite(blueRGB, newBlueRGB);

    updateLEDs(redLED, newRedRGB);
    updateLEDs(greenLED, newGreenRGB);
    updateLEDs(blueLED, newBlueRGB);

    // Debugging: Print values to serial monitor
    Serial.print("Joystick X: ");
    Serial.print(joyStickXVal);
    Serial.print(", Joystick Y: ");
    Serial.print(joyStickYVal);
    Serial.print(", Potentiometer: ");
    Serial.println(potentiometerVal);
  }
  

}
void updateLEDs(int pin, int val){
  int brightness = val / 4;
  analogWrite(pin, brightness);
}