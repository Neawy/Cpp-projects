#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <ctype.h>

int main() {
    int score = 0;
    char choice[100];
    srand(time(0));
    int shi = 0;

    while(1) {
        int gogo = rand() % 100 + 1;
        int gaga = rand() % 100 + 1;
        
        int answer = 0;
        int result = 0;
        shi++;
        printf("\n[A] Addition");
        printf("\n[S] Subtraction");
        printf("\n[M] Multiplication");
        printf("\n[D] Division");
        printf("\n[E] Exit");

        printf("\nSelect: ");
        scanf(" %s", &choice);
        char die;
        die = toupper((unsigned char)choice[0]);
        printf("die: %c\n", die);

        if (die != 'E'){
        printf("\n[Q%d]\n", shi);
        }
        switch (die) {
            case 'A':
                printf("%d + %d = ", gogo, gaga);
                result = gogo + gaga;
                break;

            case 'S':
                printf("%d - %d = ", gogo, gaga);
                result = gogo - gaga;
                break;

            case 'M':
                printf("%d * %d = ", gogo, gaga);
                result = gogo * gaga;
                break;

            case 'D':
            gaga = rand() % 10 + 1;
            gogo = (rand() % 10 + 1) * (gaga);
                printf("%d / %d = ", gogo, gaga);
                result = gogo / gaga;
                break;

            case 'E':
                printf("\nYour final score is: %d\n", score);
                printf("you solved %d quizzes from %d.\n", (score/5), shi -1 );
                return 0;

            default:
                shi--;
                printf("Invalid selection!\n");
                sleep(1);
                continue;
                
        }

        scanf("%d", &answer);

        if (answer != result) {
            printf("Wrong Answer\n");
            sleep(1);
            printf("The right answer: %d\n", result);
            sleep(1);
        } else {
            score += 5;
            printf("Excellent!\nYour score increased by 5.\n");
            sleep(1);
        }
        printf("\n\n ------------------------------------------------------------------------------------ \n");
    }
}
