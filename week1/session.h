#ifndef SESSION_H
#define SESSION_H

#include <stdbool.h>
#include "account.h"

typedef struct {
    bool isLoggedIn;
    char username[MAX_USERNAME];
} Session;

void initSession(Session *s);
bool login(Session *s, HashTable *ht);
void logout(Session *s);
bool isLoggedIn(const Session *s);

#endif

