#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int i = 0;
    int points = 0;
    int correct = 0;
    char rat = ' ';
    int ans = 0;
    
    srand(time(0));

    while (1) {
        int x = rand() % 100 + 1;
        int y = rand() % 100 + 1;

        printf("(A): Addition \n");
        printf("(S): Subtraction \n");
        printf("(M): Multiplication \n");
        printf("(D): Division \n");
        printf("(E): Exit \n");

        printf("input: ");
        scanf(" %c", &rat);
        
        // Clear any extra characters typed after the menu letter
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }

        if (rat == 'A' || rat == 'a' || rat == 'S' || rat == 's' || 
            rat == 'M' || rat == 'm' || rat == 'D' || rat == 'd') {
            i++;
            printf("Q%d\n", i);
        }

        switch (rat) {
            case 'A':
            case 'a':
                correct = x + y;
                printf("%d + %d = ", x, y);
                break;

            case 'S':
            case 's':
                correct = x - y;
                printf("%d - %d = ", x, y);
                break;

            case 'M':
            case 'm':
                correct = x * y;
                printf("%d * %d = ", x, y);
                break;

            case 'D':
            case 'd':
                x = x * y; // Ensures exact whole-number division
                correct = x / y;
                printf("%d / %d = ", x, y);
                break;

            case 'E':
            case 'e':
                printf("points: %d\n", points);
                return 0;

            default:
                printf("choose wisely.. \n");
                sleep(1);
                continue;
        }

        while (scanf("%d", &ans) != 1) {
            printf("Just numbers!\nTry again: ");
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
        
        // Clear any extra text typed after the valid number (e.g., "42abc")
        while ((c = getchar()) != '\n' && c != EOF) { }

        if (correct == ans) {
            points += 5;
            printf("Correct! (+5 points) \n");
        } else {
            printf("incorrect.. \nthe correct answer was %d \n", correct);
        }
        sleep(1);

        printf("\n------------------------------------------------------------------------------------------\n");
    }

    return 0;
}
