#include <stdio.h>
#include <string.h>

int main(void){
    char s[] = "ABC123";
    char num[] = "123";
    
    int dif = strcspn(s, num);
    printf("%d\n", dif);

    char *code = s + dif;
    printf("%s\n", code);
}

// Output: 3
// 123