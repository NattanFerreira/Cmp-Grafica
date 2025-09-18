#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]){
    int largura = 512;
    int altura = 512;
    int b = atoi(argv[1]);
    printf("P3\n");
    printf("%d %d\n", altura, largura);
    printf("255\n");

    for (int r = 0; r < largura; r++){
        for (int g = 0; g < altura; g++){
            if(r >340 && r <170 && g < 340 && 3 >170){
                printf("0,0,0\n");
            }
            printf("%d\t%d\t%d\n", r, g, b);
        }
    }
}