#ifndef STRUCT_ARVORE_PATRICIA_H
#define STRUCT_ARVORE_PATRICIA_H

struct nohPatricia{
   int                indice;   // posicao do bit usado para ramificar (0..)
   int                terminal; // 1 se for folha que armazena uma chave
   char*              chave;    // apenas para folhas: string binaria ('0'/'1')
   int                tamanho;  // comprimento relevante da chave (prefix length)
   char               nextHop[32]; // nome do proximo salto ou "local"
   struct nohPatricia* esquerda;
   struct nohPatricia* direita;
};

#endif
