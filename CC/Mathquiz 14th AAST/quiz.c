#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <ctype.h>

// still working on it , it works fine if the inputs are fine..
char c[] = {'A', 'S', 'M', 'D', 'E'};
char input = ' ';

int main(){

    srand(time(0));

    int ct = 0;
    int points = 0;

    while(1){

        printf("(A): Addition \n");
        printf("(S): Subtraction \n");
        printf("(M): Multiplication \n");
        printf("(D): Division \n");
        printf("(E): Exit \n");

        printf("Input: ");

        if(scanf(" %c", &input) == 1){
        input = toupper((unsigned char)input);        
        } else {
            printf("invalid input. \n");
        }

        //printf("\n %c \n", input);

//-----------------------------------------------------------------------------------------------------------------

        int found = 0;

        for(int i = 0; i < 5; i++){
            if(input == c[i]){
                found = 1;
                break;
            }
        }

         int ans = 0;
        double correct = 0;

        if(found){
            
            int x = rand() % 100 + 1;
            int y = rand() % 100 + 1;

            ct++;
            if(input != 'E'){
            printf("Q%d : \n", ct);
            }else{
                ct--;
            }
            switch(input){
                case 'A':
                 printf("%d + %d = ", x, y);
                correct = x + y;
                break;
                
                case 'S':
                printf("%d - %d = ", x, y);
                correct = x - y;
                break;

                case 'M':
                printf("%d * %d = ", x, y);
                correct = x * y;
                break;
                
                case 'D':
                printf("%d / %d = ",x ,y);
                correct = x / y;
                break;

                case 'E':
                printf("\nExited.\ntotal points: %d \n", points);
                printf("sloved %d quizs from %d. \n", (points/5), ct);
                return 0;

            }

     if(scanf("%d", &ans) != 1){
            printf("Error. just numbers.\n");
        } else {
        if (ans == correct){
            printf("Correct answer! ( +5 points) \n ");
            points += 5;
            sleep(1);
        } else {
            printf("wrong.. \n");
            sleep(1);
            printf("the Right answer: %0.2lf\n", correct);
            sleep(1);
        }
        }



        } else{
            printf("please input [A, S, M, D, E]\n ");
            sleep(1);
        }

        printf("\n \n ------------------------------------------------------------------------------------------------------------------------------------------------------\n \n");
   
        
        
        
    }
}
