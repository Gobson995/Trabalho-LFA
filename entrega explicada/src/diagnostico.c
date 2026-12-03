/*
 * diagnostico.c - ONDE ESTÁ O ERRO? (leia por último)
 *
 * O CYK só responde SIM ou NÃO. Quando ele diz NÃO, este arquivo roda o algoritmo de EARLEY
 * sobre a mesma gramática na FNC, só para achar o primeiro token que não encaixa.
 * Ele NÃO muda a decisão do CYK e não roda quando o arquivo é aceito.
 *
 * EARLEY EM TRÊS IDEIAS
 *   ITEM = uma produção com um ponto marcando até onde já foi lida.
 *          Ex.:  DeclVar -> ListaId . C5    quer dizer "já li ListaId, falta C5".
 *   CONJUNTO D0, D1, D2... = os itens possíveis depois de ler 0, 1, 2... tokens.
 *   TRÊS OPERAÇÕES:
 *      PREDIÇÃO   o ponto está antes de uma variável: abre as produções dela
 *      LEITURA    o ponto está antes de um terminal igual ao próximo token: avança
 *      CONCLUSÃO  o ponto chegou ao fim: avança quem estava esperando essa variável
 *
 * Se nenhum item consegue ler o próximo token, o erro é ali. Os terminais que estavam logo
 * depois do ponto são os "esperados".
 *
 * EXEMPLO REAL (if sem then):   Linha 2: encontrado 'begin'.
 *                               Esperado: 'then', '+', '-', 'or', '*', '/', 'div', 'mod', 'and'.
 * Os operadores aparecem porque "a > 10" ainda poderia continuar, como em "a > 10 + b".
 *
 * O número entre colchetes, como [16], é a linha em ENTREGA/src/diagnostico.c.
 * O comentário explica a linha que vem logo ABAIXO dele.
 */

// [1] printf.
#include <stdio.h>
// [2] calloc, realloc e free.
#include <stdlib.h>
// [3] Produções na FNC.
#include "gramatica.h"
// [4] Tokens (palavra, lexema, ntokens).
#include "cyk.h"
// [5] Declaração da função deste arquivo.
#include "diagnostico.h"

/*
 * TIPO Item - uma produção com o ponto
 */
// [7] struct junta várias informações em um tipo só.
typedef struct {
    // [8] producao = qual produção; ponto = quantos símbolos da direita já foram lidos; origem =
    //      depois de quantos tokens este item começou.
    int producao, ponto, origem;
// [9] O tipo passa a se chamar Item. Ex.: {5, 1, 0} = produção 5, um símbolo lido, começou antes
//      do primeiro token.
} Item;

/*
 * TIPO Conjunto - uma lista de itens que cresce quando precisa (D0, D1, D2...)
 */
// [11] Outro tipo.
typedef struct {
    // [12] Ponteiro para a lista de itens.
    Item *itens;
    // [13] quantidade = itens guardados; capacidade = quantos cabem agora. size_t é um inteiro sem
    //      sinal para tamanhos.
    size_t quantidade, capacidade;
// [14] O tipo passa a se chamar Conjunto.
} Conjunto;

/*
 * FUNÇÃO adiciona - põe um item no conjunto, sem repetir
 *
 * Devolve 1 se deu certo (ou se o item já estava lá) e 0 se faltou memória. Não repetir é o que
 * garante que o algoritmo termina, mesmo com recursão à esquerda como Termo -> Termo C15.
 */
// [16] static = só este arquivo usa. Recebe o endereço do conjunto, para poder alterar.
static int adiciona(Conjunto *c, Item item) {
    // [17] Olha cada item que já está no conjunto. A seta -> acessa um campo através do ponteiro.
    for (size_t i = 0; i < c->quantidade; i++) {
        // [18] Copia o item para comparar.
        Item outro = c->itens[i];
        // [19] Mesma produção, mesmo ponto...
        if (outro.producao == item.producao && outro.ponto == item.ponto &&
            // [20] ...e mesma origem? Já está no conjunto: não repete, mas conta como sucesso.
            outro.origem == item.origem) return 1;
    } // fim: for (size_t i = 0; i < c->quantidade; i++)
    // [22] A lista está cheia?
    if (c->quantidade == c->capacidade) {
        // [23] Nova capacidade: o dobro, ou 64 se for a primeira vez. (condição ? sim : não)
        size_t capacidade = c->capacidade ? c->capacidade * 2 : 64;
        // [24] realloc aumenta o espaço e mantém o que já estava lá.
        Item *novos = realloc(c->itens, capacidade * sizeof(*novos));
        // [25] Faltou memória: devolve 0.
        if (novos == NULL) return 0;
        // [26] Passa a usar o espaço novo.
        c->itens = novos;
        // [27] Anota a nova capacidade.
        c->capacidade = capacidade;
    } // fim: if (c->quantidade == c->capacidade)
    // [29] Guarda o item na primeira posição livre e depois soma 1 na quantidade.
    c->itens[c->quantidade++] = item;
    // [30] Deu certo.
    return 1;
} // fim: static int adiciona(Conjunto *c, Item item)

