#ifndef INCLUIR_INFO_PATRICIA_H
#define INCLUIR_INFO_PATRICIA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../TAD_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_ArvorePatricia.h"
#include "../OperacoesPatricia/0_struct_DescritorPatricia.h"
#include "../OperacoesPatricia/1_criarArvorePatricia.h"

// retorna -1 se posicao >= tamanho
int bitDaChave(char chave[], int tam, int pos){
    if(pos >= tam) return -1;
    return (chave[pos] == '1') ? 1 : 0;
}

// encontra o primeiro bit diferente entre duas chaves (considerando seus tamanhos)
// retorna posicao (>=0) ou -1 se sao iguais nos comp. relevantes
int primeiroBitDiferente(char a[], int ta, char b[], int tb){
    int max = (ta > tb) ? ta : tb;
    int i;
    for(i=0;i<max;i++){
        int ba = bitDaChave(a, ta, i);
        int bb = bitDaChave(b, tb, i);
        if(ba != bb) return i;
    }
    return -1;
}

// busca folha correspondente a uma chave (usando indices de nos internos)
pNohPatricia buscaFolha(pDPatricia arvore, char chave[], int tam){
    if(arvore->raiz == NULL) return NULL;
    pNohPatricia p = arvore->raiz;
    while(p->terminal == 0){
        int b = bitDaChave(chave, tam, p->indice);
        if(b == 1) p = p->direita; else p = p->esquerda;
    }
    return p;
}

// inclui uma chave (prefixo com tamanho k). Retorna 1 se incluida, 0 se ja existe
int incluirInfoPatricia(pDPatricia arvore, char chave[], int k){

    printf("\nInserindo chave (k=%d): %s\n", k, chave);

    if(arvore->raiz == NULL){
        // cria folha
        pNohPatricia folha = criarNohPatricia(-1,1);
        folha->chave = duplicaString(chave, k);
        folha->tamanho = k;
        strcpy(folha->nextHop, "local");
        arvore->raiz = folha;
        arvore->quantidadeNohs = 1;
        return 1;
    }

    pNohPatricia folha = buscaFolha(arvore, chave, k);
    if(folha == NULL){
        return 0;
    }

    // se a folha encontrada tem a mesma chave e mesmo tamanho -> existe
    if(folha->tamanho == k && strncmp(folha->chave, chave, k) == 0){
        printf("Chave ja existe\n");
        return 0; // ja existe
    }

    int posDiff = primeiroBitDiferente(folha->chave, folha->tamanho, chave, k);
    if(posDiff == -1){
        // sao exatamente iguais nos bits relevantes, mas tamanhos diferentes
        // decide tratar como diferente no primeiro bit apos o menor tamanho
        posDiff = (folha->tamanho < k) ? folha->tamanho : k;
    }

    // cria nova folha para a nova chave
    pNohPatricia novaFolha = criarNohPatricia(-1,1);
    novaFolha->chave = duplicaString(chave, k);
    novaFolha->tamanho = k;
    strcpy(novaFolha->nextHop, "local");

    // cria novo noh interno no indice posDiff
    pNohPatricia novoInterno = criarNohPatricia(posDiff, 0);
    int b = bitDaChave(chave, k, posDiff);
    if(b == 1){
        novoInterno->direita = novaFolha;
        novoInterno->esquerda = folha;
    } else {
        novoInterno->esquerda = novaFolha;
        novoInterno->direita = folha;
    }

    // agora encontrar o pai apropriado para inserir novoInterno
    pNohPatricia atual = arvore->raiz;
    pNohPatricia pai = NULL;
    while(atual->terminal == 0 && atual->indice < posDiff){
        pai = atual;
        int bb = bitDaChave(chave, k, atual->indice);
        atual = (bb==1) ? atual->direita : atual->esquerda;
    }

    // se nao existe pai, novoInterno vira raiz
    if(pai == NULL){
        arvore->raiz = novoInterno;
    } else {
        int bb = bitDaChave(chave, k, pai->indice);
        if(bb == 1) pai->direita = novoInterno; else pai->esquerda = novoInterno;
    }

    arvore->quantidadeNohs += 2; // novo interno + nova folha
    return 1;
}

// versao que recebe o nome do next-hop
int incluirInfoPatriciaComNextHop(pDPatricia arvore, char chave[], int k, char nextHop[]){
    printf("\nInserindo chave (k=%d): %s -> nextHop=%s\n", k, chave, nextHop);

    if(arvore->raiz == NULL){
        pNohPatricia folha = criarNohPatricia(-1,1);
        folha->chave = duplicaString(chave, k);
        folha->tamanho = k;
        strncpy(folha->nextHop, nextHop, sizeof(folha->nextHop)-1);
        folha->nextHop[sizeof(folha->nextHop)-1] = '\0';
        arvore->raiz = folha;
        arvore->quantidadeNohs = 1;
        return 1;
    }

    pNohPatricia folha = buscaFolha(arvore, chave, k);
    if(folha == NULL){
        return 0;
    }

    if(folha->tamanho == k && strncmp(folha->chave, chave, k) == 0){
        printf("Chave ja existe\n");
        return 0;
    }

    int posDiff = primeiroBitDiferente(folha->chave, folha->tamanho, chave, k);
    if(posDiff == -1){
        posDiff = (folha->tamanho < k) ? folha->tamanho : k;
    }

    pNohPatricia novaFolha = criarNohPatricia(-1,1);
    novaFolha->chave = duplicaString(chave, k);
    novaFolha->tamanho = k;
    strncpy(novaFolha->nextHop, nextHop, sizeof(novaFolha->nextHop)-1);
    novaFolha->nextHop[sizeof(novaFolha->nextHop)-1] = '\0';

    pNohPatricia novoInterno = criarNohPatricia(posDiff, 0);
    int b = bitDaChave(chave, k, posDiff);
    if(b == 1){
        novoInterno->direita = novaFolha;
        novoInterno->esquerda = folha;
    } else {
        novoInterno->esquerda = novaFolha;
        novoInterno->direita = folha;
    }

    pNohPatricia atual = arvore->raiz;
    pNohPatricia pai = NULL;
    while(atual->terminal == 0 && atual->indice < posDiff){
        pai = atual;
        int bb = bitDaChave(chave, k, atual->indice);
        atual = (bb==1) ? atual->direita : atual->esquerda;
    }

    if(pai == NULL){
        arvore->raiz = novoInterno;
    } else {
        int bb = bitDaChave(chave, k, pai->indice);
        if(bb == 1) pai->direita = novoInterno; else pai->esquerda = novoInterno;
    }

    arvore->quantidadeNohs += 2;
    return 1;
}

#endif
