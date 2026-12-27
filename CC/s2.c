#include <stdio.h>
#include <string.h>

int main(void){
    char s[] = " ";
    fgets(s, sizeof(s), stdin);
    printf("%s\n", s);

    return 0;

}

// Output: the first character you inputed