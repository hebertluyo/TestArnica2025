#include <stdio.h>
#include <string.h>
#include <openssl/md5.h>
#include <openssl/des.h>
#include <stdlib.h>
#include <time.h>

// Weak pseudo-random key generator
void generate_key(char *key, int len) {
    srand(time(NULL));  // Insecure PRNG
    for (int i = 0; i < len; i++) {
        key[i] = 'A' + (rand() % 26);  // Predictable output
    }
    key[len] = '\0';
}

// Weak encryption using DES and hardcoded key
void weak_encrypt(const unsigned char *plaintext) {
    DES_cblock key = { 's','e','c','r','e','t','1','2' };  // Hardcoded key
    DES_key_schedule schedule;
    DES_set_key_unchecked(&key, &schedule);

    unsigned char ciphertext[8];
    DES_ecb_encrypt((DES_cblock *)plaintext, (DES_cblock *)ciphertext, &schedule, DES_ENCRYPT);
    printf("Encrypted (DES): ");
    for (int i = 0; i < 8; i++) printf("%02x", ciphertext[i]);
    printf("\n");
}

// Weak hash function (MD5)
void weak_hash(const char *data) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    MD5((unsigned char*)data, strlen(data), digest);

    printf("MD5 hash: ");
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++)
        printf("%02x", digest[i]);
    printf("\n");
}

int main() {
    char key[9];
    generate_key(key, 8);
    printf("Generated key: %s\n", key);

    const unsigned char msg[] = "SensitiveData";
    weak_encrypt(msg);
    weak_hash((char*)msg);

    // Static IV example
    unsigned char iv[8] = {0x00}; // Static IV — insecure
    printf("Static IV used: %02x\n", iv[0]);
    return 0;
}
