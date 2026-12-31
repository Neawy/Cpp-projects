#include <stdio.h>
#include <stdbool.h>
// boolen : it's eather true or false
int main() {

    bool isOnline = false;
    bool iStudent = true;
 //   printf("%d", isOnline); // true = 1 , flase = 0;

    if(isOnline){
        printf("You are online\n");
    } else {
        printf("you are offline\n");
    }

if(iStudent){
    printf("you are a student\n");
}else{
    printf("you are not a student\n");
}
    return 0;
}