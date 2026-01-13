#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdbool.h>
#include <stddef.h>

#define NAME_LEN 64
#define PASS_LEN 32

typedef struct {
    int accountNumber;   // 0 => deleted/unused
    char name[NAME_LEN];
    char password[PASS_LEN];  // hashed password
    float balance;
    int isAdmin; // 1 if admin
} Account;

// account APIs
int generate_account_number();
int create_account(const char *name, const char *password);
Account load_account(int accountNumber);
int save_account(Account *acc);
bool delete_account(int accountNumber);
int authenticate_user(int accountNumber, const char *password);
int update_account(Account *acc);
void list_all_accounts();
Account find_account_by_number(int accNo);

// MUST BE DECLARED HERE
void simple_hash(const char *input, char *output, size_t outlen);

#endif
