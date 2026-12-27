int SAS_BUTTON = 2; //t
int RCS_BUTTON = 3; //r
int GEAR_BUTTON = 5; // g
int MAX_THROTTLE = 6; //technically i can use this to control; z
int MIN_THROTTLE = 8; //x
int RED_LED = 4; // three led controls are analog to prevent clutter on board with wires
int GREEN_LED = 2;
int BLUE_LED = 0;
int YAW = 1;
int PITCH = 5; //no roll : (
int STAGE = 10; // this is pressing down on joystick
int buttonCurrent = HIGH;
int buttonLast = HIGH;

void setup() {
  // put your setup code here, to run once:
  pinMode(SAS_BUTTON, INPUT_PULLUP);
  pinMode(RCS_BUTTON, INPUT_PULLUP);
  pinMode(GEAR_BUTTON, INPUT_PULLUP);
  pinMode(MAX_THROTTLE, INPUT_PULLUP);
  pinMode(MIN_THROTTLE, INPUT_PULLUP);
  pinMode(RED_LED, INPUT_PULLUP);
  pinMode(GREEN_LED, INPUT_PULLUP);
  pinMode(BLUE_LED, INPUT_PULLUP);
  pinMode(STAGE, INPUT_PULLUP);
  Serial.begin(9600);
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
}
