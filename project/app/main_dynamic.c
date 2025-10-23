#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

typedef double (*binop_t)(double, double);

int main(int argc, char** argv){
    if(argc < 3){
        fprintf(stderr, "Usage: %s <a> <b>\n", argv[0]);
        return 1;
    }
    double a = atof(argv[1]), b = atof(argv[2]);

    // lib/libcalc.so 를 런타임 로딩
    void* h = dlopen("./lib/libcalc.so", RTLD_LAZY);
    if(!h){ fprintf(stderr, "dlopen error: %s\n", dlerror()); return 2; }

    binop_t add = (binop_t)dlsym(h, "add");
    binop_t sub = (binop_t)dlsym(h, "subtract");
    binop_t mul = (binop_t)dlsym(h, "multiply");
    binop_t divf = (binop_t)dlsym(h, "divide");

    const char* err = dlerror();
    if(err){ fprintf(stderr, "dlsym error: %s\n", err); dlclose(h); return 3; }

    printf("a=%.6g, b=%.6g\n", a, b);
    printf("add       : %.6g\n", add(a,b));
    printf("subtract  : %.6g\n", sub(a,b));
    printf("multiply  : %.6g\n", mul(a,b));
    if(b==0) printf("divide    : (division by zero)\n");
    else     printf("divide    : %.6g\n", divf(a,b));

    dlclose(h);
    return 0;
}