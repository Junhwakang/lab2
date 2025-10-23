#include <stdlib.h>
int main(){
    void* p = malloc(1024); // free 생략 -> 누수
    return 0;
}
