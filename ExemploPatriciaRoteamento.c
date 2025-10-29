#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "Utils.h"
#include "ArvorePatricia.h"
#include "OperacoesRoteamento/0_struct_Router.h"
#include "OperacoesRoteamento/1_rotinasRoteamento.h"

static void bitsPrefixoParaDotted(const char *bits, int len, char *out, size_t outSize)
{
    /* octets armazenam os 4 bytes do endereço IPv4 */
    unsigned char octets[4] = {0, 0, 0, 0};

    /* Máscaras explícitas do bit mais significativo (128) ao menos (1)
       para evitar pensar em shifts durante a leitura do código. */
    const unsigned char mascara[8] = {128, 64, 32, 16, 8, 4, 2, 1};

    /* Para cada octeto (0..3) e para cada bit dentro do octeto (0..7)
       verificamos se existe esse bit no prefixo (bitIndex < len) e,
       se for '1', ligamos o respectivo bit no octeto usando a máscara.
    */
    for (int oct = 0; oct < 4; ++oct) {
        for (int bit = 0; bit < 8; ++bit) {
            int bitIndex = oct * 8 + bit; /* índice global do bit no prefixo */
            if (bitIndex >= len) break;   /* não há mais bits relevantes */
            if (bits[bitIndex] == '1') {
                octets[oct] |= mascara[bit];
            }
        }
    }

    /* Escreve no buffer de saída no formato A.B.C.D/len */
    snprintf(out, outSize, "%u.%u.%u.%u/%d",
             (unsigned)octets[0], (unsigned)octets[1],
             (unsigned)octets[2], (unsigned)octets[3], len);
}

int main()
{
    /* --- Inicializa roteadores --- */
    Roteador roteador1, roteador2, roteador3;

    strcpy(roteador1.nome, "Roteador_A");
    strcpy(roteador1.redeDotted, "192.168.1.0");
    roteador1.prefixo = 24;
    roteador1.tabela = criarArvorePatricia();

    strcpy(roteador2.nome, "Roteador_B");
    strcpy(roteador2.redeDotted, "10.0.0.0");
    roteador2.prefixo = 8;
    roteador2.tabela = criarArvorePatricia();

    strcpy(roteador3.nome, "Roteador_C");
    strcpy(roteador3.redeDotted, "172.16.0.0");
    roteador3.prefixo = 16;
    roteador3.tabela = criarArvorePatricia();

    /* --- Redes locais (podem ter varios prefixos) --- */
    char redes1[3][32] = { "192.168.1.0", "192.168.2.0", "192.168.3.0" };
    int  pref1[3]       = { 24, 24, 24 };

    char redes2[3][32] = { "10.0.0.0", "10.1.0.0", "10.2.0.0" };
    int  pref2[3]       = { 8, 16, 16 };

    char redes3[3][32] = { "172.16.0.0", "172.17.0.0", "172.18.0.0" };
    int  pref3[3]       = { 16, 16, 16 };

    montaTabelaLocal(&roteador1, redes1, pref1, 3);
    montaTabelaLocal(&roteador2, redes2, pref2, 3);
    montaTabelaLocal(&roteador3, redes3, pref3, 3);

    /* --- Rotas externas em R1 (next-hops) --- */
    char bin10[33];
    ipParaBinPrefix("10.0.0.0", bin10, 8);
    incluirInfoPatriciaComNextHop(roteador1.tabela, bin10, 8, "Roteador_B");

    char bin172[33];
    ipParaBinPrefix("172.16.0.0", bin172, 16);
    incluirInfoPatriciaComNextHop(roteador1.tabela, bin172, 16, "Roteador_C");

    /* --- Topologia em arvore --- */
    NodoRoteador *raiz = criarNodo(&roteador1);
    raiz->left  = criarNodo(&roteador2);
    raiz->right = criarNodo(&roteador3);

    printf("\n=== Topologia de Rede ===\n");
    desenhaTopologiaRec(raiz, 0);

    /* --- Desenha tabelas --- */
    printf("\n-- Tabela do %s --\n", roteador1.nome);
    desenhaArvorePatricia(roteador1.tabela);

    printf("\n-- Tabela do %s --\n", roteador2.nome);
    desenhaArvorePatricia(roteador2.tabela);

    printf("\n-- Tabela do %s --\n", roteador3.nome);
    desenhaArvorePatricia(roteador3.tabela);

    /* --- Simulacao de roteamento*/
    char *destinos[] = { "192.168.2.15", "10.1.5.6", "172.18.4.5", "8.8.8.8" };
    const int q = 4;

    printf("\n=== Simulacao de Roteamento (LPM + next-hop) ===\n");

    for (int i = 0; i < q; ++i) {
        printf("\nPacote para %s:\n", destinos[i]);

            Roteador *atual = &roteador1; /* origem */
        int passos = 0;
        int entregue = 0;

        while (passos < 10 && !entregue) {
            ++passos;

            char destBits[33];
            ipParaBinPrefix(destinos[i], destBits, 32);

            pNohPatricia melhor = buscarMelhorPrefixoPatricia(atual->tabela, destBits, 32);
            if (melhor == NULL) {
                printf("No %s: sem rota -> encerra\n", atual->nome);
                break;
            }

            /* converte prefixo encontrado para dotted.decimal/len */
            char prefBuf[64];
            bitsPrefixoParaDotted(melhor->chave, melhor->tamanho, prefBuf, sizeof(prefBuf));

            if (strcmp(melhor->nextHop, "local") == 0) {
                printf("Entregue no %s (prefixo local %s)\n", atual->nome, prefBuf);
                entregue = 1;
                break;
            }

            /* encaminha para next-hop */
            printf("Saindo de %s -> indo para %s (via prefixo %s)\n", atual->nome, melhor->nextHop, prefBuf);

            Roteador *proximo = NULL;
            if (strcmp(melhor->nextHop, roteador2.nome) == 0) {
                proximo = &roteador2;
            } else if (strcmp(melhor->nextHop, roteador3.nome) == 0) {
                proximo = &roteador3;
            } else if (strcmp(melhor->nextHop, roteador1.nome) == 0) {
                proximo = &roteador1;
            }

            if (proximo == NULL) {
                printf("Next-hop %s desconhecido -> drop\n", melhor->nextHop);
                break;
            }

            atual = proximo;
        }

        if (!entregue) {
            printf("Nao entregue apos tentativas\n");
        }
    }

    return 0;
}
