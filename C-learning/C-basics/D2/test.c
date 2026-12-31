#include <stdio.h>
#include <string.h>


int main(){
    char name[30] = "";
    printf("Enter you full name: ");

    fgets(name, sizeof(name), stdin);
//    name[strlen(name) - 1] = '\0';
    name[1] = '\0' ;
    printf("%s\n", name);

    switch(name[0]){
        case 'A':
        printf("right");
    }
    return 0;
}