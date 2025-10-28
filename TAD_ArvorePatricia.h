#ifndef PATRICIA_TAD_H
#define PATRICIA_TAD_H

typedef struct nohPatricia  NohPatricia;
typedef NohPatricia*        pNohPatricia;

typedef struct dPatricia  DPatricia;
typedef DPatricia*        pDPatricia;

/* operacoes */
pDPatricia criarArvorePatricia();

int incluirInfoPatricia(pDPatricia, char[], int);
int incluirInfoPatriciaComNextHop(pDPatricia, char[], int, char[]);

int buscarInfoPatricia (pDPatricia, char[], int);
// retorna ponteiro para a folha que tem o melhor prefixo para o destino (LPM)
pNohPatricia buscarMelhorPrefixoPatricia(pDPatricia, char[], int);

void desenhaArvorePatricia(pDPatricia);

#endif
