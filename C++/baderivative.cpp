#include <iostream>
#include <string>

int main(){

    std::string x;
    using std::cout;
    cout << "f(x): ";
    using std::cin;
    cin >> x;
    if (x == "x"){
        cout << "f'(x): 1";
    } else {
        double number = std::stod(x);
        if(number > 0 || number < 0 || number == 0){
            cout << "f'(x): 0";
        }
    }
    return 0;
}
