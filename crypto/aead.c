#include "aead.h"
#include "../kernel/arch/x86_64/console.h"

/*
 * The authenticated-encryption implementation lives in
 * chacha20poly1305.c. Keep this file for crypto diagnostics only;
 * defining the public AEAD functions here would create duplicate
 * linker symbols and could accidentally select the nonfunctional stubs.
 */
void crypto_selftest_note(void) {
    console_write("[CRYPTO] ChaCha20-Poly1305 implementation linked\n");
}
