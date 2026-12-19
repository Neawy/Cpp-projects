#include <iostream>
#include <stdlib.h>

float Mhave = rand() % 10000 + 2100;
void Money(){
 
    std::cout << "You have " << Mhave << '\n';
}
void Cost(){
    float costs = 0;
    char like;
    float gram = 0;
    while(1){
    std::cout << "What do you want to buy? \n";
    std::cout << "A - Gold \n B - Cheese \n C - Education\n";
    std::cin >> like; 
   

    if(like == 'A'){
        if(Mhave > 1000){
            std::cout << "how many grams do you want \n 1000 per gram \n";
            std::cin >> gram;
            if ((gram * 1000) < Mhave){
                Mhave -= (gram * 1000);
                std::cout << "Sell success!!\n";
                std::cout << "your Money is now: " << Mhave << '\n';
            }
        }
    } else if(like == 'B'){
        std::cout << "How many pieces? \n 50 per Piece: ";
        std::cin >> gram;
        costs = gram * 50; if (costs < Mhave){
            Mhave -= costs;
            std::cout << "the cocst is : " << costs << '\n';
            std::cout << gram << " pieces have been sold.\n";
            std::cout << "your money is now: " << Mhave << '\n';
        }
        


    }else if (like == 'C'){
        break;
    }
}}

int main(){

    Money();
    Cost();



    return 0;
}