
#include <stdio.h>
#include <stdlib.h>

int main() {
    char input;
    int point = 0, i = 0;

    while (1) {
        int x = rand() % 100 + 1;
        int y = rand() % 100 + 1;
        int ans, correct;

        printf("\nPoints: %d\n", point);
        printf("Exam %d\n", ++i);

        printf("Choose an operation:\n");
        printf("A - Addition\n");
        printf("S - Subtraction\n");
        printf("M - Multiplication\n");
        printf("D - Division\n");
        printf("E - Exit\n");

        printf("Your choice: ");
        scanf(" %c", &input);

        if (input == 'A') {
            correct = x + y;
            printf("%d + %d = ", x, y);

        } else if (input == 'S') {
            correct = x - y;
            printf("%d - %d = ", x, y);

        } else if (input == 'M') {
            correct = x * y;
            printf("%d * %d = ", x, y);

        } else if (input == 'D') {
            correct = x / y;
            printf("%d / %d = ", x, y);

        } else if (input == 'E') {
            break;

        } else {
            printf("Invalid choice!\n");
            i--;
            continue;
        }

        scanf("%d", &ans);

        if (ans == correct) {
            printf("Correct! +5 points\n");
            point += 5;
        } else {
            printf("Incorrect!\n");
            printf("Correct answer: %d\n", correct);
        }
    }

    printf("\nFinal score: %d\n", point);
    return 0;
}
