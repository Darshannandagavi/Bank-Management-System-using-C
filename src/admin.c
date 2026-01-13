#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../include/admin.h"
#include "../include/account.h"
#include "../include/transaction.h"

static const char *ADMIN_USER = "admin";
static const char *ADMIN_PASS = "admin@123";

int is_admin_credentials(const char *user, const char *pass) {
    return (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0);
}

void admin_menu() {
    while (1) {
        printf("\n=== ADMIN MENU ===\n");
        printf("1. View all accounts\n");
        printf("2. Search account by number\n");
        printf("3. Delete account\n");
        printf("4. Edit account details\n");
        printf("5. View transactions for account\n");
        printf("6. Exit admin\n");
        printf("Choose: ");

        int ch;
        if (scanf("%d", &ch) != 1) { while (getchar()!='\n'); continue; }

        if (ch == 1) {

            list_all_accounts();

        } else if (ch == 2) {

            int acc;
            printf("Account number: ");
            scanf("%d", &acc);

            Account a = find_account_by_number(acc);

            if (a.accountNumber == 0)
                printf("Not found\n");
            else
                printf("Acc:%d  Name:%s  Balance:%.2f\n",
                       a.accountNumber, a.name, a.balance);

        } else if (ch == 3) {

            int acc;
            printf("Account number to delete: ");
            scanf("%d", &acc);

            if (delete_account(acc)) printf("Deleted\n");
            else printf("Delete failed\n");

        } else if (ch == 4) {

            int acc;
            printf("Account number to edit: ");
            scanf("%d", &acc);

            Account a = find_account_by_number(acc);

            if (a.accountNumber == 0) {
                printf("Not found\n");

            } else {

                printf("New name (current: %s): ", a.name);
                while (getchar()!='\n');
                fgets(a.name, sizeof(a.name), stdin);
                a.name[strcspn(a.name, "\n")] = 0;

                char p[PASS_LEN];
                printf("New password (leave empty to keep): ");
                fgets(p, sizeof(p), stdin);
                p[strcspn(p, "\n")] = 0;

                // Apply password only if user typed something
                if (strlen(p) > 0) {
                    simple_hash(p, a.password, PASS_LEN);
                }

                update_account(&a);
                printf("Updated\n");
            }

        } else if (ch == 5) {

            int acc;
            printf("Account number: ");
            scanf("%d", &acc);

            print_transactions_for_account(acc);

        } else if (ch == 6) {

            break;
        }
    }
}
