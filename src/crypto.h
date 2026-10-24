#ifndef CRYPTO_H
#define CRYPTO_H

#include <Arduino.h>

bool generateKeyPair();

bool getPublicKey(unsigned char *buffer);
bool initCrypto();
bool signHash(const unsigned char *hash, unsigned char *signature);
#endif

