#include <iostream>

int main(void){

    for(int i = 0; i < 7; i++){
        std::cout << " ";
        for(int star = 0; star < i; star++){
            std::cout << "*";
        }std::cout<<std::endl;
    }
    return 0;
}