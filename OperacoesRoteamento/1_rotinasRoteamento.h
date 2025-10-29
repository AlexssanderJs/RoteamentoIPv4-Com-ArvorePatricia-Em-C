#ifndef ROTINAS_ROTEAMENTO_H
#define ROTINAS_ROTEAMENTO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "0_struct_Router.h"
#include "../TAD_ArvorePatricia.h"

static void ipParaBinPrefix(const char* ip, char* out, int prefixLen)
{
    /*parse do dotted-decimal para 4 inteiros */
    int a = 0, b = 0, c = 0, d = 0;
    if (sscanf(ip, "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
        /* entrada inválida: devolve string vazia */
        if (out && prefixLen >= 0) out[0] = '\0';
        return;
    }

    /*garante valores em 0..255 e converte para unsigned char */
    unsigned char oct[4];
    oct[0] = (unsigned char)(a & 0xFF);
    oct[1] = (unsigned char)(b & 0xFF);
    oct[2] = (unsigned char)(c & 0xFF);
    oct[3] = (unsigned char)(d & 0xFF);

    /*máscaras do bit mais significativo (128) ao menos (1) */
    const unsigned char mascara[8] = {128,64,32,16,8,4,2,1};

    /*para cada bit até prefixLen, determina o octeto e a máscara e escreve '1'/'0' */
    int escrito = 0;
    for (int i = 0; i < prefixLen && i < 32; ++i) {
        int octetoIndex = i / 8;        /* 0..3 */
        int posNoOcteto  = i % 8;      /* 0..7 (MSB->LSB) */
        unsigned char m = mascara[posNoOcteto];
        out[escrito++] = (oct[octetoIndex] & m) ? '1' : '0';
    }

    /*terminador NUL (protege se prefixLen <= 0) */
    out[escrito] = '\0';
}

/* cria um nodo da topologia */
static NodoRoteador* criarNodo(Roteador* r){
    NodoRoteador* n = malloc(sizeof(NodoRoteador));
    n->r = r; n->left = NULL; n->right = NULL; return n;
}

void desenhaTopologiaRec(NodoRoteador* n, int depth){
    if(n==NULL) return;
    for(int i=0;i<depth;i++) printf("  ");
    printf("%s (%s/%d)\n", n->r->nome, n->r->redeDotted, n->r->prefixo);
    desenhaTopologiaRec(n->left, depth+1);
    desenhaTopologiaRec(n->right, depth+1);
}

void montaTabelaLocal(Roteador* r, char redes[][32], int prefixos[], int qtd){
    for(int i=0;i<qtd;i++){
        char bin[33];
        ipParaBinPrefix(redes[i], bin, prefixos[i]);
        incluirInfoPatriciaComNextHop(r->tabela, bin, prefixos[i], "local");
    }
}

#endif
