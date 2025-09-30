#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdbool.h>

#define MAX_USERNAME 64

typedef struct Account {
    char username[MAX_USERNAME];
    int status; // 0 = banned, 1 = active
    struct Account *next;
} Account;

typedef struct {
    Account **table;
    size_t size;
} HashTable;

// Initialize hash table
HashTable *initHashTable(size_t size);

// Free hash table
void freeHashTable(HashTable *ht);

// Load accounts from file into hash table
bool loadAccounts(HashTable *ht, const char *filename);

// Find account by username
Account *findAccount(HashTable *ht, const char *username);

#endif

