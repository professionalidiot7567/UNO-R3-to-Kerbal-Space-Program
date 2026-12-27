import serial
import krpc
import time

placeholder = 0
message = 0
sas_state = 0
rcs_state = 0
gear_state = 0
connection = serial.Serial("/dev/ttyACM0", 9600)
pitch_normal = 0.0
yaw_normal = 0.0
pitchval = 0
yawval = 0

conn = krpc.connect (
    name = "Control Panel",
//    address = "insert IP address, //
    port=50000
    
)

vessel = conn.space_center.active_vessel

while True:
    placeholder = connection.readline()
    message = placeholder.decode().strip()
    
    if message == "SAS_BUTTON" and sas_state == False:
        sas_state = True
        print("SAS Command Recognized")
        vessel.control.sas = True
        connection.write("SAS:1\n".encode())
    elif message == "SAS_BUTTON" and sas_state == True:
        vessel.control.sas = False
        sas_state = False
        connection.write("SAS:0\n".encode())
        
    elif message == "RCS_BUTTON" and rcs_state == False:
        rcs_state = True
        print("RCS Command Recognized")
        vessel.control.rcs = True
    elif message == "RCS_BUTTON" and rcs_state == True:
        vessel.control.rcs = False
        rcs_state = False
    
    elif message == "GEAR_BUTTON" and gear_state == False:
        gear_state = True
        print("GEAR Command Recognized")
        vessel.control.gear = True
    elif message == "GEAR_BUTTON" and gear_state == True:
        vessel.control.gear = False
        gear_state = False
        
    elif message == "MAX_THROTTLE":
        print("Max Throttle Command Recognized")
        vessel.control.throttle = 1.0
    elif message == "MIN_THROTTLE":
        print("Min Throttle Command Recognized")
        vessel.control.throttle = 0.0
        
    elif message == "STAGE":
        print("Stage Command Recognized")
        vessel.control.activate_next_stage()
        connection.write("STAGE:1\n".encode())

        
    elif message == "pitch:":
        print("PITCH VALUE RECIEVED")
        pitchval = int(connection.readline().decode().strip())
        print("PITCH:", pitchval)
        pitch_normal = (pitchval - 516)/507
        vessel.control.pitch = pitch_normal
        
    elif message == "yaw:":
        print("YAW VALUE RECIEVED")
        yawval = int(connection.readline().decode().strip())
        print("YAW:", yawval)
        yaw_normal = (yawval - 516)/507
        vessel.control.yaw = yaw_normal
        
    elif message == "REMOTE_POWER":
        vessel.control.sas = True
    elif message == "REMOTE_REWIND":
        vessel.control.sas = False
    elif message == "REMOTE_VOLUP":
        conn.space_center.camera.mode = conn.space_center.CameraMode.map
    elif message == "REMOTE_PAUSE":
        conn.space_center.camera.mode = conn.space_center.CameraMode.automatic
    elif message == "REMOTE_FUNC":
        conn.space_center.rails_warp_factor = min(conn.space_center.rails_warp_factor + 1, conn.space_center.maximum_rails_warp_factor)
    elif message == "REMOTE_FORWARD":
        conn.space_center.rails_warp_factor = max(conn.space_center.rails_warp_factor - 1, 0)
       
    else:
        message != "STAGE"
        connection.write("STAGE:0\n".encode())
        

        

        
