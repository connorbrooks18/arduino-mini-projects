#include <Servo.h>

#define JOYSTICK_X_PIN A2
#define JOYSTICK_Y_PIN A3
#define JOYSTICK_BUTTON_PIN 2
#define SERVO_PIN 3


// 0 in middle, 100 up/right, -100 down/left
short x,y;
byte pressed; 
Servo s;


void setup() {
  Serial.begin(9600);
  s.attach(SERVO_PIN);


  pinMode(JOYSTICK_BUTTON_PIN, INPUT_PULLUP);

}

void updateJoystickVariables(){

  x = analogRead(JOYSTICK_X_PIN);
  x = map(x, 0, 1023, -100, 100);
  if(abs(x) < 15) x = 0;


  y = analogRead(JOYSTICK_Y_PIN);
  y = -map(y, 0, 1023, -100, 100);
  if(abs(y) < 15) y = 0;

  pressed = digitalRead(JOYSTICK_BUTTON_PIN); 
}

void printJoystickVariables(){

  Serial.print("X: ");
  Serial.println(x);
  Serial.print("Y: ");
  Serial.println(y);
  Serial.print("Pressed: ");
  Serial.println(isPressed());
}

char* isPressed(){
  if(pressed == 0){
    return "true";
  }
  return "false";
}

void updateServoPos(){
  s.write(map(-x, -100,  100, 0, 180));
}

void printServoPos(){
  Serial.print("Deg: ");
  Serial.println(s.read());
}

void control() {
  // update variables
  updateJoystickVariables();
  updateServoPos();

  // do actions

  // print stuff
  printServoPos();
  printJoystickVariables();
  
  // delay as desired
  delay(250);
}

void react(){
 updateJoystickVariables(); 
  long r = random(0, 10 * 1000);
  delay(r);
  updateJoystickVariables(); 
  int start = millis();
  s.write(180);
  if(pressed == 0){
    Serial.println("FALSE START!");
    return;
  }
  while(pressed != 0){
    updateJoystickVariables();
  }
  int hit = millis();
  Serial.print("time: ");
  Serial.println(hit - start);
  s.write(90);
  delay(500);
  updateJoystickVariables();


}

void loop(){
  //control();
  react();
  
}
