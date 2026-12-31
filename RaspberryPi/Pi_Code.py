import serial
import krpc
import time

placeholder = 0
message = 0

last_send = 0

connection = serial.Serial("/dev/ttyACM0", 9600)
time.sleep(2)


pitch_normal = 0.0
yaw_normal = 0.0
pitchval = 0
yawval = 0

conn = krpc.connect (
    name = "Control Panel",
#   address = "insert IP address" #
    port=50000
    
)

vessel = conn.space_center.active_vessel

while True:
    if connection.in_waiting > 0:
        placeholder = connection.readline()
        message = placeholder.decode().strip()

        if message == "STAGE":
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

    if time.time() - last_send > 0.2:
        connection.write(f"{int(vessel.orbit.apoapsis_altitude)}\n".encode())  
        last_send = time.time()
