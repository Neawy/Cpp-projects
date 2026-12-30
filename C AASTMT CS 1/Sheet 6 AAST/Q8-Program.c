/*
Q8:

8. Write a program that produces the following output for the given input.

Input  Output
0       1
1       2
2       4
3       8
4       16
5       32
6       64


*/
#include <stdio.h>
#include <math.h>

int main(){

    int n = 0, ans = 0;
    printf("n: ");
    scanf("%d", &n);

    ans = pow(2, n) ;

    printf("2 ^(%d): %d \n",n, ans );

    return 0;
}
