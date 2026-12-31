#include <stdio.h>
#include <string.h>


int main(){

    int age = 0;
    float gpa = 0.0f;
    char grade = '\0';
    char name[50] = "";

    printf("What's your age: ");
    scanf("%d", &age);
    printf("Enter you gpa: ");
    scanf("%f", &gpa);
    printf("Enter your grade: ");
    scanf(" %c", &grade);
    getchar();
    printf("Enter your full name: ");
    fgets(name, sizeof(name), stdin);     //input buffer \n

    name[strlen(name) - 1] = '\0'; // name[] = '\0' for example the length is
    //                                       Elias : 5 
    //                                       name[5 - 1] : name[4]
    //                                E : 0 l : 1 s = 4 , name[4] = \0 means the end
    //                                so it will stop in the last character without \n adding a new lin
   
     printf("%s\n", name);
     printf("%d\n", age);
     printf("%.2f\n", gpa);
     printf("%c\n", grade);



    return 0;
}