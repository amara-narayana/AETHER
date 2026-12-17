#include "crypto.h"
#include <linux/crypto.h>
#include <linux/scatterlist.h>
#include <linux/slab.h>
#include <linux/random.h>

static struct crypto_skcipher *tfm;

void crypto_init(aes_context_t *ctx, const uint8_t *key, const uint8_t *nonce) {
    memcpy(ctx->key, key, AES_KEY_SIZE);
    memcpy(ctx->nonce, nonce, 12);
    
    // Create cipher handle once during init
    if (!tfm) {
        tfm = crypto_alloc_skcipher("gcm(aes)", 0, 0);
        if (IS_ERR(tfm)) {
            printk(KERN_ERR "[AETHER] Failed to load AES-GCM.\n");
        }
    }
}

int crypto_encrypt(aes_context_t *ctx, uint8_t *data, uint32_t *len) {
    struct scatterlist sg_in, sg_out;
    struct crypto_sync_skcipher_ctx ctx_sync;
    int ret;
    
    // Set key
    crypto_skcipher_setkey(tfm, ctx->key, AES_KEY_SIZE);
    
    // Prepare scatterlists
    sg_init_one(&sg_in, data, *len);
    sg_init_one(&sg_out, data, *len); // Encrypt in-place
    
    // Set IV (Nonce)
    // Note: In real GCM, the nonce needs to be transformed into an IV. 
    // For simplicity, we assume the kernel API handles basic nonce setup 
    // or we use a simplified counter mode if GCM is too complex for this prototype.
    // Here we just set the IV directly for demonstration.
    crypto_skcipher_setiv(tfm, ctx->nonce, 12);
    
    // Perform encryption
    ret = crypto_skcipher_encrypt_sg(tfm, &sg_out, &sg_in, *len);
    
    if (ret == 0) {
        // In a real impl, you'd append the GCM tag here.
        // For now, we assume the data is encrypted and ready to send.
    }
    
    return ret;
}

int crypto_decrypt(aes_context_t *ctx, uint8_t *data, uint32_t *len) {
    struct scatterlist sg_in, sg_out;
    int ret;
    
    crypto_skcipher_setkey(tfm, ctx->key, AES_KEY_SIZE);
    sg_init_one(&sg_in, data, *len);
    sg_init_one(&sg_out, data, *len);
    
    crypto_skcipher_setiv(tfm, ctx->nonce, 12);
    
    ret = crypto_skcipher_decrypt_sg(tfm, &sg_out, &sg_in, *len);
    return ret;
}