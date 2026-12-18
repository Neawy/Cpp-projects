/*
Q9:
"the last question"
9. Write a program that calculates the factorial of a given number n.
(n! = n*(n-1)*(n-2)*...*2*1)

*/
#include <stdio.h>
int main(){
    long long int fact = 1, n = 0;
    printf("Enter N: ");
    
    if(scanf("%lld", &n) != 1){
        printf("Enter a Number \n");
        return 1;

    } else {
        int x = 1;
        while ( n > x ){
            x += 1;
            fact *= x;
        }
        printf("%lld! =  %lld", n, fact);
    }
return 0;
}
