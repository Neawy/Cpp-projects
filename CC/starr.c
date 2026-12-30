#include <stdio.h>

int main(){
    int c = 5;
    printf("Enter star size: ");
    scanf("%d", &c);
    for(int i = 0; i < c; i++){
        for(int u = 0; u < i; u++){
          printf(" ");

        }

        printf("*\n");
    }

    return 0;
}
