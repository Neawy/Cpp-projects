/*
Q7:

7. Write a program that displays all numbers from 1 to y that are divisible by x,
where x and y are entered by the user:
Example:
if x = 3 and y = 30, the output is 3, 6, 9, 12, 15, 18, 21, 24, 27, 30
*/
#include <stdio.h>

int main(){
    int x = 0;
    int y = 0;
    int A = 0;
    printf("X : ");
    scanf("%d", &x);
    printf("Y : ");
    scanf("%d", &y);

while (A < y){

    if ((A % x) == 0){
      
        printf("Divisible: %d\n" ,A);
    }
    A += 1;
}


    return 0;
}
