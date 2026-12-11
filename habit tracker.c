#include <stdio.h>
#define MAX_HABITS 50

int main(void) {
    char habitName[MAX_HABITS][30];
    int daysDone[MAX_HABITS];
    int lastDayDone[MAX_HABITS];
    int streak[MAX_HABITS];
    int count = 0;
    int choice;
    int sno, idx;
    int day;
    int i;

    do {
        /* Display the menu */
        printf("\n==== HABIT TRACKER ====\n");
        printf("1. Add habit\n");
        printf("2. Mark a habit done for a day\n");
        printf("3. View all habits\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (count == MAX_HABITS) {
                    printf("List is full. Cannot add more habits.\n");
                } else {
                    printf("Enter habit name: ");
                    scanf(" %29[^\n]", habitName[count]);
                    daysDone[count] = 0;
                    lastDayDone[count] = 0;
                    streak[count] = 0;
                    count = count + 1;
                    printf("Habit added. S.No. = %d\n", count);
                }
                break;

            case 2:
                if (count == 0) {
                    printf("No habits added yet.\n");
                } else {
                    printf("Enter S.No. of habit: ");
                    scanf("%d", &sno);
                    if (sno < 1 || sno > count) {
                        printf("Invalid S.No.\n");
                    } else {
                        idx = sno - 1;
                        printf("Enter day number: ");
                        scanf("%d", &day);

                        if (day <= 0) {
                            printf("Please enter a positive day number.\n");
                        } else if (daysDone[idx] > 0 && day == lastDayDone[idx]) {
                            printf("Already marked done on Day %d!\n", day);
                        } else if (daysDone[idx] > 0 && day < lastDayDone[idx]) {
                            printf("Day %d is earlier than last marked Day %d. Not updated.\n",
                                   day, lastDayDone[idx]);
                        } else {
                            if (daysDone[idx] == 0) {
                                streak[idx] = 1;
                            } else if (day == lastDayDone[idx] + 1) {
                                streak[idx] = streak[idx] + 1;
                            } else {
                                /* Gap in days: reset streak */
                                streak[idx] = 1;
                            }

                            daysDone[idx] = daysDone[idx] + 1;
                            lastDayDone[idx] = day;
                            printf("Done! %s - Days: %d | Current Streak: %d\n",
                                   habitName[idx], daysDone[idx], streak[idx]);
                        }
                    }
                }
                break;

            case 3:
                if (count == 0) {
                    printf("No habits added yet.\n");
                } else {
                    printf("%-6s %-22s %-10s %-14s\n",
                           "S.No.", "Habit Name", "Days Done", "Current Streak");
                    printf("--------------------------------------------------------\n");
                    for (i = 0; i < count; i++) {
                        printf("%-6d %-22s %-10d %-14d\n",
                               i + 1, habitName[i], daysDone[i], streak[i]);
                    }
                }
                break;

            case 4:
                printf("Thank you. Exiting...\n");
                break;

            default:
                printf("Invalid choice. Please enter 1 to 4.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}