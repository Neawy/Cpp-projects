#include <iostream>

int main(){
    int size = 0; 

    std::cout << "Star size: ";
    std::cin >> size;             //input star size 
    for ( int i = 0; i < size; i++){

        for (int g = 0; g <= i ;g++){
            std::cout << "*";
        }
        std::cout << '\n';
    }
    return 0;
}
