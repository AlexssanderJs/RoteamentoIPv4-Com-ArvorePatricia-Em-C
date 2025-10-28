#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "Utils.h"
#include "ArvorePatricia.h"

// converte ip dotted-decimal para string binaria (apenas os primeiros prefixLen bits)
void ipParaBinPrefix(const char* ip, char* out, int prefixLen){
    int a,b,c,d;
    sscanf(ip, "%d.%d.%d.%d", &a,&b,&c,&d);
    unsigned int val = ((unsigned int)a<<24) | ((unsigned int)b<<16) | ((unsigned int)c<<8) | (unsigned int)d;
    for(int i=0;i<prefixLen;i++){
        int bitPos = 31 - i; // do msb para lsb
        out[i] = ((val >> bitPos) & 1) ? '1' : '0';
    }
    out[prefixLen] = '\0';
}

typedef struct Router{
    char nome[32];
    char redeDotted[32];
    int prefixo;
    pDPatricia tabela;
} Router;

// estrutura de topologia: arvore de roteadores
typedef struct RouterNode{
    Router *r;
    struct RouterNode* left;
    struct RouterNode* right;
} RouterNode;

RouterNode* criarNode(Router* r){
    RouterNode* n = malloc(sizeof(RouterNode));
    n->r = r; n->left = NULL; n->right = NULL; return n;
}

void desenhaTopologiaRec(RouterNode* n, int depth){
    if(n==NULL) return;
    for(int i=0;i<depth;i++) printf("  ");
    printf("%s (%s/%d)\n", n->r->nome, n->r->redeDotted, n->r->prefixo);
    desenhaTopologiaRec(n->left, depth+1);
    desenhaTopologiaRec(n->right, depth+1);
}

void montaTabelaLocal(Router* r, char redes[][32], int prefixos[], int qtd){
    for(int i=0;i<qtd;i++){
        char bin[33];
        ipParaBinPrefix(redes[i], bin, prefixos[i]);
        incluirInfoPatriciaComNextHop(r->tabela, bin, prefixos[i], "local");
    }
}

int main(){
    // cria 3 roteadores com redes de exemplo
    Router r1, r2, r3;
    strcpy(r1.nome, "Roteador_A"); strcpy(r1.redeDotted, "192.168.1.0"); r1.prefixo = 24; r1.tabela = criarArvorePatricia();
    strcpy(r2.nome, "Roteador_B"); strcpy(r2.redeDotted, "10.0.0.0"); r2.prefixo = 8; r2.tabela = criarArvorePatricia();
    strcpy(r3.nome, "Roteador_C"); strcpy(r3.redeDotted, "172.16.0.0"); r3.prefixo = 16; r3.tabela = criarArvorePatricia();

    // redes locais de cada roteador (podem ter varios prefixos)
    char redes1[3][32] = {"192.168.1.0","192.168.2.0","192.168.3.0"};
    int pref1[3] = {24,24,24};

    char redes2[3][32] = {"10.0.0.0","10.1.0.0","10.2.0.0"};
    int pref2[3] = {8,16,16};

    char redes3[3][32] = {"172.16.0.0","172.17.0.0","172.18.0.0"};
    int pref3[3] = {16,16,16};

    montaTabelaLocal(&r1, redes1, pref1, 3);
    montaTabelaLocal(&r2, redes2, pref2, 3);
    montaTabelaLocal(&r3, redes3, pref3, 3);

    // adiciona rotas em R1 apontando para outros roteadores (exemplo de encaminhamento)
    // R1 conhece que para 10.0.0.0/8 deve encaminhar para Roteador_B
    char bin10[33]; ipParaBinPrefix("10.0.0.0", bin10, 8);
    incluirInfoPatriciaComNextHop(r1.tabela, bin10, 8, "Roteador_B");
    // R1 encaminha redes 172.16.0.0/16 para Roteador_C
    char bin172[33]; ipParaBinPrefix("172.16.0.0", bin172, 16);
    incluirInfoPatriciaComNextHop(r1.tabela, bin172, 16, "Roteador_C");

    // constrói topologia em arvore: r1 raiz, r2 e r3 filhos
    RouterNode* root = criarNode(&r1);
    root->left = criarNode(&r2);
    root->right = criarNode(&r3);

    printf("\n=== Topologia de Rede ===\n");
    desenhaTopologiaRec(root, 0);

    // desenha tabelas
    printf("\n-- Tabela do %s --\n", r1.nome); desenhaArvorePatricia(r1.tabela);
    printf("\n-- Tabela do %s --\n", r2.nome); desenhaArvorePatricia(r2.tabela);
    printf("\n-- Tabela do %s --\n", r3.nome); desenhaArvorePatricia(r3.tabela);

    // simula roteamento de alguns pacotes (usa LPM e next-hop para encaminhar)
    char* destinos[] = {"192.168.2.15","10.1.5.6","172.18.4.5","8.8.8.8"};
    int q = 4;

    printf("\n=== Simulacao de Roteamento (LPM + next-hop) ===\n");
    for(int i=0;i<q;i++){
        printf("\nPacote para %s:\n", destinos[i]);
        // inicia em R1 (origem)
        Router* atual = &r1;
        int passos = 0;
        int entregue = 0;
        while(passos < 10 && !entregue){
            passos++;
            char destBits[33]; ipParaBinPrefix(destinos[i], destBits, 32);
            pNohPatricia melhor = buscarMelhorPrefixoPatricia(atual->tabela, destBits, 32);
            if(melhor == NULL){
                printf("No %s: sem rota -> encerra\n", atual->nome); break;
            }
            // converte prefixo encontrado para dotted.decimal/len
            char prefBuf[64];
            unsigned int val = 0;
            for(int b=0;b<melhor->tamanho && b<32;b++) if(melhor->chave[b]=='1') val |= (1u << (31-b));
            int A=(val>>24)&0xFF, B=(val>>16)&0xFF, C=(val>>8)&0xFF, D=val&0xFF;
            snprintf(prefBuf, sizeof(prefBuf), "%d.%d.%d.%d/%d", A,B,C,D, melhor->tamanho);

            if(strcmp(melhor->nextHop, "local") == 0){
                printf("Entregue no %s (prefixo local %s)\n", atual->nome, prefBuf);
                entregue = 1; break;
            } else {
                // mostra rota e de onde sai/para onde vai
                printf("Saindo de %s -> indo para %s (via prefixo %s)\n", atual->nome, melhor->nextHop, prefBuf);
                // encontra o router com esse nome
                Router* proximo = NULL;
                if(strcmp(melhor->nextHop, r2.nome)==0) proximo = &r2;
                else if(strcmp(melhor->nextHop, r3.nome)==0) proximo = &r3;
                else if(strcmp(melhor->nextHop, r1.nome)==0) proximo = &r1;
                if(proximo == NULL){ printf("Next-hop %s desconhecido -> drop\n", melhor->nextHop); break; }
                atual = proximo;
            }
        }
        if(!entregue) printf("Nao entregue apos tentativas\n");
    }

    return 0;
}
