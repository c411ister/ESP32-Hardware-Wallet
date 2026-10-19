import serial
import time


esp = serial.Serial('/dev/ttyUSB0', 115200, timeout=2)

time.sleep(2)

test_data = bytes(range(32))
message = "SIGN:" + test_data.hex() + "\n"
#converts to bytes.
esp.write(message.encode())

#strip(): removes unnecessary spaces and characters.
response = esp.readline().decode().strip()

print(response)
esp.close()
