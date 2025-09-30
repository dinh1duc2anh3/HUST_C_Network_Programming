#include "session.h"
#include <stdio.h>
#include <string.h>
#include "ui.h"

void initSession(Session *s) {
    s->isLoggedIn = false;
    s->username[0] = '\0';
}

bool login(Session *s, HashTable *ht) {
    if (s->isLoggedIn) {
        printf("You are already logged in as %s\n", s->username);
        return false;
    }

    char inputUser[MAX_USERNAME];
    printf("Username: ");
    safeInput(inputUser, sizeof(inputUser));

    Account *acc = findAccount(ht, inputUser);
    if (!acc) {
        printf("Account does not exist\n");
        return false;
    }
    if (acc->status == 0) {
        printf("Account is banned\n");
        return false;
    }

    s->isLoggedIn = true;
    strncpy(s->username, acc->username, MAX_USERNAME - 1);
    s->username[MAX_USERNAME - 1] = '\0';
    printf("Hello %s\n", s->username);
    return true;
}

void logout(Session *s) {
    if (!s->isLoggedIn) {
        printf("You have not logged in.\n");
        return;
    }
    s->isLoggedIn = false;
    s->username[0] = '\0';
    printf("Successful log out\n");
}

bool isLoggedIn(const Session *s) {
    return s->isLoggedIn;
}

