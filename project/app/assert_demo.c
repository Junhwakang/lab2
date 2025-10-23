#include <stdio.h>
#include "my_assert.h"

int div_int(int a, int b){
    my_assert(b != 0); // 0이면 abort
    return a / b;
}
int main(){
    printf("10/2=%d\n", div_int(10,2));
    printf("10/0=%d\n", div_int(10,0)); // 여기서 실패
    return 0;
}
