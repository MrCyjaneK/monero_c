#include "../src/utils.h"
#include "../../../monero_libwallet2_api_c/src/main/cpp/monero_wallet2_api_c.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int monero_test_creation_legacy() {
    printf("monero_test_creation_legacy: ");
    char* dir = u_mktemp();
    char* path = u_cat(dir, "/wallet_1");
    void* wm_ptr = MONERO_WalletManagerFactory_getWalletManager();
    void* wallet_ptr = MONERO_WalletManager_createWallet(wm_ptr, path, "test", "English", 0);
    int status = MONERO_Wallet_status(wallet_ptr);
    if (status != 0) {
        const char* error = MONERO_Wallet_errorString(wallet_ptr);
        printf("wallet creation failed: %s\n", error);
        exit(1);
    }

    // A failed draft still owns a pending transaction. Release it before closing
    // the wallet, without connecting to a daemon or trying to commit anything.
    void* pending = MONERO_Wallet_createTransaction(
        wallet_ptr, "invalid", "", 1, 0, MONERO_Priority_Low, 0, "", ",");
    if (!pending || MONERO_PendingTransaction_status(pending) == MONERO_PendingTransactionStatus_Ok) {
        fprintf(stderr, "expected a failed pending transaction\n");
        exit(1);
    }
    MONERO_Wallet_disposeTransaction(wallet_ptr, pending);
    if (!MONERO_WalletManager_closeWallet(wm_ptr, wallet_ptr, false)) {
        fprintf(stderr, "failed to close wallet after disposing transaction\n");
        exit(1);
    }
    printf("OK\n");
    return 0;
}


int monero_test_creation_polyseed() {
    printf("monero_test_creation_polyseed: ");
    char* dir = u_mktemp();
    char* path = u_cat(dir, "/wallet_1");
    void* wm_ptr = MONERO_WalletManagerFactory_getWalletManager();
    const char* polyseed = MONERO_Wallet_createPolyseed("English");

    void* wallet_ptr = MONERO_WalletManager_createWalletFromPolyseed(
        wm_ptr,
        path,
        "password",
        MONERO_NetworkType_MAINNET,
        polyseed,
        "",
        false,
        0,
        0);
    int status = MONERO_Wallet_status(wallet_ptr);
    if (status != 0) {
        const char* error = MONERO_Wallet_errorString(wallet_ptr);
        printf("wallet creation failed: %s\n", error);
        exit(1);
    }

    // Loading a file that does not exist still returns an unsigned transaction,
    // in the error state. The caller owns it: dispose of it before closing the wallet.
    char* missing = u_cat(dir, "/missing_unsigned_tx");
    void* unsigned_tx = MONERO_Wallet_loadUnsignedTx(wallet_ptr, missing);
    if (!unsigned_tx || MONERO_UnsignedTransaction_status(unsigned_tx) == MONERO_UnsignedTransactionStatus_Ok) {
        fprintf(stderr, "expected a failed unsigned transaction\n");
        exit(1);
    }
    MONERO_UnsignedTransaction_dispose(unsigned_tx);
    MONERO_UnsignedTransaction_dispose(NULL);
    if (!MONERO_WalletManager_closeWallet(wm_ptr, wallet_ptr, false)) {
        fprintf(stderr, "failed to close wallet after disposing unsigned transaction\n");
        exit(1);
    }
    printf("OK\n");
    return 0;
}

int monero_test_creation() {
    monero_test_creation_legacy();
    monero_test_creation_polyseed();
    return 0;
}
