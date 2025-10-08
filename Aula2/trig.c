#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define height 600
#define width 800
#define MAX_COLOR 255
#define PI 3.14159265

typedef struct Ponto
{
    int x;
    int y;
} ponto;

typedef struct Pixel
{
    unsigned int r;
    unsigned int g;
    unsigned int b;
} pixel, cor;

pixel imagem[height][width];
cor azulClaro = {173, 216, 230};
cor preto = {0, 0, 0};
cor vermelho = {255, 0, 0};

void limparTela(cor);
void salvarImagem(char *);
void criarPixel(int, int, cor);
void criarLinha(ponto, ponto, cor);
void criarRetangulo(ponto, ponto, cor);
void criarTriangulo(ponto, ponto, ponto, cor);
float converterGraus(float);

int main()
{
    limparTela(azulClaro);
    float alpha = converterGraus(30);
    float beta = converterGraus(60);
    ponto p1 = {150, 100};
    ponto p2 = {650, 500};
    ponto pA = p1;
    ponto pB = {p2.x, 500*tan(alpha) + 100};
    ponto pC = {150 + tan(alpha + beta)/400, 500};
    criarRetangulo(p1, p2, vermelho);
    criarTriangulo(pA, pB, pC, vermelho);
    // criarTriangulo((ponto){150, 100}, (ponto){650, 500}, (ponto){150, 500}, vermelho);
    salvarImagem("img.ppm");
}

float converterGraus(float graus){
    return graus/PI;
}

void criarTriangulo(ponto p1, ponto p2, ponto p3, cor c){
    criarLinha(p1, p2, c);
    criarLinha(p2, p3, c);
    criarLinha(p3, p1, c);
}

void criarRetangulo(ponto p1, ponto p2, cor c){
    ponto pa = {p2.x, p1.y};
    ponto pb = {p1.x, p2.y};
    criarLinha(p1, pa, c);//inferior
    criarLinha(pb, p2, c);//superior
    criarLinha(p1, pb, c);//esquerda
    criarLinha(pa, p2, c);//direita
}

void criarLinha(ponto p1, ponto p2, cor c){
    int dx = p2.x - p1.x;
    int dy = p2.y - p1.y;
    int passos = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float incX = dx / (float)passos;
    float incY = dy / (float)passos;
    float x = (float)p1.x;
    float y = (float)p1.y;
    for(int i=0; i<passos; i++){
        criarPixel((int)x+0.5, (int)y+0.5, c);
        x += incX;
        y += incY;
    }

}

void criarPixel(int x, int y, cor c)
{
    if ((x >= 0) && (x < width) && (y >= 0) && (y < height))
    {
        imagem[height - y - 1][x] = c;
    }
}

void limparTela(cor c)
{
    for (unsigned i = 0; i < height; i++)
    {
        for (unsigned j = 0; j < width; j++)
        {
            criarPixel(j, i, c);
        }
    }
}

void salvarImagem(char *filename){
    FILE *f = fopen(filename, "w");
    fprintf(f, "P3\n");
    fprintf(f, "%d %d\n", width, height);
    fprintf(f, "%d\n", MAX_COLOR);
    for (unsigned i = 0; i < height; i++)
    {
        for (unsigned j = 0; j < width; j++)
        {
            fprintf(f, "%d %d %d\n",
                    imagem[i][j].r,
                    imagem[i][j].g,
                    imagem[i][j].b);
        }
    }
}
