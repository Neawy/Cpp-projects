#include <iostream>
#include <string>
int main(){
    double v,i,r;
    std::string have;
        std::cout <<"What do you have from V, I, R? print : ";
    std::cin >> have;
    if ((have == "vi") || (have =="iv")){
        std::cout << "input v: ";
        std::cin >> v;
        std::cout << "input i: ";
        std::cin >> i;
                v = i * r;

        std::cout << "R = " << r;
    } else if ((have == "rv") || (have =="vr")){
    std::cout << "input r: ";
    std::cin >> r;
    std::cout << "input v: ";
    std::cin >> v;
            v = i * r;

    std::cout << "I = " << i;
    }else if ((have == "ri") || (have =="ir")){
        using std::cout;
        using std::cin;
        cout << "input r: ";
        cin >> r;
        cout << "input i: ";
        cin >> i;
        v = i * r;
        cout << "V = " << v;
    }else {
        std::cout << "nill.";
        return 1;
    }
return 0;
}