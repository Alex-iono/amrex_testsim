/** \file simple_lib.cpp \brief simple_lib implementation */
#include "simple_lib.h"

/** This function is nicely documented in the header file. But I can add stuff here. */
int add(int a, int b){
    return a + b;
}

int omp_test(void){
    int total = 0;

    #pragma omp parallel
    for (int i=0; i<10; i++) {
        total++;
    }

    return total;
}