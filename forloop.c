#include <stdio.h>
int main(){

    //from 1 to 3 output : 1\n 2\n 3\n "\n : new line"

    for (double x = 1; (x <= 3); (x += 0.5) ){ //int x = 1 : from x = 1 until x = 3 , each loop x++ : x + 1 , if x += 0.5 the output : 1\n 1.5\n ... 3\n.
        printf("%0.1lf\n", x);
    }



    return 0;
}