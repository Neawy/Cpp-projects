// Q3: 
#include <stdio.h>
int main(){
  int sum = 0;
int x;
while(1)
{
scanf("%d", &x);
if(x ==0)
{
break;
}
sum += x;
}
printf("Sum = %d", sum);
return 0;
}
// it will scan from user a number until he puts a 0 for example: 
/*
1
2
2
5
0
Sum = 10
*/
