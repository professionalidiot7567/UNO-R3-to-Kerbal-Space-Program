#include <IRremote.h>
#include <LiquidCrystal.h>

LiquidCrystal screen(7, 8, 9, 10, 11, 12);

IRrecv recv(2);   
decode_results results;  

int STAGE = 4; 
int YAW = A0; 
int PITCH = A1;

int buttonCurrent = HIGH;
int buttonLast = HIGH;

String incoming;


void setup() {
  pinMode(STAGE, INPUT_PULLUP);
  Serial.begin(9600);
  recv.enableIRIn();

  screen.begin(16, 2);
  screen.print("Apoapsis");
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
  signal();

  if (Serial.available() > 0) {
    incoming = Serial.readStringUntil('\n');
    incoming.trim();
    
    screen.setCursor(0, 1);
    screen.print("                "); 
    screen.setCursor(0, 1);
    screen.print(incoming);
  }
}

