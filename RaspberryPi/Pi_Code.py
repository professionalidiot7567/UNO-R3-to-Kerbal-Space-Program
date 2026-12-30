while True:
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
