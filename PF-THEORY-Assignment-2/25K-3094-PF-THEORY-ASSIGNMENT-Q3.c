#include <stdio.h>

void updateSectorStatus(int grid[5][5]);

void querySectorStatus(int grid[5][5]);

int runSystemDiagnostic(int grid[5][5]);

int main() {
    int grid[5][5] = {{3, 7, 4, 5, 1}, {2, 4, 5, 9, 8}, {1, 7, 0, 3, 2}, {3, 9, 0, 5, 2}, {1, 7, 0, 5, 2}};
    int choice;

    do {
        printf("Would you like to: \n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("Enter -1 to exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(grid);
                printf("Updated Sector Status\n");
                break;
            case 2:
                querySectorStatus(grid);
                printf("Queried Sector Status\n");
                break;
            case 3:
                printf("Systems Overloaded or Need Maintenance: %d\n", runSystemDiagnostic(grid));
                break;
            case -1:
                printf("Exiting...");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != -1);

    return 0;
}

void updateSectorStatus(int grid[5][5]) {
    int row = 0, col = 0;
    printf("Enter row and column numbers: ");

    do {
        scanf("%d%d", &row, &col);
    } while (!(row < 5 && col < 5 && row >= 0 && col >= 0));

    int statusFlag = 0;
    printf("Which status flag do you want to update?\n");
    printf("1. Power Status\n");
    printf("2. Overload Warning\n");
    printf("3. Maintenance Required\n");
    do {
        scanf("%d", &statusFlag);
        if (statusFlag < 1 || statusFlag > 3) {
            printf("Invalid status flag entered, please enter again: \n");
        }
    } while ((statusFlag < 1 || statusFlag > 3));

    int setOrClear = 0;
    printf("Do you want to set (1) or clear (0)?\n");
    do {
        scanf("%d", &setOrClear);
        if (setOrClear != 0 && setOrClear != 1) {
            printf("Value can only be 0 or 1:\n");
        }
    } while (setOrClear != 0 && setOrClear != 1);
    grid[row][col] = setOrClear ? grid[row][col] | statusFlag : grid[row][col] & ~statusFlag;
}

void querySectorStatus(int grid[5][5]) {
    int row = 0, col = 0;
    printf("Enter row and column numbers: ");

    do {
        scanf("%d%d", &row, &col);
    } while (!(row < 5 && col < 5 && row >= 0 && col >= 0));

    printf("Grid coordinate %d, %d's report: \n", row, col);
    grid[row][col] & 1 ? printf("Power Status: On\n") : printf("Power Status: Off\n");
    grid[row][col] & 2 ? printf("Overload Warning: Overloaded\n") : printf("Overload Warning: Normal\n");
    grid[row][col] & 4 ? printf("Maintenance Required: Yes\n") : printf("Maintenance Required: No\n");
}

int runSystemDiagnostic(int grid[5][5]) {
    int total = 0;
    int i,j;
    for ( i = 0; i < 5; i++) {
        for ( j = 0; j < 5; j++) {
            if ((grid[i][j] & 2) || (grid[i][j] & 4)) {
                total++;
            }
        }
    }
    return total;
}
