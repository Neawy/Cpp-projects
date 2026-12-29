
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main(void) {

    const char asmd[][10] = {"A", "S", "M", "D"};

    int q = 0;
    int die = 0;

    srand(time(0));

    while(1) {

        printf("\n(A): Addition\n");
        printf("(S): Subtraction\n");
        printf("(M): Multiplication\n");
        printf("(D): Division\n");
        printf("(E): Exit\n");

        char aah[100];

        printf("Enter a choice: ");

        if(!fgets(aah, sizeof(aah), stdin))
            break;

        char apple = toupper((unsigned char)aah[0]);

        if(apple == 'E')
            break;

        int key = 0;

        for(int i = 0; i < 4; i++) {
            if(apple == asmd[i][0]) {
                key = 1;
                break;
            }
        }

        if(!key) {
            printf("Wrong input..\n");
            continue;
        }

        int gogo = rand() % 100 + 1;
        int gaga = rand() % 100 + 1;
        int nothell = 0;
        int hell = 0;

        q++;

        printf("\nQ%d\n", q);

        switch(apple) {

            case 'A':
                nothell = gogo + gaga;
                printf("%d + %d = ", gogo, gaga);
                break;

            case 'S':
                nothell = gogo - gaga;
                printf("%d - %d = ", gogo, gaga);
                break;

            case 'M':
                nothell = gogo * gaga;
                printf("%d * %d = ", gogo, gaga);
                break;

            case 'D':
                gaga = rand() % 10 + 1;
                gogo = gaga * (rand() % 10 + 1);
                nothell = gogo / gaga;
                printf("%d / %d = ", gogo, gaga);
                break;
        }

        char answer[100];

        if(!fgets(answer, sizeof(answer), stdin))
            break;

        if(sscanf(answer, "%d", &hell) != 1) {
            printf("Just numbers!\n");
            continue;
        }

        if(hell == nothell) {
            die += 5;
            printf("Correct! (+5 points)\n");
        }
        else {
            printf("Wrong! Correct answer: %d\n", nothell);
        }

        printf("Score: %d\n", die);
    }

    printf("\nFinal score: %d\n", die);

    return 0;
}
