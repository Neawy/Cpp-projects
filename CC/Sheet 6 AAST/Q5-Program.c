/*
Q5 : 
  Write a program that reads in 10 numbers and then print out their sum, average,
minimum and maximum.
  */
#include <stdio.h>
int main(){
    int n = 0;
    int sum = 0;
    int avg = 0;
    long long int minimum = 999999999999; // more accurate : if i = 1 { n is maxmum and minimum until he puts larger \ smaller so the value change}
    long long int max = -99999999999;
    for(int i = 1; i <= 10; i++){
        printf("Input N%d: ", i);
        scanf("%d", &n);
        sum += n;
        if (max < n){
            max = n;
        }
        if (minimum > n){
            minimum = n;
        }
    }
avg = sum / 10;
    printf("Sum = %d\n", sum);
    printf("Average = %d\n", avg);
    printf("Minimum = %lld\n", minimum);
    printf("Maxmum = %lld\n", max);


    return 0;
}