/*
 * FUNÇÃO mostra_erro - monta a mensagem que o usuário vê
 */
// [33] c = conjunto em que a leitura travou; pos = posição do token que não encaixou.
static void mostra_erro(const Conjunto *c, int pos, const int linhas[], int linha_fim) {
    // [34] esperados[s] = 1 se o terminal s poderia vir agora.
    int esperados[MAX_SIMB] = {0};
    // [35] fim = 1 se o arquivo poderia terminar aqui.
    int fim = 0;
    // [36] Para cada item do conjunto...
    for (size_t i = 0; i < c->quantidade; i++) {
        // [37] ...copia o item...
        Item item = c->itens[i];
        // [38] ...e pega a produção dele.
        int p = item.producao;
        // [39] Ainda falta ler algo nesta produção?
        if (item.ponto < tam[p]) {
            // [40] s = símbolo logo depois do ponto.
            int s = dir[p][item.ponto];
            // [41] Se é terminal, é um dos esperados.
            if (terminal[s]) esperados[s] = 1;
        // [42] Não falta nada, a produção é de Programa e começou no token 0: havia um programa
        //      completo até aqui.
        } else if (esq[p] == 0 && item.origem == 0) {
            // [43] Então o fim do arquivo também era esperado.
            fim = 1;
        } // fim: else if (esq[p] == 0 && item.origem == 0)
    } // fim: for (size_t i = 0; i < c->quantidade; i++)
    // [46] Título. Deixa claro que é uma análise complementar.
    printf("\nDIAGNOSTICO SINTATICO (analise complementar Earley)\n");
    // [47] O problema é um token, e não o fim do arquivo?
    if (pos < ntokens) {
        // [48] Mostra a linha e o texto do token que não encaixou.
        printf("Linha %d: encontrado '%s'.\n", linhas[pos], lexema[pos]);
    // [49] Os tokens acabaram antes da hora.
    } else {
        // [50] Mostra a última linha do arquivo. É o caso do end que falta.
        printf("Linha %d: fim do arquivo inesperado.\n", linha_fim);
    } // fim: else
    // [52] Começa a lista de esperados.
    printf("Esperado: ");
    // [53] Controla a vírgula.
    int primeiro = 1;
    // [54] Para cada símbolo...
    for (int s = 0; s < nsimb; s++) {
        // [55] ...pula os que não são esperados...
        if (!esperados[s]) continue;
        // [56] ...e escreve os que são, com vírgula a partir do segundo.
        printf("%s'%s'", primeiro ? "" : ", ", simbolos[s]);
        // [57] O primeiro já foi.
        primeiro = 0;
    } // fim: for (int s = 0; s < nsimb; s++)
    // [59] Acrescenta "fim do arquivo", se for o caso. Ex.: um token sobrando depois de um
    //      programa completo.
    if (fim) printf("%sfim do arquivo", primeiro ? "" : ", ");
    // [60] Ponto final da lista.
    printf(".\n");
    // [61] Lembra que o lugar indicado é onde a leitura travou. A causa pode estar antes.
    printf("Local indicado: primeiro token que nao permite continuar a derivacao.\n");
} // fim: static void mostra_erro(const Conjunto *c, int pos, const in

/*
 * FUNÇÃO diagnostico_sintatico - o algoritmo de Earley
 *
 * PARA FALAR: "O CYK decide. Se rejeitar, eu rodo o Earley, que lê da esquerda para a direita,
 * e o primeiro token que ninguém consegue ler é o lugar do erro."
 */
