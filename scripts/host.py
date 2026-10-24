import serial
import time
import ecdsa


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


#the goal is to receive the 64byte digital signature sent by the ESP32 in Python
if response == "SIGN_REQUEST_RECEIVED":
    response = esp.readline().decode().strip()
    if response == "SIGNATURE":
        signature = esp.read(64)
        print("Signature:", signature.hex())

        public_key_obj = ecdsa.VerifyingKey.from_string(
            public_key,
            curve=ecdsa.SECP256k1,
            valid_encodings=["compressed"]
        )

        is_valid = public_key_obj.verify_digest(
            signature,
            test_data,
            sigdecode=ecdsa.util.sigdecode_string
        )

        print("Signature valid:", is_valid)

esp.close()
