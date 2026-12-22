#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "expenses.txt"

typedef struct {
    int id;
    char date[20];
    char category[30];
    char description[100];
    double amount;
} Expense;

Expense expenses[MAX];
int count = 0;

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void readString(char *str, int size) {
    if (fgets(str, size, stdin) != NULL) {
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        } else {
            clearInput();
        }
    } else {
        str[0] = '\0';
    }
}

void saveExpenses(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d\n%s\n%s\n%s\n%.2f\n",
                expenses[i].id,
                expenses[i].date,
                expenses[i].category,
                expenses[i].description,
                expenses[i].amount);
    }
    fclose(fp);
}

void loadExpenses(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        return;
    }
    char line[150];
    while (count < MAX && fgets(line, sizeof(line), fp)) {
        Expense e;
        e.id = atoi(line);
        if (!fgets(e.date, sizeof(e.date), fp)) break;
        if (!fgets(e.category, sizeof(e.category), fp)) break;
        if (!fgets(e.description, sizeof(e.description), fp)) break;
        if (!fgets(line, sizeof(line), fp)) break;

        e.date[strcspn(e.date, "\r\n")] = '\0';
        e.category[strcspn(e.category, "\r\n")] = '\0';
        e.description[strcspn(e.description, "\r\n")] = '\0';
        e.amount = atof(line);

        expenses[count++] = e;
    }
    fclose(fp);
}

void addExpense(void) {
    if (count >= MAX) {
        printf("Expense storage is full.\n");
        return;
    }
    Expense e;
    e.id = 1;
    for (int i = 0; i < count; i++) {
        if (expenses[i].id >= e.id) {
            e.id = expenses[i].id + 1;
        }
    }

    printf("Enter date (DD-MM-YYYY): ");
    readString(e.date, sizeof(e.date));

    printf("Enter category: ");
    readString(e.category, sizeof(e.category));

    printf("Enter description: ");
    readString(e.description, sizeof(e.description));

    printf("Enter amount: ");
    if (scanf("%lf", &e.amount) != 1) {
        clearInput();
        printf("Invalid amount.\n");
        return;
    }
    clearInput();

    if (!(e.amount > 0)) {
        printf("Amount must be positive.\n");
        return;
    }

    expenses[count++] = e;
    saveExpenses();
    printf("Expense added successfully.\n");
}

void displayExpense(Expense e) {
    printf("\nID          : %d\n", e.id);
    printf("Date        : %s\n", e.date);
    printf("Category    : %s\n", e.category);
    printf("Description : %s\n", e.description);
    printf("Amount      : %.2f\n", e.amount);
}

void viewExpenses(void) {
    if (count == 0) {
        printf("No expenses found.\n");
        return;
    }
    printf("\n--- Expense Records ---\n");
    for (int i = 0; i < count; i++) {
        displayExpense(expenses[i]);
    }
}

void totalExpenses(void) {
    double total = 0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    printf("\nTotal expenses: %.2f\n", total);
}

void searchCategory(void) {
    char category[30];
    int found = 0;
    printf("Enter category to search: ");
    readString(category, sizeof(category));

    for (int i = 0; i < count; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            displayExpense(expenses[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Category not found.\n");
    }
}

void deleteExpense(void) {
    int id;
    printf("Enter expense ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID.\n");
        return;
    }
    clearInput();

    for (int i = 0; i < count; i++) {
        if (expenses[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                expenses[j] = expenses[j + 1];
            }
            count--;
            saveExpenses();
            printf("Expense deleted successfully.\n");
            return;
        }
    }
    printf("Expense ID not found.\n");
}

void showMenu(void) {
    printf("\n============================\n");
    printf("      EXPENSE TRACKER       \n");
    printf("============================\n");
    printf("1. Add Expense\n");
    printf("2. View Expenses\n");
    printf("3. Total Expenses\n");
    printf("4. Search by Category\n");
    printf("5. Delete Expense\n");
    printf("6. Exit\n");
    printf("============================\n");
    printf("Enter your choice: ");
}

int main(void) {
    int choice;
    loadExpenses();

    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) break;
            clearInput();
            printf("Enter a valid number.\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                totalExpenses();
                break;
            case 4:
                searchCategory();
                break;
            case 5:
                deleteExpense();
                break;
            case 6:
                printf("Thank you!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}