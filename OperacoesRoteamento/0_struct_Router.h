#ifndef STRUCT_ROUTER_H
#define STRUCT_ROUTER_H

#include "../TAD_ArvorePatricia.h"

/* Estruturas em portugues: Roteador e NodoRoteador */
typedef struct Roteador{
    char nome[32];
    char redeDotted[32];
    int prefixo;
    pDPatricia tabela;
} Roteador;

// estrutura de topologia: arvore de roteadores
typedef struct NodoRoteador{
    Roteador *r;
    struct NodoRoteador* left;
    struct NodoRoteador* right;
} NodoRoteador;

#endif
