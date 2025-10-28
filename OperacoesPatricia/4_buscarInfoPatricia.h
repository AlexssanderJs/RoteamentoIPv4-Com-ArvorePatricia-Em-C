#ifndef BUSCAR_INFO_PATRICIA_H
#define BUSCAR_INFO_PATRICIA_H

#include <stdio.h>
#include <string.h>
#include "../TAD_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_DescritorPatricia.h"

int buscarInfoPatricia (pDPatricia arvore, char chave[], int k){
    if(arvore->raiz == NULL) return 0;

    pNohPatricia p = arvore->raiz;
    while(p->terminal == 0){
        int b = (p->indice >= 0) ? ((p->indice < k && chave[p->indice]=='1')?1:0) : 0;
        if(b==1) p = p->direita; else p = p->esquerda;
    }

    if(p->tamanho == k && strncmp(p->chave, chave, k) == 0) return 1;
    return 0;
}

// busca do melhor prefixo (LPM) - percorre todas as folhas (implementacao simples)
pNohPatricia buscarMelhorPrefixoPatricia(pDPatricia arvore, char chave[], int k){
    if(arvore->raiz == NULL) return NULL;
    pNohPatricia melhor = NULL;

    // funcao recursiva
    void rec(pNohPatricia no){
        if(no == NULL) return;
        if(no->terminal){
            int tam = no->tamanho;
            if(tam <= k){
                if(strncmp(no->chave, chave, tam) == 0){
                    if(melhor == NULL || tam > melhor->tamanho) melhor = no;
                }
            }
        } else {
            rec(no->esquerda);
            rec(no->direita);
        }
    }

    rec(arvore->raiz);
    return melhor;
}

#endif
