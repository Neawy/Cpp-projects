solving 9 problems : 
- showing the output
- source code 

-----------------------------------------------------------------------------------------------------------------------------------------

Programming in C – 3

Loops

1. Trace the following program and show the output when the input n=10:

2. Show the output of the following nested loops:
Course Introduction to Computers (CS111)
Lecturer(s) Dr. Ehab Ahmed, Dr. Shaimaa ElMorsy, Dr. Yasmine Nagy
TA(s) Abdelrahman Samy, Ghada Aslan, Mahmoud ElMorshedy, Nourhan

Dwair, Sara Mohamed, Ziad ElKhazindar

int n;
int ev = 0;
scanf("%d", &n);
while (ev < n)
{
printf("%d\n", ev);
ev = ev + 2;
}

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

3. Show the output of the following loop:

4. Rewrite the following program using a for loop:
int count = 0;
int i = 0;
int n = 10;
int x;
while(i < n)
{
scanf("%d", &x);
if(x == 1)
{
count += 1;
}
i += 1;
}
printf("%d", count);
5. Write a program that reads in 10 numbers and then print out their sum, average,
minimum and maximum.
6. Write a program that displays all numbers divisible by 3 in the range 1 – 100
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

7. Write a program that displays all numbers from 1 to y that are divisible by x,
where x and y are entered by the user:
Example:
if x = 3 and y = 30, the output is 3, 6, 9, 12, 15, 18, 21, 24, 27, 30

8. Write a program that produces the following output for the given input.

Input Output
0 1
1 2
2 4
3 8
4 16
5 32
6 64

9. Write a program that calculates the factorial of a given number n.
(n! = n*(n-1)*(n-2)*...*2*1)
