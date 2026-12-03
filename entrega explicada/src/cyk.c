/*
 * cyk.c - O RECONHECEDOR (o arquivo mais importante para a apresentação)
 *
 * IDEIA: V[r][s] = conjunto das variáveis que geram o trecho que COMEÇA no token r e tem
 * TAMANHO s. Primeiro os trechos de tamanho 1, depois 2, 3... até o arquivo inteiro.
 *
 * Se A -> B C é produção, B gera a parte da esquerda e C gera a parte da direita,
 * então A gera o trecho inteiro. É só isso.
 *
 *             trecho de tamanho s, começando em r
 *        |------------- A -------------------|
 *        |---- B ----|---------- C ----------|
 *        tamanho k      tamanho s-k
 *        começa em r    começa em r+k
 *
 * EXEMPLO REAL (exemplo.pas, x: integer;, que vira  id : integer ;  com n = 4)
 *
 *    s=4 | Programa, ...
 *    s=3 | ListaParam...     C5
 *    s=2 | vazio             C9       C4
 *    s=1 | ListaId, ...      T(:)     Tipo       ListaCmd, T(;)
 *          id                :        integer    ;
 *          r=1               r=2      r=3        r=4
 *
 *    V[3][2] recebe C4        porque C4 -> Tipo T(;)            ("integer ;")
 *    V[2][3] recebe C5        porque C5 -> T(:) C4              (": integer ;")
 *    V[1][4] recebe Programa  porque Programa -> ListaId C5     (tudo)
 *    Programa está em V[1][4], então ACEITA.
 *
 * O número entre colchetes, como [45], é a linha em ENTREGA/src/cyk.c.
 * O comentário explica a linha que vem logo ABAIXO dele.
 */

// [1] printf.
#include <stdio.h>
// [2] calloc, free e exit.
#include <stdlib.h>
// [3] strcmp.
#include <string.h>
// [4] clock, para medir o tempo.
#include <time.h>
// [5] Produções na FNC (esq, tam, dir) e nomes dos símbolos.
#include "gramatica.h"
// [6] Declarações deste módulo e MAX_TOKENS.
#include "cyk.h"

// [8] palavra[i] = número do terminal do token i. É a entrada w do CYK, preenchida pelo main.
int palavra[MAX_TOKENS];
// [9] lexema[i] = texto original do token i, até 99 letras. Ex.: o terminal é id e o lexema é
//      "soma".
char lexema[MAX_TOKENS][100];
// [10] Quantos tokens há. É o n do algoritmo.
int ntokens = 0;
// [11] Conta todas as combinações (s, r, k) visitadas.
long combinacoes = 0;
// [12] Conta só as combinações em que as duas células tinham alguma variável.
long combinacoes_uteis = 0;
// [13] Tempo do CYK em milissegundos.
double tempo = 0;

// [15] Bloco de memória com todas as células.
char *tabela;
// [16] Uma posição por célula: 1 se a célula tem alguma variável.
char *ocupada;

/*
 * FUNÇÃO celula - endereço da célula V[r][s] dentro da memória
 *
 * A tabela é um bloco único de memória, com n x n células. Cada célula tem nsimb posições de
 * 0 ou 1: a posição a vale 1 se a variável a está na célula.
 */
// [18] r e s começam em 1, como nos slides.
char *celula(int r, int s) {
    // [19] Transforma o par (r, s) em uma posição única. O -1 existe porque vetor em C começa em
    //      0.
    long pos = (long)(s - 1) * ntokens + (r - 1);
    // [20] Cada célula ocupa nsimb posições, por isso multiplica. Devolve o endereço do começo da
    //      célula.
    return tabela + pos * nsimb;
} // fim: char *celula(int r, int s)

/*
 * FUNÇÃO tem_algo - diz se V[r][s] tem pelo menos uma variável
 *
 * É um atalho: evita olhar as 294 produções quando a célula está vazia.
 */
// [23] Devolve 1 ou 0.
int tem_algo(int r, int s) {
    // [24] Consulta o vetor rápido, sem percorrer a célula.
    return ocupada[(s - 1) * ntokens + (r - 1)];
} // fim: int tem_algo(int r, int s)

