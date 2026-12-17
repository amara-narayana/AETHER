#ifndef AETHER_CRYPTO_H
#define AETHER_CRYPTO_H

#include <linux/types.h>

#define AES_BLOCK_SIZE 16
#define AES_KEY_SIZE 32 // 256-bit

typedef struct {
    uint8_t key[AES_KEY_SIZE];
    uint8_t nonce[12]; // GCM nonce size
} aes_context_t;

// Initialize context with key and nonce
void crypto_init(aes_context_t *ctx, const uint8_t *key, const uint8_t *nonce);

// Encrypt data in-place. Returns 0 on success.
int crypto_encrypt(aes_context_t *ctx, uint8_t *data, uint32_t *len);

// Decrypt data in-place. Returns 0 on success.
int crypto_decrypt(aes_context_t *ctx, uint8_t *data, uint32_t *len);

#endif /* AETHER_CRYPTO_H */