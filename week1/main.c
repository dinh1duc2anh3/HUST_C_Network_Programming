#include <stdio.h>
#include <stdlib.h>
#include "account.h"
#include "session.h"
#include "ui.h"

#define ACCOUNT_FILE "account_test.txt"
#define HASH_SIZE 101

int main() {
    HashTable *ht = initHashTable(HASH_SIZE);
    if (!ht || !loadAccounts(ht, ACCOUNT_FILE)) {
        fprintf(stderr, "Failed to load accounts.\n");
        return 1;
    }

    Session session;
    initSession(&session);

    int choice;
    char line[32];

    while (1) {
        displayMenu();
        if (!fgets(line, sizeof(line), stdin)) break;
        if (sscanf(line, "%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n\n");
            continue;
        }

        switch (choice) {
            case 1: login(&session, ht); break;
            case 2:
                if (!isLoggedIn(&session)) {
                    printf("You have not logged in.\n");
                } else {
                    char message[256];
                    printf("Post message: ");
                    safeInput(message, sizeof(message));
                    printf("Successful post\n");
                }
                break;
            case 3: logout(&session); break;
            case 4:
                printf("Exiting program...\n");
                freeHashTable(ht);
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
        printf("\n");
    }

    freeHashTable(ht);
    return 0;
}

