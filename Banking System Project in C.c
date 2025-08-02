#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store account details
struct Account {
    int accNo;
    char name[100];
    float balance;
};

// Global array of accounts
struct Account acc[100];
int i, count = 0;

// File to store accounts permanently
FILE *fp;


// Function to load data from file
void loadData() {
    fp = fopen("accounts.txt", "r");
    if (fp == NULL) return;

    while (fscanf(fp, "%d %s %f", &acc[count].accNo, acc[count].name, &acc[count].balance) != EOF) {
        count++;
    }
    fclose(fp);
}

// Function to save data to file
void saveData() {
    fp = fopen("accounts.txt", "w");
    for ( i = 0; i < count; i++) {
        fprintf(fp, "%d %s %.2f\n", acc[i].accNo, acc[i].name, acc[i].balance);
    }
    fclose(fp);
}

// Create new account
void createAccount() {
    printf("\n--- Create New Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc[count].accNo);
    printf("Enter Name: ");
    scanf("%s", acc[count].name);
    printf("Enter Initial Balance: ");
    scanf("%f", &acc[count].balance);
    count++;
    saveData();
    printf("Account created successfully!\n");
}

// Display all accounts
void displayAll() {
    printf("\n--- All Accounts ---\n");
    for (i = 0; i < count; i++) {
        printf("Acc No: %d\tName: %s\tBalance: %.2f\n", acc[i].accNo, acc[i].name, acc[i].balance);
    }
}

// Search account by number
void searchAccount() {
    int num, found = 0;
    printf("Enter Account Number to Search: ");
    scanf("%d", &num);
    for ( i = 0; i < count; i++) {
        if (acc[i].accNo == num) {
            printf("Account Found: %s has %.2f balance\n", acc[i].name, acc[i].balance);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Account not found!\n");
    }
}

// Deposit money
void depositMoney() {
    int num;
    float amt;
    printf("Enter Account Number to Deposit: ");
    scanf("%d", &num);
    for (i = 0; i < count; i++) {
        if (acc[i].accNo == num) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amt);
            acc[i].balance += amt;
            printf("Deposit successful! New Balance: %.2f\n", acc[i].balance);
            saveData();
            return;
        }
    }
    printf("Account not found!\n");
}

// Withdraw money
void withdrawMoney() {
    int num;
    float amt;
    printf("Enter Account Number to Withdraw: ");
    scanf("%d", &num);
    for (i = 0; i < count; i++) {
        if (acc[i].accNo == num) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amt);
            if (amt > acc[i].balance) {
                printf("Insufficient balance!\n");
            } else {
                acc[i].balance -= amt;
                printf("Withdrawal successful! New Balance: %.2f\n", acc[i].balance);
                saveData();
            }
            return;
        }
    }
    printf("Account not found!\n");
}

int main() {
    int choice;
    loadData();

    printf("====================================\n");
    printf("   Hello! Thank You for Choosing Us \n");
    printf("====================================\n");

    while (1) {
        printf("\n\n--- Banking Menu ---\n");
        printf("1. Create New Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAll(); break;
            case 3: searchAccount(); break;
            case 4: depositMoney(); break;
            case 5: withdrawMoney(); break;
            case 6: printf("Thank you for banking with us!\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

