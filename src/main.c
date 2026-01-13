#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/account.h"
#include "../include/admin.h"
#include "../include/transaction.h"

// Create data folder automatically
void ensure_data_dir() {
#ifdef _WIN32
    system("if not exist data mkdir data >nul 2>&1");
#else
    system("mkdir -p data >/dev/null 2>&1");
#endif
}

void user_menu(int accNo) {
    while (1) {
        printf("\n=== USER MENU (Acc %d) ===\n", accNo);
        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer\n");
        printf("5. Transaction History\n");
        printf("6. Logout\n");
        printf("Choose: ");

        int ch;
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (ch == 1) {
            Account a = load_account(accNo);
            printf("Balance: %.2f\n", a.balance);

        } else if (ch == 2) {
            float amt;
            printf("Amount to deposit: ");
            scanf("%f", &amt);
            if (amt <= 0) { printf("Invalid amount\n"); continue; }

            if (deposit_to_account(accNo, amt) == 0)
                printf("Deposited\n");

        } else if (ch == 3) {
            float amt;
            printf("Amount to withdraw: ");
            scanf("%f", &amt);

            int res = withdraw_from_account(accNo, amt);
            if (res == 0) printf("Withdrawn\n");
            else if (res == -2) printf("Insufficient funds\n");
            else printf("Error\n");

        } else if (ch == 4) {
            int to;
            float amt;

            printf("To account: ");
            scanf("%d", &to);
            printf("Amount: ");
            scanf("%f", &amt);

            int res = transfer_between_accounts(accNo, to, amt);
            if (res == 0) printf("Transferred\n");
            else if (res == -2) printf("Insufficient funds\n");
            else printf("Error (check accounts)\n");

        } else if (ch == 5) {
            print_transactions_for_account(accNo);

        } else if (ch == 6) {
            break;
        }
    }
}

int main() {
    ensure_data_dir();
    printf("Banking System - Multi-file\n");

    while (1) {
        printf("\n=== MAIN MENU ===\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Choose: ");

        int ch;
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (ch == 1) {
            char name[NAME_LEN];
            char pass[PASS_LEN];

            printf("Name: ");
            while (getchar() != '\n');
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;

            printf("Password: ");
            fgets(pass, sizeof(pass), stdin);
            pass[strcspn(pass, "\n")] = 0;

            int acc = create_account(name, pass);
            if (acc > 0)
                printf("Account created. Your account number: %d\n", acc);
            else
                printf("Error creating account\n");

        } else if (ch == 2) {
            int accNo;
            char pass[PASS_LEN];

            printf("Account number: ");
            scanf("%d", &accNo);

            printf("Password: ");
            while (getchar() != '\n');
            fgets(pass, sizeof(pass), stdin);
            pass[strcspn(pass, "\n")] = 0;

            if (authenticate_user(accNo, pass)) {
                printf("Login success\n");
                user_menu(accNo);
            } else {
                printf("Login failed\n");
            }

        } else if (ch == 3) {
            char u[32], p[32];

            printf("Admin username: ");
            while (getchar() != '\n');
            fgets(u, sizeof(u), stdin);
            u[strcspn(u, "\n")] = 0;

            printf("Admin password: ");
            fgets(p, sizeof(p), stdin);
            p[strcspn(p, "\n")] = 0;

            if (is_admin_credentials(u, p)) {
                admin_menu();
            } else {
                printf("Admin auth failed\n");
            }

        } else if (ch == 4) {
            printf("Goodbye\n");
            break;
        }
    }

    return 0;
}


//gcc src/main.c src/account.c src/admin.c src/transaction.c -Iinclude -o banking.exe