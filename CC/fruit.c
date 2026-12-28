#include <stdio.h>
#include <string.h>

int main(){

    char fruit[][10] = {"Apple", "Banana", "Coconut", "Kitten"};

    int size = sizeof(fruit) / sizeof(fruit[0]);
    for(int i = 0; i < size; i++){
            printf("%s\n", fruit[i]);
    }
    printf("Size: %d", sizeof(fruit) / 10);

    return 0;
}