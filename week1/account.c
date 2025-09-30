#include "account.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Simple string hash function (djb2)
static unsigned long hashFunc(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

HashTable *initHashTable(size_t size) {
    HashTable *ht = malloc(sizeof(HashTable));
    if (!ht) return NULL;
    ht->size = size;
    ht->table = calloc(size, sizeof(Account*));
    return ht;
}

void freeHashTable(HashTable *ht) {
    if (!ht) return;
    for (size_t i = 0; i < ht->size; i++) {
        Account *curr = ht->table[i];
        while (curr) {
            Account *tmp = curr;
            curr = curr->next;
            free(tmp);
        }
    }
    free(ht->table);
    free(ht);
}

bool loadAccounts(HashTable *ht, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return false;

    char username[MAX_USERNAME];
    int status;

    while (fscanf(fp, "%63s %d", username, &status) == 2) {
        Account *acc = malloc(sizeof(Account));
        if (!acc) { fclose(fp); return false; }
        strncpy(acc->username, username, MAX_USERNAME);
        acc->username[MAX_USERNAME - 1] = '\0';
        acc->status = status;

        unsigned long idx = hashFunc(username) % ht->size;
        acc->next = ht->table[idx];
        ht->table[idx] = acc;
    }

    fclose(fp);
    return true;
}

Account *findAccount(HashTable *ht, const char *username) {
    unsigned long idx = hashFunc(username) % ht->size;
    Account *curr = ht->table[idx];
    while (curr) {
        if (strcmp(curr->username, username) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

