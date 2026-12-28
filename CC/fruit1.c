#include <stdio.h>
#include <string.h>

int main(){
    char fruits[][10] = {"Apple", "Banana", "Orange"};
    fruits[0][0] = 'M';
    fruits[0][4] = 'H';
    printf("%s\n", fruits[0]);

    return 0;
}