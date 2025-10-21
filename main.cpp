#include <iostream>
#include <Eigen/Dense>
#include "src/simple_lib.h"

/**
This is a doxygen comment block!
*/
int main(int argc, char* argv[]){
    int a = 5;
    int b = 2;

    // using self written static lib
    int res = add(a, b); /**< detailed member documentation */

    // using fetched external lib
    Eigen::MatrixXd mat(2,2);
    mat(0,0) = 1;


    // classic hello world
    std::cout << "Hello";
    std::cout << "World \n";
    std::cout << res << "\n";
    std::cout << mat << "\n";

    return 0;
}