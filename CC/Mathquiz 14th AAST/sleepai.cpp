//  2026-12-24
#include <iostream> //main
#include <ctime> // rand(time(0))
#include <cstdlib> // rand
#include <unistd.h> //sleep()
#include <limits> // Needed to clear invalid input

int main(){
    srand(time(0));
    long long int ans = 0;
    long long int t = 0;
    char ch = ' ';
    int point = 0;
    int i = 0;

    for(; ch != 'E';){  
         int x = rand() % 100 + 1;
         int y = rand() % 100 + 1;
    
        std::cout << "(A) Addition" << '\n';
        std::cout << "(S) Subtraction" << '\n';
        std::cout << "(M) Multiplication" << '\n';
        std::cout << "(D) Division" << '\n';
        std::cout << "E: Exit the game\n\n";

        std::cout << "Input: ";
        std::cin >> ch;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clears extra characters
        std::cout << '\n';

        if(ch == 'A' || ch == 'S' || ch == 'M' || ch == 'D'){
            i++;
            std::cout << "Question " << i << '\n';
        }

        switch(ch){
            case 'A':

                t = x + y;
                std::cout << x << " + " << y << " = ";
                break;

            case 'S':

                t = x - y;
                std::cout << x << " - " << y << " = ";
                break;

            case 'M':
                t = x * y;
                std::cout << x << " * " << y << " = ";
                break;
            case 'D':
                t = x / y;
                std::cout << x << " / " << y << " = ";
                break;
            case 'E':
                std::cout << "your total point is: " << point << '\n';
                return 0;
            default:
                std::cout << "choose wisely.. \n\n";
                sleep(2);
                continue; // Jumps back to the menu instead of asking for 'ans'
        }

        // Safely reads 'ans' and catches letters or huge numbers
        while (!(std::cin >> ans)) {
            std::cout << "Invalid or too large! Enter a valid number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << '\n';
        if (ans == t){
            std::cout << "Correct answer!\n";
            sleep(1);
            std::cout << "+5 Points!\n";
            sleep(1);
            point += 5;
        } else {
            std::cout << "Wrong..\n";
            sleep(1);
            std::cout << "The Correct Answer: " << t << '\n';
            sleep(1);
        }
        std::cout << "---------------------------------------------------------------------------------------------------------------------\n\n";
    }
}
