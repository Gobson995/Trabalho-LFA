#include <stdio.h>
#include <stdlib.h>
#include "gramatica.h"
#include "cyk.h"
#include "diagnostico.h"

typedef struct {
    int producao, ponto, origem;
} Item;

typedef struct {
    Item *itens;
    size_t quantidade, capacidade;
} Conjunto;

static int adiciona(Conjunto *c, Item item) {
    for (size_t i = 0; i < c->quantidade; i++) {
        Item outro = c->itens[i];
        if (outro.producao == item.producao && outro.ponto == item.ponto &&
            outro.origem == item.origem) return 1;
    }
    if (c->quantidade == c->capacidade) {
        size_t capacidade = c->capacidade ? c->capacidade * 2 : 64;
        Item *novos = realloc(c->itens, capacidade * sizeof(*novos));
        if (novos == NULL) return 0;
        c->itens = novos;
        c->capacidade = capacidade;
    }
    c->itens[c->quantidade++] = item;
    return 1;
}

static void mostra_erro(const Conjunto *c, int pos, const int linhas[], int linha_fim) {
    int esperados[MAX_SIMB] = {0};
    int fim = 0;
    for (size_t i = 0; i < c->quantidade; i++) {
        Item item = c->itens[i];
        int p = item.producao;
        if (item.ponto < tam[p]) {
            int s = dir[p][item.ponto];
            if (terminal[s]) esperados[s] = 1;
        } else if (esq[p] == 0 && item.origem == 0) {
            fim = 1;
        }
    }
    printf("\nDIAGNOSTICO SINTATICO (analise complementar Earley)\n");
    if (pos < ntokens) {
        printf("Linha %d: encontrado '%s'.\n", linhas[pos], lexema[pos]);
    } else {
        printf("Linha %d: fim do arquivo inesperado.\n", linha_fim);
    }
    printf("Esperado: ");
    int primeiro = 1;
    for (int s = 0; s < nsimb; s++) {
        if (!esperados[s]) continue;
        printf("%s'%s'", primeiro ? "" : ", ", simbolos[s]);
        primeiro = 0;
    }
    if (fim) printf("%sfim do arquivo", primeiro ? "" : ", ");
    printf(".\n");
    printf("Local indicado: primeiro token que nao permite continuar a derivacao.\n");
}

void diagnostico_sintatico(const int linhas[], int linha_fim) {
    Conjunto *estados = calloc((size_t)ntokens + 1, sizeof(*estados));
    if (estados == NULL) {
        printf("Diagnostico indisponivel: sem memoria.\n");
        return;
    }
    for (int p = 0; p < nprod; p++) {
        if (esq[p] == 0 && !adiciona(&estados[0], (Item){p, 0, 0})) goto sem_memoria;
    }
    for (int pos = 0; pos <= ntokens; pos++) {
        Conjunto *atual = &estados[pos];
        /* A FNC usada aqui nao tem producoes vazias. O fecho inclui predicao
           e conclusao; cada item e inserido uma unica vez por conjunto. */
        for (size_t i = 0; i < atual->quantidade; i++) {
            Item item = atual->itens[i];
            int p = item.producao;
            if (item.ponto == tam[p]) {
                Conjunto *origem = &estados[item.origem];
                for (size_t j = 0; j < origem->quantidade; j++) {
                    Item anterior = origem->itens[j];
                    if (anterior.ponto < tam[anterior.producao] &&
                        dir[anterior.producao][anterior.ponto] == esq[p]) {
                        anterior.ponto++;
                        if (!adiciona(atual, anterior)) goto sem_memoria;
                    }
                }
            } else {
                int s = dir[p][item.ponto];
                if (!terminal[s]) {
                    for (int q = 0; q < nprod; q++) {
                        if (esq[q] == s && !adiciona(atual, (Item){q, 0, pos})) goto sem_memoria;
                    }
                }
            }
        }
        if (pos == ntokens) {
            mostra_erro(atual, pos, linhas, linha_fim);
            break;
        }
        for (size_t i = 0; i < atual->quantidade; i++) {
            Item item = atual->itens[i];
            if (item.ponto < tam[item.producao] &&
                dir[item.producao][item.ponto] == palavra[pos]) {
                item.ponto++;
                if (!adiciona(&estados[pos + 1], item)) goto sem_memoria;
            }
        }
        if (estados[pos + 1].quantidade == 0) {
            mostra_erro(atual, pos, linhas, linha_fim);
            break;
        }
    }
    goto libera;
sem_memoria:
    printf("Diagnostico indisponivel: sem memoria.\n");
libera:
    for (int i = 0; i <= ntokens; i++) free(estados[i].itens);
    free(estados);
}
