#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/transaction.h"
#include "../include/account.h"

#define TX_FILE "data/transactions.dat"
#define TYPE_LEN 16
// ------------------------------------------------------------
// Generate next transaction ID
// ------------------------------------------------------------
static int next_tx_id() {
    FILE *fp = fopen(TX_FILE, "rb");
    if (!fp) return 10001;

    Transaction t;
    int max = 10000;

    while (fread(&t, sizeof(Transaction), 1, fp) == 1) {
        if (t.txId > max)
            max = t.txId;
    }

    fclose(fp);
    return max + 1;
}

// ------------------------------------------------------------
// Get timestamp string
// ------------------------------------------------------------
static void now_str(char *buf, size_t n) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buf, n, "%Y-%m-%d %H:%M:%S", tm);
}

// ------------------------------------------------------------
// Record a transaction in transactions.dat
// ------------------------------------------------------------
int record_transaction(int accountNumber, const char *type, float amount, int targetAccount) {
    Transaction t;
    memset(&t, 0, sizeof(t));

    t.txId = next_tx_id();
    t.accountNumber = accountNumber;
    strncpy(t.type, type, TYPE_LEN - 1);
    t.amount = amount;
    t.targetAccount = targetAccount;
    now_str(t.timestamp, sizeof(t.timestamp));

    FILE *fp = fopen(TX_FILE, "ab");
    if (!fp) return -1;

    fwrite(&t, sizeof(Transaction), 1, fp);
    fclose(fp);

    return 0;
}

// ------------------------------------------------------------
// Print all transactions for an account
// ------------------------------------------------------------
void print_transactions_for_account(int accountNumber) {
    FILE *fp = fopen(TX_FILE, "rb");
    if (!fp) {
        printf("No transactions yet.\n");
        return;
    }

    Transaction t;

    printf("\n%-6s %-12s %-10s %-10s %-20s\n",
        "TxID", "Type", "Amount", "Target", "Time");
    printf("--------------------------------------------------------------------\n");

    while (fread(&t, sizeof(Transaction), 1, fp) == 1) {
        if (t.accountNumber == accountNumber || t.targetAccount == accountNumber) {
            printf("%-6d %-12s %-10.2f %-10d %-20s\n",
                t.txId, t.type, t.amount, t.targetAccount, t.timestamp);
        }
    }

    fclose(fp);
}

// ------------------------------------------------------------
// Deposit money
// ------------------------------------------------------------
int deposit_to_account(int accountNumber, float amount) {
    Account a = load_account(accountNumber);
    if (a.accountNumber == 0) return -1;

    a.balance += amount;
    update_account(&a);

    record_transaction(accountNumber, "DEPOSIT", amount, 0);
    return 0;
}

// ------------------------------------------------------------
// Withdraw money
// ------------------------------------------------------------
int withdraw_from_account(int accountNumber, float amount) {
    Account a = load_account(accountNumber);
    if (a.accountNumber == 0) return -1;
    if (a.balance < amount) return -2;

    a.balance -= amount;
    update_account(&a);

    record_transaction(accountNumber, "WITHDRAW", amount, 0);
    return 0;
}

// ------------------------------------------------------------
// Transfer money
// ------------------------------------------------------------
int transfer_between_accounts(int fromAcc, int toAcc, float amount) {
    Account a = load_account(fromAcc);
    Account b = load_account(toAcc);

    if (a.accountNumber == 0 || b.accountNumber == 0)
        return -1;

    if (a.balance < amount)
        return -2;

    a.balance -= amount;
    b.balance += amount;

    update_account(&a);
    update_account(&b);

    record_transaction(fromAcc, "TRANSFER_OUT", amount, toAcc);
    record_transaction(toAcc, "TRANSFER_IN", amount, fromAcc);

    return 0;
}
