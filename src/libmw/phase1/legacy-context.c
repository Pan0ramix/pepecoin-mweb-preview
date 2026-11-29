/* Test-only: this TU sees only D21's original, unprefixed libsecp API. */
#include <secp256k1.h>
int legacy_context_smoke(void) {
    unsigned char key[32]={0}, msg[32]={0}; key[31]=1;
    secp256k1_context* ctx=secp256k1_context_create(SECP256K1_CONTEXT_SIGN|SECP256K1_CONTEXT_VERIFY);
    secp256k1_pubkey pub;
    secp256k1_ecdsa_signature sig;
    int ok=secp256k1_ec_pubkey_create(ctx,&pub,key) && secp256k1_ecdsa_sign(ctx,&sig,msg,key,0,0) && secp256k1_ecdsa_verify(ctx,&sig,msg,&pub);
    secp256k1_context_destroy(ctx); return ok;
}
