#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/account.h"

#define ACCOUNTS_FILE "data/accounts.dat"

// ----------------------------------------------------
// Simple hash (public, not static anymore)
// ----------------------------------------------------
void simple_hash(const char *input, char *output, size_t outlen) {
    unsigned long h = 5381;
    for (size_t i = 0; input[i] != '\0'; i++)
        h = ((h << 5) + h) + (unsigned char)input[i];

    snprintf(output, outlen, "%08lx", h);
}

// ----------------------------------------------------
int generate_account_number() {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) return 1001;

    Account a;
    int max = 1000;

    while (fread(&a, sizeof(Account), 1, fp) == 1) {
        if (a.accountNumber > max)
            max = a.accountNumber;
    }

    fclose(fp);
    return max + 1;
}

// ----------------------------------------------------
int save_account(Account *acc) {
    FILE *fp = fopen(ACCOUNTS_FILE, "r+b");
    if (!fp) {
        fp = fopen(ACCOUNTS_FILE, "wb");
        if (!fp) return -1;
        fwrite(acc, sizeof(Account), 1, fp);
        fclose(fp);
        return 0;
    }

    Account a;
    long pos = 0;

    while (fread(&a, sizeof(Account), 1, fp) == 1) {
        if (a.accountNumber == acc->accountNumber) {
            fseek(fp, pos, SEEK_SET);
            fwrite(acc, sizeof(Account), 1, fp);
            fclose(fp);
            return 0;
        }
        pos += sizeof(Account);
    }

    fseek(fp, 0, SEEK_END);
    fwrite(acc, sizeof(Account), 1, fp);
    fclose(fp);
    return 0;
}

// ----------------------------------------------------
Account load_account(int accountNumber) {
    Account a;
    memset(&a, 0, sizeof(a));

    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) return a;

    while (fread(&a, sizeof(Account), 1, fp) == 1) {
        if (a.accountNumber == accountNumber) {
            fclose(fp);
            return a;
        }
    }

    fclose(fp);
    memset(&a, 0, sizeof(a));
    return a;
}

// ----------------------------------------------------
int create_account(const char *name, const char *password) {
    Account a;
    memset(&a, 0, sizeof(a));

    a.accountNumber = generate_account_number();
    strncpy(a.name, name, NAME_LEN - 1);
    simple_hash(password, a.password, PASS_LEN);
    a.balance = 0.0f;
    a.isAdmin = 0;

    if (save_account(&a) == 0)
        return a.accountNumber;

    return -1;
}

// ----------------------------------------------------
bool delete_account(int accountNumber) {
    FILE *fp = fopen(ACCOUNTS_FILE, "r+b");
    if (!fp) return false;

    Account a;
    long pos = 0;

    while (fread(&a, sizeof(Account), 1, fp) == 1) {
        if (a.accountNumber == accountNumber) {
            a.accountNumber = 0;
            fseek(fp, pos, SEEK_SET);
            fwrite(&a, sizeof(Account), 1, fp);
            fclose(fp);
            return true;
        }
        pos += sizeof(Account);
    }

    fclose(fp);
    return false;
}

// ----------------------------------------------------
int authenticate_user(int accountNumber, const char *password) {
    Account a = load_account(accountNumber);
    if (a.accountNumber == 0) return 0;

    char hashed[PASS_LEN];
    simple_hash(password, hashed, PASS_LEN);

    return (strcmp(hashed, a.password) == 0);
}

// ----------------------------------------------------
int update_account(Account *acc) {
    return save_account(acc);
}

// ----------------------------------------------------
void list_all_accounts() {
    FILE *fp = fopen(ACCOUNTS_FILE, "rb");
    if (!fp) {
        printf("No accounts yet.\n");
        return;
    }

    Account a;
    printf("\n%-8s %-20s %-10s\n", "AccNo", "Name", "Balance");
    printf("----------------------------------------------\n");

    while (fread(&a, sizeof(Account), 1, fp) == 1) {
        if (a.accountNumber != 0)
            printf("%-8d %-20s %.2f\n", a.accountNumber, a.name, a.balance);
    }

    fclose(fp);
}

// ----------------------------------------------------
Account find_account_by_number(int accNo) {
    return load_account(accNo);
}