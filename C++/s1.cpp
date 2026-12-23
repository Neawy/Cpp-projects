//2026-12-23
// Switch - case - defualt
#include <iostream>

int main(){
    char input;
        int i = 0;

    for(input ; (input != 'X');){
        if (i == 0) {
            std::cout << "A, B, C, X to Exit\n";
            i++;
        }
    std::cout << "input : ";
    std::cin >> input; 
    switch(input){
        case 'A':
        std::cout << "A\n";
        break;
        case 'B':
        std::cout << "B\n";
        break;
        case 'C':
        std::cout << "C\n";
        break;
           case 'X' :
        std::cout << "bye\n";
        break;
        default:
     
        std::cout << "Enter (A, B, C)\n";
        break;
           }       }
}