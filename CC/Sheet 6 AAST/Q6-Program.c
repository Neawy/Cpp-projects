/*
Q6: 

Write a program that displays all numbers divisible by 3 in the range 1 – 100
*/
#include <stdio.h>

int main(){
    int x = 3;
    int y = 100;
    int A = 1;
while (A < y){
  
    if ((A % x) == 0){
        printf("Success: %d\n" ,A);
    }
    A += 1;
}


    return 0;
}
