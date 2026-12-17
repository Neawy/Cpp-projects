
#include <stdio.h>
#include <stdlib.h>

int main() {
    char choice;
    int score = 0;
    int question = 0;

    while (1) {
        int x = rand() % 100 + 1;
        int y = rand() % 100 + 1;
        int answer, result = 0;

        printf("\nYour score: %d\n", score);
        printf("Question %d\n", ++question);

        printf("\nChoose an operation:");
        printf("\n(A) Addition");
        printf("\n(S) Subtraction");
        printf("\n(M) Multiplication");
        printf("\n(D) Division");
        printf("\n(E) Exit");

        printf("\nChoice: ");
        scanf(" %c", &choice);

        if (choice == 'E') {
            printf("\nFinal score: %d\n", score);
            break;
        }

        switch (choice) {
            case 'A':
                result = x + y;
                printf("\n%d + %d = ", x, y);
                break;

            case 'S':
                result = x - y;
                printf("\n%d - %d = ", x, y);
                break;

            case 'M':
                result = x * y;
                printf("\n%d * %d = ", x, y);
                break;

            case 'D':
                result = x / y;
                printf("\n%d / %d = ", x, y);
                break;

            default:
                printf("\nInvalid input!\n");
                question--;
                continue;
        }

        scanf("%d", &answer);

        if (answer == result) {
            score = score + 5;
            printf("Correct! +5\n");
        } else {
            printf("Wrong answer!\n");
            printf("The correct answer is: %d\n", result);
        }
    }

    return 0;
}
