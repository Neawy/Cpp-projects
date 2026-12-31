#include <stdio.h>

int main(){

    // format specifier
    
    int age = 25;
    float price = 19.99;
    double pi = 3.1415926535;        // %f or %lf to print , %lf to scanf and Lf for long double in both printf and scanf.
    char currency = '$';
    char name[] = "Elias da";
    
    printf("%d\n", age);
    printf("%f\n", price);
    printf("%lf\n", pi);
    printf("%c\n", currency);
    printf("%s\n", name);


    return 0;
}