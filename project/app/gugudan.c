#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv){
    int from = 2, to = 9;
    if(argc >= 2) from = atoi(argv[1]);
    if(argc >= 3) to   = atoi(argv[2]);
    for(int i=from;i<=to;i++){
        for(int j=1;j<=9;j++){
            printf("%d x %d = %2d%s", i, j, i*j, (j==9) ? "\n" : "  ");
        }
    }
    return 0;
}
