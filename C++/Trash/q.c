#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>


char blah[] = " ";
const char asmd[] = "ASMDE";
int q = 0;
 int aah = 0; // points

int main(void) {
    srand(time(0));


    while(1){
        sleep(1);
        printf("(A): Addition \n");
        printf("(S): Subtraction \n");
        printf("(M): Multiplication \n");
        printf("(D): Division \n");
        printf("(E): Exit \n");

    printf("Enter a choice: ");
    fgets(blah, sizeof(blah), stdin);

    blah[0] = toupper((unsigned char)blah[0]);

//    printf("Upper: %s\n", blah);
//    printf("%s", asmd);

    int root = 0;
    for(int Blah = 0; Blah < 5; Blah++){
        if(blah[0]== asmd[Blah]){
            q++;
//            printf("sin");
            root = 1;
            break;
        } else {
//            printf("Wrong input\n");
        }
    } // --- for

     if (root){
        int gogo = rand() % 100 + 1;
        int gaga = rand() % 100 + 1;
        int bad = 0; //correct
        int vodka = 0; // answer
        printf("Q%d\n", q);
        switch(blah[0]){
            case 'A':
               bad = gogo + gaga;
               printf("%d + %d = ", gogo, gaga);
               break;
            
            case 'S':
            bad = gogo - gaga;
            printf("%d - %d = ", gogo, gaga);
            break;

            case 'M':
            bad = gogo * gaga;
            printf("%d * %d = ", gogo, gaga);
            break;

            case 'D':
            bad = gogo / gaga;
            printf("%d / %d = ", gogo, gaga);
            break;

            case 'E':
            printf("points: %d\n x", aah);
            return 0;
        }
        while(scanf("%d", &vodka) != 1){
            printf("just numbers.\n");
            sleep(1);
        } if(vodka == bad){
                aah += 5;
                printf("Correct! (+5 points)\n");
                sleep(1);
        } else {
            printf("Wrong!.. \n");
            sleep(1);
            printf("The right answer: %d \n", bad);
            sleep(1);
        }

        printf("\n------------------------------------------------\n\n");

     }
     

}}