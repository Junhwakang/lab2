#include <stdio.h>
#include <stdlib.h>
#include "calc.h"

int main(int argc, char** argv){
    if(argc < 3){
        fprintf(stderr, "Usage: %s <a> <b>\n", argv[0]);
        return 1;
    }
    double a = atof(argv[1]), b = atof(argv[2]);
    printf("a=%.6g, b=%.6g\n", a, b);
    printf("add       : %.6g\n", add(a,b));
    printf("subtract  : %.6g\n", subtract(a,b));
    printf("multiply  : %.6g\n", multiply(a,b));
    if(b==0) printf("divide    : (division by zero)\n");
    else     printf("divide    : %.6g\n", divide(a,b));
    return 0;
}