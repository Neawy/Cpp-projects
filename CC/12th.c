// Solving 12th -14th AAST project, +if wrong -1 point "not necessary" 
#include <stdio.h>
#include <stdlib.h>

int main(){
char input;

int point = 0, i = 0;

while (1){
    i += 1;
        int x , y, ans;
    x = rand() %100 + 1;
    y = rand() %100 + 1;
printf("Points: %d\n", point);
printf("Exam %d", i);
printf(" choose:\n (A) Addition \n (S) Subtraction \n (M) Multiplcation \n (D) Division\n (E) Exit the game\n");
printf("input: ");
scanf(" %c", &input);
if(input == 'A'){
    printf("Addition Exam %d, answer this question: \n", i);
    printf("%d + %d = ", x , y);
    scanf("%d", &ans);
    if(ans == (x + y)){
        printf("Right answer! +\n");
        point += 5;
    }else{
        printf("Wrong! \n");
        printf("the right answer:%d\n", (x + y));
        point -= 1;
    }

}else if (input == 'S'){
    printf("Subtracion Exam %d, answer this question: \n", i);
    printf("%d - %d =",x ,y);
    scanf("%d", &ans);
    if(ans == (x - y)){
        printf("Right Answer! -\n ");
        point += 5;
    }else{
        printf("wrong answer! \n");
        point -= 1;
        printf("the Right answer: %d\n", (x - y));
    }
}else if (input == 'M'){
    printf("Multiplcation Exam %d, answer this question: \n", i);
    printf("%d * %d = ", x, y);
    scanf("%d", &ans);
    if(ans == (x * y)){
        printf("Right Answer! \n");
        point += 5;
    }else {
        printf("Wrong Answer! \n");
        point -= 1;
        printf("The right answer: %d\n", (x * y));
    }
}else if (input == 'D'){
    printf("Division Exam %d, answer this question: \n", i);
    printf("%d / %d = ",x , y);
    scanf("%d", &ans);
    if (ans == ( x / y)){
        printf("Right Answer! \n");
        point += 5;
    }else{
        printf("Wrong! \n");
        printf("the right answer: %d\n", (x / y));
        point -= 1;
    }
}else if (input == 'E'){
    printf("your points is %d !\n", point);
    printf("X");
    break;
}
    }
    return 0;
}
