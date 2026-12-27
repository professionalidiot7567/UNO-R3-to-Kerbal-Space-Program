#include <IRremote.h>

IRrecv recv(12);   
decode_results results;     

int SAS_BUTTON = 2; //t
int RCS_BUTTON = 3; //r
int GEAR_BUTTON = 5; // g
int MAX_THROTTLE = 6; //technically i can use this to control; z
int MIN_THROTTLE = 8; //x
int RED_LED = A4; // three led controls are analog to prevent clutter on board with wires
int GREEN_LED = A2;
int BLUE_LED = A0;
int YAW = A1;
int PITCH = A5; //no roll : (
int STAGE = 10; // this is pressing down on joystick
int buttonCurrent = HIGH;
int buttonLast = HIGH;
String pi_input;

void setup() {
  // put your setup code here, to run once:
  pinMode(SAS_BUTTON, INPUT_PULLUP);
  pinMode(RCS_BUTTON, INPUT_PULLUP);
  pinMode(GEAR_BUTTON, INPUT_PULLUP);
  pinMode(MAX_THROTTLE, INPUT_PULLUP);
  pinMode(MIN_THROTTLE, INPUT_PULLUP);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(STAGE, INPUT_PULLUP);
  Serial.begin(9600);
  recv.enableIRIn();
}

void led() {
  if (Serial.available() > 0) {
    pi_input = Serial.readStringUntil('\n');
    pi_input.trim();
    if(pi_input == "SAS:1") {
      digitalWrite(RED_LED, HIGH);
    }
    if(pi_input == "SAS:0") {
      digitalWrite(RED_LED, LOW);
   }
   if(pi_input == "STAGE:1") {
      digitalWrite(BLUE_LED, HIGH);
    }
    if(pi_input == "STAGE:0") {
      digitalWrite(BLUE_LED, LOW);
   }
 }
}
 
void signal(){
  if (recv.decode(&results) == true) {
    recv.resume();

    if(results.value == (16753245)) {
      Serial.println("REMOTE_POWER");
    }
    
    if(results.value == (16720605)) {
      Serial.println("REMOTE_REWIND");
    }
   if(results.value == (16736925)) {
      Serial.println("REMOTE_VOLUP");
    }
   if(results.value == (16712445)) {
      Serial.println("REMOTE_PAUSE");
    }
    if(results.value == (16769565)) {
      Serial.println("REMOTE_FUNC");
    }
    if(results.value == (16761405)) {
      Serial.println("REMOTE_FORWARD");
    }
  }
}

void loop() {
  buttonCurrent = digitalRead(STAGE);
  // put your main code here, to run repeatedly:
  if (digitalRead(SAS_BUTTON) == LOW) {
    Serial.println("SAS_BUTTON");
  }
  if (digitalRead(RCS_BUTTON) == LOW) {
    Serial.println("RCS_BUTTON");
  }
  if (digitalRead(GEAR_BUTTON) == LOW) {
    Serial.println("GEAR_BUTTON");
  }
  if (digitalRead(MAX_THROTTLE) == LOW) {
    Serial.println("MAX_THROTTLE");
  }
  if (digitalRead(MIN_THROTTLE) == LOW) {
    Serial.println("MIN_THROTTLE");
  }
  if(analogRead(YAW) < 476 || analogRead(YAW) > 556) {
      Serial.println(("yaw:"));
    Serial.println(analogRead(YAW));
  }
  if(analogRead(PITCH) < 476 || analogRead(PITCH) > 556) {
    Serial.println(("pitch:"));
    Serial.println(analogRead(PITCH));
  }
  if (buttonCurrent != buttonLast) {
    if (buttonCurrent == LOW && buttonLast == HIGH) {
          Serial.println("STAGE");
    }
    buttonLast = buttonCurrent;
  }
  led();
  signal();
}
