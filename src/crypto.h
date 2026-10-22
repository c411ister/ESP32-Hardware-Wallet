#ifndef CRYPTO_H
#define CRYPTO_H

#include <Arduino.h>

bool generateKeyPair();

bool getPublicKey(unsigned char *buffer);

#endif

