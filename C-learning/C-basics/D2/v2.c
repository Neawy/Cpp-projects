#include <stdio.h>

int main(){
// continue format specifier

    float price1 = 19.99;
    float price2 = 1.50;
    float price3 = -100.00;

    printf("%+7.2f\n", price1);
    printf("%+7.1f\n", price2);
    printf("%+7.1f\n", price3);


    return 0;
}