// 2026-12-23
// generate random numbers by time , like : 10 , 20, 33, 50, 67, 89, 100, 9, 20.

#include <iostream>
#include <cstdlib>
#include <ctime>

int main(){
    srand(time(0));
    int luck = rand() % 100 +1;

    std::cout << luck;
}