/*
 * FUNÇÃO marca - coloca a variável a dentro de V[r][s]
 */
// [27] Quer dizer: "a gera o trecho que começa em r e tem tamanho s".
void marca(int r, int s, int a) {
    // [28] Liga a posição a da célula.
    celula(r, s)[a] = 1;
    // [29] Anota que a célula não está mais vazia.
    ocupada[(s - 1) * ntokens + (r - 1)] = 1;
} // fim: void marca(int r, int s, int a)

/*
 * FUNÇÃO imprime_celula - mostra o conjunto V[r][s] na tela (opção -p)
 */
// [32] Mostra os nomes entre chaves.
void imprime_celula(int r, int s) {
    // [33] Controla a vírgula.
    int primeiro = 1;
    // [34] Abre a chave.
    printf("{");
    // [35] Para cada símbolo...
    for (int a = 0; a < nsimb; a++) {
        // [36] ...que está nesta célula...
        if (celula(r, s)[a]) {
            // [37] ...põe vírgula se não for o primeiro...
            if (!primeiro) printf(", ");
            // [38] ...escreve o nome...
            printf("%s", simbolos[a]);
            // [39] ...e anota que o primeiro já foi.
            primeiro = 0;
        } // fim: if (celula(r, s)[a])
    } // fim: for (int a = 0; a < nsimb; a++)
    // [42] Fecha a chave.
    printf("}");
} // fim: void imprime_celula(int r, int s)

/*
 * FUNÇÃO cyk - O ALGORITMO
 *
 * PARTE 1 (linha s = 1): para cada token a, entram as variáveis com produção A -> a.
 * PARTE 2 (s de 2 até n): três laços.
 *      s = tamanho do trecho     r = onde começa     k = onde corta em dois
 * RESPOSTA: aceita se Programa está em V[1][n].
 *
 * CUSTO: os três laços dão (n^3 - n)/6 combinações, ou seja, O(n^3).
 *        Com n = 4 são 10. Com n = 72 (teste do professor) são 62196.
 *
 * PARA FALAR: "Eu pego cada pedaço do programa, do menor para o maior, tento cortar em dois e
 * vejo se alguma produção junta os dois lados. No fim, pergunto se Programa gera o arquivo todo."
 */