// [64] Recebe a linha de cada token e a última linha do arquivo.
void diagnostico_sintatico(const int linhas[], int linha_fim) {
    // [65] Um conjunto para cada posição: D0 até Dn, por isso ntokens + 1. calloc entrega tudo
    //      zerado.
    Conjunto *estados = calloc((size_t)ntokens + 1, sizeof(*estados));
    // [66] Faltou memória?
    if (estados == NULL) {
        // [67] Avisa. A rejeição do CYK continua valendo.
        printf("Diagnostico indisponivel: sem memoria.\n");
        // [68] Volta para o main.
        return;
    } // fim: if (estados == NULL)
    // [70] INÍCIO: para cada produção...
    for (int p = 0; p < nprod; p++) {
        // [71] ...de Programa (símbolo 0), põe em D0 com o ponto no começo. Se faltar memória,
        //      pula para a limpeza.
        if (esq[p] == 0 && !adiciona(&estados[0], (Item){p, 0, 0})) goto sem_memoria;
    } // fim: for (int p = 0; p < nprod; p++)
    // [73] Uma volta por conjunto: D0, D1, D2...
    for (int pos = 0; pos <= ntokens; pos++) {
        // [74] atual = conjunto desta posição.
        Conjunto *atual = &estados[pos];
        /* A FNC usada aqui nao tem producoes vazias. O fecho inclui predicao
           e conclusao; cada item e inserido uma unica vez por conjunto. */
        // [77] Percorre os itens, INCLUSIVE os que forem acrescentados durante o laço, até não
        //      surgir mais nenhum.
        for (size_t i = 0; i < atual->quantidade; i++) {
            // [78] Copia o item. A lista pode mudar de lugar na memória quando cresce.
            Item item = atual->itens[i];
            // [79] p = produção do item.
            int p = item.producao;
            // [80] CONCLUSÃO: o ponto chegou ao fim da produção.
            if (item.ponto == tam[p]) {
                // [81] Volta ao conjunto em que este item começou...
                Conjunto *origem = &estados[item.origem];
                // [82] ...e olha quem estava lá.
                for (size_t j = 0; j < origem->quantidade; j++) {
                    // [83] Copia o item antigo.
                    Item anterior = origem->itens[j];
                    // [84] Ele ainda esperava alguma coisa...
                    if (anterior.ponto < tam[anterior.producao] &&
                        // [85] ...e era justamente a variável que acabou de ser concluída?
                        dir[anterior.producao][anterior.ponto] == esq[p]) {
                        // [86] Então anda o ponto dele...
                        anterior.ponto++;
                        // [87] ...e põe no conjunto atual.
                        if (!adiciona(atual, anterior)) goto sem_memoria;
                    } // fim: dir[anterior.producao][anterior.ponto] == esq[p])
                } // fim: for (size_t j = 0; j < origem->quantidade; j++)
            // [90] O ponto ainda não chegou ao fim.
            } else {
                // [91] s = símbolo logo depois do ponto.
                int s = dir[p][item.ponto];
                // [92] PREDIÇÃO: é uma variável.
                if (!terminal[s]) {
                    // [93] Para cada produção...
                    for (int q = 0; q < nprod; q++) {
                        // [94] ...dessa variável, abre um item novo com o ponto no começo e origem
                        //      aqui.
                        if (esq[q] == s && !adiciona(atual, (Item){q, 0, pos})) goto sem_memoria;
                    } // fim: for (int q = 0; q < nprod; q++)
                } // fim: if (!terminal[s])
            } // fim: else
        } // fim: for (size_t i = 0; i < atual->quantidade; i++)
        // [99] Já leu todos os tokens?
        if (pos == ntokens) {
            // [100] Como o CYK rejeitou, faltou alguma coisa: mostra "fim do arquivo inesperado".
            mostra_erro(atual, pos, linhas, linha_fim);
            // [101] Sai do laço principal.
            break;
        } // fim: if (pos == ntokens)
        // [103] LEITURA: para cada item do conjunto...
        for (size_t i = 0; i < atual->quantidade; i++) {
            // [104] ...copia o item...
            Item item = atual->itens[i];
            // [105] ...se ainda falta ler algo...
            if (item.ponto < tam[item.producao] &&
                // [106] ...e o símbolo depois do ponto é igual ao próximo token...
                dir[item.producao][item.ponto] == palavra[pos]) {
                // [107] ...anda o ponto...
                item.ponto++;
                // [108] ...e põe no PRÓXIMO conjunto.
                if (!adiciona(&estados[pos + 1], item)) goto sem_memoria;
            } // fim: dir[item.producao][item.ponto] == palavra[pos])
        } // fim: for (size_t i = 0; i < atual->quantidade; i++)
        // [111] Ninguém conseguiu ler este token?
        if (estados[pos + 1].quantidade == 0) {
            // [112] Achou o erro: mostra o token e os esperados.
            mostra_erro(atual, pos, linhas, linha_fim);
            // [113] Sai do laço principal.
            break;
        } // fim: if (estados[pos + 1].quantidade == 0)
    } // fim: for (int pos = 0; pos <= ntokens; pos++)
    // [116] Terminou bem: pula a mensagem de falta de memória.
    goto libera;
// [117] Rótulo usado pelos goto quando falta memória.
sem_memoria:
    // [118] Avisa.
    printf("Diagnostico indisponivel: sem memoria.\n");
// [119] Rótulo da limpeza, que roda nos dois casos.
libera:
    // [120] Libera a lista de cada conjunto.
    for (int i = 0; i <= ntokens; i++) free(estados[i].itens);
    // [121] Libera o vetor de conjuntos.
    free(estados);
} // fim: void diagnostico_sintatico(const int linhas[], int linha_fim
