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


  if(generateKeyPair()){
    Serial.println("SECP256K1_SUCCESS");
  }

  else{
    Serial.println("SECP256K1_ERROR");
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
      }
    }

    else{
      Serial.println("ERROR_COMMAND");
    }
  }  
}
