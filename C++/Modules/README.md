My first module using cpp
to make a module :
main.cpp
hello.cpp
hello.h
in hello.cpp:
void x(){
the code 
}
in hello.h
#pragma once
x();
-----------
main.cpp
#include hello.h
int main(){
x();
}
-------------------------
bash "to run the code" :
g++ main.cpp hello.cpp -o Program 
// that's save your program is a name "Program.exe"
then run it with this bash :
./Program.exe
