#ifndef CRIAR_ARVORE_PATRICIA_H
#define CRIAR_ARVORE_PATRICIA_H

#include <stdlib.h>
#include <string.h>
#include "../TAD_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_DescritorPatricia.h"

// cria um novo noh (folha ou interno)
pNohPatricia criarNohPatricia(int indice, int terminal){
    pNohPatricia p = malloc(sizeof(NohPatricia));
    p->indice = indice;
    p->terminal = terminal;
    p->chave = NULL;
    p->tamanho = 0;
    p->esquerda = NULL;
    p->direita = NULL;
    return p;
}

pDPatricia criarArvorePatricia(){
    pDPatricia d = malloc(sizeof(DPatricia));
    d->raiz = NULL;
    d->quantidadeNohs = 0;
    return d;
}

// util: duplica string
char* duplicaString(const char* s, int tam){
    char* r = malloc(tam+1);
    strncpy(r, s, tam);
    r[tam] = '\0';
    return r;
}

#endif
