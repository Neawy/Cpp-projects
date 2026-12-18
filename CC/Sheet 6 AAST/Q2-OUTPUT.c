// Q2 :

#include <stdio.h>
int main(){
  for(int i=0; i<2; i++)
{
printf("Outer %d\n", i);
for(int j=0; j<3; j++)
{
printf("Inner1 %d %d\n", i, j);
}
for(int k=2; k>0; k--)
{
printf("Inner2 %d %d\n", i, k);
}
}
return 0;
}
//output: 
/*
Outer 0
Inner1 0 0
Inner1 0 1
Inner1 0 2
Inner2 0 2
Inner2 0 1
Outer 1
Inner1 1 0
Inner1 1 1
Inner1 1 2
Inner2 1 2
Inner2 1 1
*/