// [45] mostrar = 1 quando o usuário usou -p. Devolve 1 (aceita) ou 0 (rejeita).
int cyk(int mostrar) {
    // [46] n = quantidade de tokens. Só um nome mais curto, igual ao da teoria.
    int n = ntokens;
    // [47] Reserva a tabela inteira: n x n células com nsimb posições. calloc já entrega tudo
    //      zerado, ou seja, todas as células vazias.
    tabela = calloc((long)n * n * nsimb, 1);
    // [48] Reserva o vetor rápido de células ocupadas, também zerado.
    ocupada = calloc((long)n * n, 1);
    // [49] Faltou memória?
    if (tabela == NULL || ocupada == NULL) {
        // [50] Avisa.
        printf("Sem memoria para a tabela\n");
        // [51] E encerra com código 2.
        exit(2);
    } // fim: if (tabela == NULL || ocupada == NULL)

    // [54] Liga o cronômetro.
    clock_t inicio = clock();

    // [56] PARTE 1 - linha s = 1. Para cada token r...
    for (int r = 1; r <= n; r++) {
        // [57] ...olha cada produção...
        for (int p = 0; p < nprod; p++) {
            // [58] ...se é da forma A -> a e a é o token r, então A entra em V[r][1]. palavra[r-1]
            //      porque o vetor começa em 0.
            if (tam[p] == 1 && dir[p][0] == palavra[r-1]) marca(r, 1, esq[p]);
        } // fim: for (int p = 0; p < nprod; p++)
        // [60] Com -p, mostra a célula.
        if (mostrar) {
            // [61] Escreve "V[1][1] = ".
            printf("V[%d][1] = ", r);
            // [62] Escreve o conjunto.
            imprime_celula(r, 1);
            // [63] Escreve de qual terminal é esta célula. Ex.: (id).
            printf("   (%s)\n", simbolos[palavra[r-1]]);
        } // fim: if (mostrar)
    } // fim: for (int r = 1; r <= n; r++)

    // [67] PARTE 2 - s é o TAMANHO do trecho. Começa em 2 e cresce, porque os trechos grandes usam
    //      os pequenos já prontos.
    for (int s = 2; s <= n; s++) {
        // [68] r é onde o trecho COMEÇA. Vai até n-s+1 para o trecho não passar do fim.
        for (int r = 1; r <= n - s + 1; r++) {
            // [69] k é o CORTE: a parte esquerda tem k tokens e a direita tem s-k. As duas têm
            //      pelo menos 1.
            for (int k = 1; k <= s - 1; k++) {
                // [70] Mais uma combinação visitada.
                combinacoes++;

                // [72] Com -p, mostra quais células estão sendo combinadas.
                if (mostrar) {
                    // [73] Escreve os valores de s, r e k e a célula da esquerda...
                    printf("s=%d r=%d k=%d: B em V[%d][%d] = ", s, r, k, r, k);
                    // [74] ...o conjunto dela...
                    imprime_celula(r, k);
                    // [75] ...a célula da direita...
                    printf(", C em V[%d][%d] = ", r + k, s - k);
                    // [76] ...e o conjunto dela.
                    imprime_celula(r + k, s - k);
                    // [77] Pula de linha.
                    printf("\n");
                } // fim: if (mostrar)

                // [80] Se um dos lados está vazio, nenhuma produção pode juntar os dois: pula. No
                //      teste do professor isso evita mais de 99% do trabalho.
                if (!tem_algo(r, k) || !tem_algo(r + k, s - k)) continue;
                // [81] Combinação com os dois lados preenchidos.
                combinacoes_uteis++;

                // [83] Testa cada produção...
                for (int p = 0; p < nprod; p++) {
                    // [84] ...da forma A -> B C (as A -> a já foram usadas na parte 1).
                    if (tam[p] != 2) continue;
                    // [85] O CORAÇÃO DO CYK: B está na célula da esquerda E C está na célula da
                    //      direita?
                    if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1]]) {
                        // [86] Então A gera o trecho inteiro: A entra em V[r][s].
                        marca(r, s, esq[p]);
                        // [87] Com -p...
                        if (mostrar) {
                            // [88] ...mostra a produção que serviu. Ex.: "Programa -> ListaId C5".
                            printf("    %s -> %s %s\n", simbolos[esq[p]], simbolos[dir[p][0]], simbolos[dir[p][1]]);
                        } // fim: if (mostrar)
                    } // fim: if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1
                } // fim: for (int p = 0; p < nprod; p++)
            } // fim: for (int k = 1; k <= s - 1; k++)
            // [93] Depois de testar todos os cortes k, com -p...
            if (mostrar) {
                // [94] ...escreve o nome da célula...
                printf("V[%d][%d] = ", r, s);
                // [95] ...e o resultado dela.
                imprime_celula(r, s);
                // [96] Pula uma linha para separar.
                printf("\n\n");
            } // fim: if (mostrar)
        } // fim: for (int r = 1; r <= n - s + 1; r++)
    } // fim: for (int s = 2; s <= n; s++)

    // [101] Desliga o cronômetro e converte para milissegundos. Com -p o tempo inclui a impressão
    //      na tela.
    tempo = 1000.0 * (clock() - inicio) / CLOCKS_PER_SEC;

    // [103] A RESPOSTA: posição 0 (Programa) da célula V[1][n], que cobre o arquivo inteiro. 1 =
    //      aceita, 0 = rejeita.
    return celula(1, n)[0];
} // fim: int cyk(int mostrar)

/*
 * FUNÇÃO recuo - imprime os espaços que desenham a profundidade da árvore
 */
