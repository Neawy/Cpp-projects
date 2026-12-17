
#include <stdio.h>
#include <stdlib.h>

int main() {
    int score = 0;
    int exam = 0;
    char choice;

    while (1) {
        int a = rand() % 100 + 1;
        int b = rand() % 100 + 1;
        int answer, result;

        printf("\nCurrent score: %d\n", score);
        printf("Question number: %d\n", ++exam);

        printf("\n[A] Addition");
        printf("\n[S] Subtraction");
        printf("\n[M] Multiplication");
        printf("\n[D] Division");
        printf("\n[E] Exit");

        printf("\nSelect: ");
        scanf(" %c", &choice);

        switch (choice) {
            case 'A':
                printf("%d + %d = ", a, b);
                result = a + b;
                break;

            case 'S':
                printf("%d - %d = ", a, b);
                result = a - b;
                break;

            case 'M':
                printf("%d * %d = ", a, b);
                result = a * b;
                break;

            case 'D':
                printf("%d / %d = ", a, b);
                result = a / b;
                break;

            case 'E':
                printf("\nYour final score is: %d\n", score);
                return 0;

            default:
                printf("Invalid selection!\n");
                exam--;
                continue;
        }

        scanf("%d", &answer);

        if (answer != result) {
            printf("Not quite. The answer was %d\n", result);
        } else {
            score += 5;
            printf("Excellent! Your score increased by 5.\n");
        }
    }
}
