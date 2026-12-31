# UNO-R3-to-Kerbal-Space-Program
Allows for control of KSP using UNO R3 buttons, a remote and a joystick, modded in game with kPRC v.0.9.0.

**Requires:**
 - Raspberry Pi 5
 - Uno R3 Controller Board
 - KSP v1.12.5 w/ kPRC v0.9.0 installed
 - Thumb Joystick (1)
 - LCD 1602 screen (1)
 - R3 Compatable IR Sensor and Remote (1)

**Key binds are mapped as follows:**
- Joystick X- Yaw
- Joystick Y- Pitch
- Joystick Press- Stage
  
- Remote Power: 
- Remote Rewind: 
- Remote Vol +: 
- Remote Vol -: 
- Remote Func/Stop: 
- Remote Forward: 

_The goal of this project is to reach a state where KSP can be fully controlled via an R3._


**Architecture:**
  - Arduino UNO R3: Reads physical buttons/joystick inputs
  - Raspberry Pi 5: Runs Python program that processes serial input
  - PC: Runs Kerbal Space Program and kPRC

_Note: Requires YOU to fill in your own IP address in Pi_Code.py once a kPRC server has been established_
