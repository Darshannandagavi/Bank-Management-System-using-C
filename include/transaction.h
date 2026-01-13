#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <stddef.h>

// STRUCT (if needed)
typedef struct {
    int txId;
    int accountNumber;
    char type[16];
    float amount;
    char timestamp[32];
    int targetAccount;
} Transaction;

// Transaction records
int record_transaction(int accountNumber, const char *type, float amount, int targetAccount);
void print_transactions_for_account(int accountNumber);

// Banking money operations (IMPORTANT!)
int deposit_to_account(int accountNumber, float amount);
int withdraw_from_account(int accountNumber, float amount);
int transfer_between_accounts(int fromAcc, int toAcc, float amount);

#endif
