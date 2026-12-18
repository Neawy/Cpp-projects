// Q1: 

#include <stdio.h>
int main(){
int n;
int ev = 0;
scanf("%d", &n);
while (ev < n)
{
printf("%d\n", ev);
ev = ev + 2;
}
return 0;
}
//// output : 
/*
0
2
4
6
8
*/
