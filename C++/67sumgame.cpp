#include <iostream>


        char name[50];
        int i = 0;

void welcome(){
    if (i == 0){
    std::cout << "Hello.. who are you?\n";
    std::cin >> name;
    i = 1;
    } else if (i != 0){
        std::cout << "Hello Again "<<  name << "!" <<'\n'; 
    }
}
int blah = 0;
void game(){
    if (blah == 0){
        blah += 1;
    std::cout << "hello "<< name << " to our game!\n";
    std::cout << "the game is simple: I will sum each number you put until you input 67\n";
    }
    int Try = 0;
    int x = 0;
    int sum = 0;
    while(1){
        Try += 1;
        std::cout << "N "<< Try << ": ";
        if (!(std::cin >> x)){
            std::cout << "Error!";
            break;
        }else{
            
            if(x == 67){
            std::cout << "sum = "<<  sum << '\n';

                break;
            }else{
                
                sum += x;
            }
    }
}}

int main(){

    int u =0;
    int loop = 3;
    std::cout << "loop? : ";
    std::cin >> loop;
    for (int i = 0; i < loop; i++){
        u += 1;
        if (u <= 2){
        welcome();
        game();
        }else{
            game();
        }
    }
    return 0;
}