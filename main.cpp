#include "source/simple_lib.h"
#include <iostream>

int main(int argc, char* argv[]){
    int a = 5;
    int b = 2;

    int res = add(a, b);

    // classic hello world
    std::cout << "Hello";
    std::cout << "World \n";
    std::cout << res;

    return 0;
}