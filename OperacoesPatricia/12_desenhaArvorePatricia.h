#ifndef DESENHA_ARVORE_PATRICIA_H
#define DESENHA_ARVORE_PATRICIA_H

#include <stdio.h>
#include "../TAD_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_DescritorPatricia.h"

void desenhaPatriciaRec(pNohPatricia p, int depth){
    if(p == NULL) return;
    for(int i=0;i<depth;i++) printf("  ");
    if(p->terminal){
        // converte chave binaria em ip dotted.decimal/len
        char buf[64];
        // cria um inteiro e preenche bits até 32, pad com zeros
        unsigned int val = 0;
        for(int i=0;i<p->tamanho && i<32;i++){
            if(p->chave[i] == '1'){
                int bitPos = 31 - i;
                val |= (1u << bitPos);
            }
        }
        int a = (val >> 24) & 0xFF;
        int b = (val >> 16) & 0xFF;
        int c = (val >> 8) & 0xFF;
        int d = val & 0xFF;
        snprintf(buf, sizeof(buf), "%d.%d.%d.%d/%d", a,b,c,d, p->tamanho);
        // imprime chave binaria e representacao decimal, e nextHop
        printf("[Folha] bin=%s  ip=%s  nextHop=%s\n", p->chave, buf, p->nextHop);
    } else {
        // imprime indice usado para decidir o caminho
        printf("[Interno] indice=%d\n", p->indice);
        // mostra aresta 0 -> esquerda
        for(int i=0;i<depth;i++) printf("  ");
        printf("  0 ->\n");
        desenhaPatriciaRec(p->esquerda, depth+2);
        // mostra aresta 1 -> direita
        for(int i=0;i<depth;i++) printf("  ");
        printf("  1 ->\n");
        desenhaPatriciaRec(p->direita, depth+2);
    }
}

void desenhaArvorePatricia(pDPatricia arvore){
    printf("\n=== Arvore PATRICIA (nos=%d) ===\n", arvore->quantidadeNohs);
    desenhaPatriciaRec(arvore->raiz, 0);
    printf("==============================\n");
}

#endif
