#include "crypto.h"
//for calculating Q = d * G
#include <mbedtls/ecp.h>
#include <mbedtls/entropy.h>
//generates random numbers using entropy
#include <mbedtls/ctr_drbg.h>

//for digital signature
#include <mbedtls/ecdsa.h>


static mbedtls_ecp_keypair keyPair;
//stores entropy sources. not random data directly
static mbedtls_entropy_context entropy;
//stores the AES key, counter and reseed counter
static mbedtls_ctr_drbg_context ctr_drbg;

bool initCrypto(){
    mbedtls_entropy_init(&entropy);
    mbedtls_ctr_drbg_init(&ctr_drbg);

    //to change the initial AES key and counter values used by the DRBG
    const char *personalization = "ESP32_WALLET";

    int result = mbedtls_ctr_drbg_seed(
        &ctr_drbg,
        mbedtls_entropy_func,
        &entropy,
        (const unsigned char *)personalization,
        strlen(personalization)

    );

    if(result !=0){
        mbedtls_ctr_drbg_free(&ctr_drbg);
        mbedtls_entropy_free(&entropy);
        return false;
    }

    return true;
}

bool generateKeyPair(){

    mbedtls_ecp_keypair_init(&keyPair);

   
    int result = mbedtls_ecp_gen_key(
        MBEDTLS_ECP_DP_SECP256K1,                                                                                                                                                                                                                                                                                
        &keyPair,
        mbedtls_ctr_drbg_random,
        &ctr_drbg
        );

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


bool signHash(const unsigned char *hash, unsigned char *signature){
    //to store the parts of signature in memory
    mbedtls_mpi r;
    mbedtls_mpi s;

    mbedtls_mpi_init(&r);
    mbedtls_mpi_init(&s);

    int result = mbedtls_ecdsa_sign(
        &keyPair.grp,
        &r,
        &s,
        &keyPair.d,
        hash,
        32,
        mbedtls_ctr_drbg_random,
        &ctr_drbg
    
    );

    if(result !=0){
        mbedtls_mpi_free(&r);
        mbedtls_mpi_free(&s);
        return false;
    }

    result = mbedtls_mpi_write_binary(&r, signature, 32);

    if(result == 0){
        result = mbedtls_mpi_write_binary(&s, signature + 32, 32);    
    }
    

    mbedtls_mpi_free(&r);
    mbedtls_mpi_free(&s);

    return result == 0;

}