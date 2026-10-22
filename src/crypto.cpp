#include "crypto.h"
//for calculating Q = d * G
#include <mbedtls/ecp.h>
#include <mbedtls/entropy.h>
//generates random numbers using entropy
#include <mbedtls/ctr_drbg.h>


static mbedtls_ecp_keypair keyPair;

bool generateKeyPair(){

    //stores entropy sources. not random data directly
    mbedtls_entropy_context entropy;
    //stores the AES key, counter and reseed counter
    mbedtls_ctr_drbg_context ctr_drbg;

    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);
    mbedtls_ecp_keypair_init(&keyPair);
    
    //to change the initial AES key and counter values used by the DRBG
    const char *personalization = "ESP32_WALLET";

    int result = mbedtls_ctr_drbg_seed(
        &ctr_drbg,
        mbedtls_entropy_func,
        &entropy,
        (const unsigned char *)personalization,
        strlen(personalization)
    );


    if(result ==0){
        result = mbedtls_ecp_gen_key(
            MBEDTLS_ECP_DP_SECP256K1,                                                                                                                                                                                                                                                                                
            &keyPair,
            mbedtls_ctr_drbg_random,
            &ctr_drbg
        );

    }

    mbedtls_ctr_drbg_free(&ctr_drbg);
    mbedtls_entropy_free(&entropy);

    if(result != 0){
        mbedtls_ecp_keypair_free(&keyPair);
    }

    return result == 0;
}


bool getPublicKey(unsigned char *buffer){
    //to learn how many bytes the function writes to the buffer
    size_t olen = 0;

    int result = mbedtls_ecp_point_write_binary(
        //keyPair.grp and keyPair.Q are members of the mbedtls_ecp_keypair structure
        &keyPair.grp,
        &keyPair.Q,
        MBEDTLS_ECP_PF_COMPRESSED, //33bytes
        &olen,
        buffer,
        33
    );

    return result == 0;

}
