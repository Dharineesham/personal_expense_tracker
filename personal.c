#include <stdio.h>

struct Expense {
    char category[30];
    float amount;
};

int main() {
    struct Expense e;
    FILE *fp;
    int choice;
    float total;

    while (1) {
        printf("\n===== EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Total Expenses\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fp = fopen("expenses.dat", "ab");

                if (fp == NULL) {
                    printf("File error!\n");
                    break;
                }

                printf("Enter category: ");
                scanf(" %29[^\n]", e.category);

                printf("Enter amount: ");
                scanf("%f", &e.amount);

                if (e.amount <= 0) {
                    printf("Invalid amount!\n");
                    fclose(fp);
                    break;
                }

                fwrite(&e, sizeof(e), 1, fp);
                fclose(fp);

                printf("Expense added successfully!\n");
                break;

            case 2:
                fp = fopen("expenses.dat", "rb");

                if (fp == NULL) {
                    printf("No expenses found!\n");
                    break;
                }

                printf("\n--- Expense History ---\n");

                while (fread(&e, sizeof(e), 1, fp)) {
                    printf("%s : Rs. %.2f\n",
                           e.category, e.amount);
                }

                fclose(fp);
                break;

            case 3:
                fp = fopen("expenses.dat", "rb");
                total = 0;

                if (fp == NULL) {
                    printf("No expenses found!\n");
                    break;
                }

                while (fread(&e, sizeof(e), 1, fp)) {
                    total += e.amount;
                }

                printf("Total Expenses: Rs. %.2f\n", total);
                fclose(fp);
                break;

            case 4:
                printf("Thank you!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
