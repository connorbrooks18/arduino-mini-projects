// STEPPER DEFINITIONS
#define SP1 5
#define SP2 6
#define SP3 7
#define SP4 8
#define STEPS_PER_REV 2048

// BUTTON
#define BUTTON_PIN 2
int button_val = HIGH; // HIGH/true/1 or LOW/false/0. HIGH is unpresed
int button_prev_val = HIGH;
bool buttonRelease = false;


// libraries
#include <Stepper.h>

Stepper step = Stepper(STEPS_PER_REV, SP1, SP3, SP2, SP4);

// functions

void updateButtonVars(){
  buttonRelease = false;
  button_prev_val = button_val;
  button_val = digitalRead(BUTTON_PIN);
  if(button_prev_val == LOW && button_val == HIGH){
    buttonRelease = true;
  }
}

void setup() {
  step.setSpeed(5);  

  pinMode(BUTTON_PIN, INPUT_PULLUP);
}


void loop() {
  updateButtonVars();
  if (buttonRelease){
    step.step(128);
  }

}
