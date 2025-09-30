#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ACCOUNT_FILE "account_test.txt"
#define MAX_USERNAME 64
#define MAX_MESSAGE 256

typedef struct {
    bool isLoggedIn;
    char username[MAX_USERNAME];
} Session;

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void safeInput(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0'; // b? newline
    } else {
        buffer[0] = '\0'; // n?u l?i
    }
}

void displayMenu() {
    printf("==== User Account Management ====\n");
    printf("1. Log in\n");
    printf("2. Post message\n");
    printf("3. Logout\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

void logIn(Session *session) {
    char inputUser[MAX_USERNAME];
    printf("Username: ");
    safeInput(inputUser, sizeof(inputUser));

    if (session->isLoggedIn) {
        printf("You are already logged in as %s\n", session->username);
        return;
    }

    FILE *fp = fopen(ACCOUNT_FILE, "r");
    if (!fp) {
        perror("Error opening account file");
        return;
    }

    char username[MAX_USERNAME];
    int status;
    bool found = false;

    while (fscanf(fp, "%63s %d", username, &status) == 2) {
        if (strcmp(username, inputUser) == 0) {
            found = true;
            if (status == 0) {
                printf("Account is banned\n");
            } else if (status == 1) {
                session->isLoggedIn = true;
                strncpy(session->username, username, sizeof(session->username) - 1);
                session->username[sizeof(session->username) - 1] = '\0';
                printf("Hello %s\n", session->username);
            }
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf("Account does not exist\n");
    }
}

void postMessage(const Session *session) {
    if (!session->isLoggedIn) {
        printf("You have not logged in.\n");
        return;
    }

    char message[MAX_MESSAGE];
    printf("Post message: ");
    safeInput(message, sizeof(message));
    printf("Successful post\n");
}

void logout(Session *session) {
    if (!session->isLoggedIn) {
        printf("You have not logged in.\n");
        return;
    }

    session->isLoggedIn = false;
    session->username[0] = '\0';
    printf("Successful log out\n");
}

int main() {
    Session session = {false, ""};
    int choice;
    char line[32];

    while (1) {
        displayMenu();

        if (!fgets(line, sizeof(line), stdin)) {
            break; // EOF
        }
        if (sscanf(line, "%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n\n");
            continue;
        }

        switch (choice) {
            case 1:
                logIn(&session);
                break;
            case 2:
                postMessage(&session);
                break;
            case 3:
                logout(&session);
                break;
            case 4:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }

        printf("\n");
    }

    return 0;
}