// [106] nivel = profundidade na árvore.
void recuo(int nivel) {
    // [107] Uma vez para cada nível...
    for (int i = 0; i < nivel; i++) {
        // [108] ...escreve dois espaços.
        printf("  ");
    } // fim: for (int i = 0; i < nivel; i++)
} // fim: void recuo(int nivel)

/*
 * FUNÇÃO imprime_arvore - reconstrói a árvore de derivação a partir da tabela
 *
 * É recursiva. Para mostrar que a gera o trecho (r, s): procura um corte k e uma produção
 * a -> B C que funcionem e chama a si mesma para B e para C. Para quando s = 1.
 *
 * As auxiliares da FNC (T(;), C5) não são impressas. Os filhos delas sobem um nível e a árvore
 * fica parecida com a da gramática original.
 *
 * PERGUNTA PROVÁVEL: "E se houver mais de uma árvore?" Mostra a primeira que encontrar: o menor
 * k e a primeira produção. No else pendurado, isso liga o else ao if mais próximo.
 */
// [112] a = variável, (r, s) = trecho que ela gera, nivel = profundidade.
void imprime_arvore(int a, int r, int s, int nivel) {
    // [113] Por enquanto os filhos ficam no mesmo nível.
    int nivel_filhos = nivel;

    // [115] Se a variável NÃO é auxiliar da FNC...
    if (!auxiliar[a]) {
        // [116] ...escreve os espaços...
        recuo(nivel);
        // [117] ...escreve o nome dela...
        printf("%s\n", simbolos[a]);
        // [118] ...e os filhos ficam um nível mais para dentro.
        nivel_filhos = nivel + 1;
    } // fim: if (!auxiliar[a])

    // [121] Trecho de um token só: é uma folha.
    if (s == 1) {
        // [122] Nome do terminal desta posição.
        char *nome = simbolos[palavra[r-1]];
        // [123] Espaços da folha.
        recuo(nivel_filhos);
        // [124] Para id, número e texto, só o terminal não diz qual foi...
        if (strcmp(nome, "id") == 0 || strcmp(nome, "num_int") == 0 || strcmp(nome, "num_real") == 0 || strcmp(nome, "texto") == 0) {
            // [125] ...então mostra também o original. Ex.: "id  soma".
            printf("%s  %s\n", nome, lexema[r-1]);
        // [126] Palavra reservada ou símbolo...
        } else {
            // [127] ...já se explica sozinho. Ex.: "begin".
            printf("%s\n", nome);
        } // fim: else
        // [129] Folha não tem filhos: volta para quem chamou.
        return;
    } // fim: if (s == 1)

    // [132] Trecho maior: tenta cada corte k...
    for (int k = 1; k <= s - 1; k++) {
        // [133] ...e cada produção...
        for (int p = 0; p < nprod; p++) {
            // [134] ...da forma a -> B C, com a no lado esquerdo.
            if (esq[p] != a || tam[p] != 2) continue;
            // [135] B gera a esquerda e C gera a direita? É a mesma pergunta do CYK, agora lendo a
            //      tabela pronta.
            if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1]]) {
                // [136] Desenha o ramo da esquerda (chama a si mesma)...
                imprime_arvore(dir[p][0], r, k, nivel_filhos);
                // [137] ...depois o da direita...
                imprime_arvore(dir[p][1], r + k, s - k, nivel_filhos);
                // [138] ...e para, porque só quer UMA árvore.
                return;
            } // fim: if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1
        } // fim: for (int p = 0; p < nprod; p++)
    } // fim: for (int k = 1; k <= s - 1; k++)
} // fim: void imprime_arvore(int a, int r, int s, int nivel)

/*
 * FUNÇÃO libera_cyk - devolve a memória da tabela ao sistema
 */
// [144] Chamada pelo main no fim.
void libera_cyk(void) {
    // [145] Libera a tabela.
    free(tabela);
    // [146] Libera o vetor de ocupadas.
    free(ocupada);
    // [147] Limpa o ponteiro para ninguém usar memória já liberada.
    tabela = NULL;
    // [148] Idem.
    ocupada = NULL;
} // fim: void libera_cyk(void)
