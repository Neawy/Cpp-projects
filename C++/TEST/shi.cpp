#include <ctime>
#include <cstdlib>
#include <iostream>
#include <unistd.h>

void Terminal1(){
        int i = 1;

    while(1){            
// -0
        if (i == 1){ // runs 1 time
    std::cout << "you opened terminal 01\n";
    std::cout << "if you need help press h \n";
    i = 0;} // end1


    char input = ' ';

    std::cin >> input;

    if(input == 'h'){
        std::cout << "l : list\n" ;



    } else {
        switch(input){
            case 'l':
            std::cout << "list1 2 3.. etc \n";

        }
    }
    }
}


int main(){

while(1){
    char i = ' ';
    std::cout << "T for terminal\n";
    std::cin >> i ;

    switch(i){
        case 'T':
        Terminal1();
    }

}
}