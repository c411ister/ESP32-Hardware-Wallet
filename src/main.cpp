#include <Arduino.h>
#include "crypto.h"


//checks if the data is hexadecimal.
bool isValidHex(String data){
  for(char c:data){
    if(!isxdigit((unsigned char)c)){
        return false;
    }
  }

  return true;
}


void setup(){
  Serial.begin(115200);
  Serial.setTimeout(1000);
  delay(1000);

  if(!initCrypto()){
    Serial.println("_CRYPTO_INIT_ERROR");
    
    while(true){
      delay(1000);
    }
  }

  if(!generateKeyPair()){
    Serial.println("SECP256K1_ERROR");
    while(true){
      delay(1000);
    }
  }


  else{
    Serial.println("SECP256K1_SUCCESS");
  }

}

void loop(){
  if(Serial.available()>0){
    String command = Serial.readStringUntil('\n');
    //removes unnecessary spaces and characters.
    command.trim();

    if(command == "GET_PUBLIC_KEY"){
      unsigned char buffer[33];
      getPublicKey(buffer);

      Serial.println("PUBKEY");
      Serial.write(buffer,33);
    }

    else if(command.startsWith("SIGN:")){
      String data = command.substring(5);

      if(data.length() != 64){
        Serial.println("ERROR_LENGTH");
      }

      else if(!isValidHex(data)){
        Serial.println("ERROR_HEX");

      }

      else{
        Serial.println("SIGN_REQUEST_RECEIVED");
        unsigned char hash[32];

        //converts hex data to bytes
        for(int i=0; i<32; i++){
          String hexByte = data.substring(i*2, i*2 +2);
          /*(unsigned char) is used to convert the resulting number to the unsigned char data type
          hexByte.c_str()--> Converts the text into a form the function can read
          16--> Reads the number as hexadecimal
          */
          hash[i] = (unsigned char) strtoul(hexByte.c_str(),NULL,16);
        }

        unsigned char signature[64];
        //sign the hash and stop if signing fails
        if(signHash(hash, signature) == false){
          Serial.println("SIGN_ERROR");
          return;
        
        }

        Serial.println("SIGNATURE");
        Serial.write(signature, 64);
      }
    }

    else{
      Serial.println("ERROR_COMMAND");
    }
  }  
}
