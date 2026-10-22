import serial
import time


esp = serial.Serial('/dev/ttyUSB0', 115200, timeout=2)

time.sleep(2)

response = esp.readline().decode().strip()

print(response)

esp.write(b"GET_PUBLIC_KEY\n")
response = esp.readline().decode().strip()
print(response)

public_key = esp.read(33)
print("Public key bytes read:", len(public_key))
print("Data:", (public_key.hex()))


test_data = bytes(range(32))
message = "SIGN:" + test_data.hex() + "\n"
#converts to bytes.
esp.write(message.encode())
response = esp.readline().decode().strip()

print(response)
#strip(): removes unnecessary spaces and characters.


esp.close()
