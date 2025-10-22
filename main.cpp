/*! \file main.cpp 
    \brief Main source file. 
    
    More details ...
*/
#include <iostream>
#include <Eigen/Dense>
#include <AMReX.H>
#include "src/simple_lib.h"

/*! \brief The main program */
int main(int argc, char* argv[]){

    int a = 5;
    int b = 2;
    amrex::Initialize(argc, argv);

    // using self written static lib
    int res = add(a, b);
    // testing openMP
    res = omp_test();

    // using fetched external lib
    Eigen::MatrixXd mat(2,2);
    mat(0,0) = 1;


    /** classic hello world */ 
    std::cout << "Hello";
    std::cout << "World \n";
    std::cout << res << "\n";
    std::cout << mat << "\n";

    return 0;
}