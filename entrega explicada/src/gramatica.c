/*
 * gramatica.c - LÊ A GRAMÁTICA E CONVERTE PARA A FORMA NORMAL DE CHOMSKY
 *
 * COMO A GRAMÁTICA FICA NA MEMÓRIA (entenda isto antes de ler o resto)
 *
 * Cada símbolo (variável ou terminal) ganha um número, na ordem em que aparece:
 *      simbolos[0] = "Programa"   simbolos[1] = "Cabecalho"   simbolos[2] = "Corpo" ...
 *
 * Cada produção p é guardada em três vetores, sempre com números:
 *      esq[p] = lado esquerdo      tam[p] = quantos símbolos à direita     dir[p][j] = j-ésimo deles
 *
 * Exemplo real, a primeira linha do arquivo:  Programa -> Cabecalho Corpo | Corpo
 *      produção 0:  esq[0] = 0   tam[0] = 2   dir[0] = {1, 2}     Programa -> Cabecalho Corpo
 *      produção 1:  esq[1] = 0   tam[1] = 1   dir[1] = {2}        Programa -> Corpo
 * Produção vazia (A -> &) tem tam[p] = 0.
 *
 * ORDEM DE EXECUÇÃO (o main chama nesta ordem)
 *      le_gramatica   tira_vazias   tira_unitarias   tira_inuteis   converte_fnc
 *         92       ->     108     ->     228       ->     204     ->    294 produções
 *
 * TODA TRANSFORMAÇÃO FUNCIONA IGUAL: calcula quem tem certa propriedade, copia a gramática
 * atual para esq2/tam2/dir2, zera a atual e monta a nova a partir da cópia.
 *
 * O número entre colchetes, como [24], é a linha em ENTREGA/src/gramatica.c.
 * O comentário explica a linha que vem logo ABAIXO dele.
 */

// [1] printf, fopen, fgets, fclose.
#include <stdio.h>
// [2] exit, que encerra o programa.
#include <stdlib.h>
// [3] strcmp, strcpy, strtok.
#include <string.h>
// [4] Limites (MAX_...) e declarações desta parte.
#include "gramatica.h"

// [6] Nome de cada símbolo. simbolos[0] = "Programa". Cabem 400 nomes de até 29 letras.
char simbolos[MAX_SIMB][30];
// [7] terminal[i] = 1 se o símbolo i é terminal (begin, id, ;) e 0 se é variável (Programa, Expr).
int terminal[MAX_SIMB];
// [8] auxiliar[i] = 1 se o símbolo foi criado pela FNC (T(;), C4). A árvore esconde esses.
int auxiliar[MAX_SIMB];
// [9] Quantos símbolos já foram cadastrados. Começa em zero.
int nsimb = 0;

// [11] esq[p] = número da variável do lado esquerdo da produção p.
int esq[MAX_PROD];
// [12] tam[p] = quantos símbolos há no lado direito da produção p (0 = produção vazia).
int tam[MAX_PROD];
// [13] dir[p][j] = número do j-ésimo símbolo do lado direito da produção p.
int dir[MAX_PROD][MAX_DIR];
// [14] Quantas produções existem agora. Também é a próxima posição livre.
int nprod = 0;

// [16] Cópia dos lados esquerdos, usada durante as transformações.
int esq2[MAX_PROD];
// [17] Cópia dos tamanhos.
int tam2[MAX_PROD];
// [18] Cópia dos lados direitos.
int dir2[MAX_PROD][MAX_DIR];
// [19] Quantas produções há na cópia.
int nprod2 = 0;

// [21] fecho[a][b] = 1 se a chega em b usando só produções unitárias (passo 2).
int fecho[MAX_SIMB][MAX_SIMB];
// [22] Numera as variáveis C1, C2, C3... criadas na FNC.
int ncascata = 0;

/*
 * FUNÇÃO busca_simbolo - dá o número de um símbolo
 *
 * Procura o nome no cadastro. Se achar, devolve o número dele. Se não achar, cadastra e devolve
 * o número novo. Por isso um nome nunca é cadastrado duas vezes.
 * EXEMPLO: a primeira chamada é busca_simbolo("Programa") e devolve 0.
 */
// [24] Recebe um nome e devolve o número dele.
int busca_simbolo(char nome[]){

    // [26] Olha todos os símbolos já cadastrados.
    for(int i = 0; i < nsimb; i++){
        // [27] Achou um nome igual (strcmp devolve 0)? Devolve a posição e sai da função.
        if(strcmp(simbolos[i], nome) == 0) return i;
    } // fim: for(int i = 0; i < nsimb; i++)

    // [30] Chegou aqui: o nome é novo. Ainda cabe mais um?
    if(nsimb == MAX_SIMB){
        // [31] Não cabe: avisa.
        printf("Simbolos demais na gramatica\n");
        // [32] E encerra o programa todo com código 2.
        exit(2);
    } // fim: if(nsimb == MAX_SIMB)

    // [35] Copia o nome para a próxima posição livre.
    strcpy(simbolos[nsimb], nome);
    // [36] Regra do projeto: nome que começa com MAIÚSCULA é variável; o resto é terminal. O !
    //      inverte o teste.
    terminal[nsimb] = !(nome[0] >= 'A' && nome[0] <= 'Z');
    // [37] Começa como não auxiliar. Quem cria auxiliares muda isso depois.
    auxiliar[nsimb] = 0;
    // [38] Agora há um símbolo a mais.
    nsimb++;
    // [39] O símbolo novo está na última posição usada, que é nsimb - 1.
    return nsimb - 1;
} // fim: int busca_simbolo(char nome[])

/*
 * FUNÇÃO add_producao - guarda a produção a -> d[0] d[1] ... d[n-1]
 *
 * Antes de guardar, confere se já existe uma igual. P é um CONJUNTO de produções, então não
 * pode ter repetidas.
 * EXEMPLO: add_producao(0, {1,2}, 2) guarda Programa -> Cabecalho Corpo.
 */
// [42] a = lado esquerdo, d = vetor com o lado direito, n = quantos símbolos há em d.
void add_producao(int a, int d[], int n) {
    // [43] Compara com cada produção que já existe.
    for (int p = 0; p < nprod; p++) {
        // [44] Lado esquerdo ou tamanho diferente: não é a mesma produção. continue pula para a
        //      próxima.
        if (esq[p] != a || tam[p] != n) continue;
        // [45] Supõe que é igual até achar uma diferença.
        int igual = 1;
        // [46] Compara símbolo por símbolo do lado direito.
        for (int j = 0; j < n; j++) {
            // [47] Uma diferença já basta para não ser igual.
            if (dir[p][j] != d[j]) igual = 0;
        } // fim: for (int j = 0; j < n; j++)
        // [49] Já existe uma idêntica: sai sem guardar.
        if (igual) return;
    } // fim: for (int p = 0; p < nprod; p++)

    // [52] Ainda cabe mais uma produção (limite 1000)?
    if (nprod == MAX_PROD) {
        // [53] Não cabe: avisa.
        printf("Producoes demais na gramatica\n");
        // [54] E encerra com código 2.
        exit(2);
    } // fim: if (nprod == MAX_PROD)

    // [57] Guarda o lado esquerdo na posição livre.
    esq[nprod] = a;
    // [58] Guarda o tamanho do lado direito.
    tam[nprod] = n;
    // [59] Passa por cada símbolo do lado direito...
    for (int j = 0; j < n; j++) {
        // [60] ...e copia.
        dir[nprod][j] = d[j];
    } // fim: for (int j = 0; j < n; j++)
    // [62] Uma produção a mais.
    nprod++;
} // fim: void add_producao(int a, int d[], int n)

/*
 * FUNÇÃO copia_producoes - começo de toda transformação
 *
 * Copia a gramática atual para os vetores com final 2 e zera a atual. Depois cada transformação
 * lê a cópia e monta a gramática nova.
 */
// [65] Não recebe nada: trabalha com os vetores globais.
void copia_producoes() {
    // [66] Guarda quantas produções serão copiadas.
    nprod2 = nprod;
    // [67] Para cada produção da gramática atual...
    for (int p = 0; p < nprod; p++) {
        // [68] ...copia o lado esquerdo...
        esq2[p] = esq[p];
        // [69] ...copia o tamanho...
        tam2[p] = tam[p];
        // [70] ...e cada símbolo...
        for (int j = 0; j < tam[p]; j++) {
            // [71] ...do lado direito.
            dir2[p][j] = dir[p][j];
        } // fim: for (int j = 0; j < tam[p]; j++)
    } // fim: for (int p = 0; p < nprod; p++)
    // [74] Zera a gramática atual. A antiga continua guardada em esq2, tam2 e dir2.
    nprod = 0;
} // fim: void copia_producoes()

/*
 * FUNÇÃO le_gramatica - lê o gramatica.txt
 *
 * Lê uma linha por vez e separa por espaços. O primeiro pedaço é o lado esquerdo, o segundo é
 * a seta (ignorada) e o resto é o lado direito. A barra separa alternativas e & é o vazio.
 * O DEBUG_DA_PRIMEIRA_REGRA.md segue esta função valor por valor.
 */
// [77] Recebe o nome do arquivo, que é "gramatica.txt".
void le_gramatica(char arquivo[]){

    // [79] Abre o arquivo para leitura ("r" = read).
    FILE *f = fopen(arquivo, "r");

    // [81] Não abriu?
    if(f == NULL){
        // [82] Avisa. O motivo mais comum é rodar o programa de fora da pasta src.
        printf("Nao foi possivel abrir %s\n", arquivo);
        // [83] Encerra com código 2.
        exit(2);
    } // fim: if(f == NULL)

    // [86] Guarda UMA linha do arquivo por vez, com até 499 caracteres.
    char linha[500];
    // [87] Número da variável do lado esquerdo atual. -1 = ainda não leu nenhuma.
    int a = -1;

    // [89] Lê a próxima linha do arquivo. fgets devolve NULL quando acabam as linhas.
    while(fgets(linha, 500, f) != NULL){

        // [91] strtok corta a linha nos espaços e devolve o primeiro pedaço. Ex.: "Programa".
        char *palavra = strtok(linha, " \t\r\n");
        // [92] Linha em branco não tem pedaço nenhum: vai para a próxima.
        if(palavra == NULL) continue;

        // [94] A linha começa com barra? Se começa, continua a regra da linha de cima e o a não
        //      muda (caso do Cmd e do Fator).
        if(strcmp(palavra, "|") != 0){
            // [95] Não começa com barra: o primeiro pedaço é um lado esquerdo novo.
            a = busca_simbolo(palavra);
            // [96] Pega o segundo pedaço, que é a seta ->, e joga fora. NULL = continua cortando a
            //      MESMA linha.
            strtok(NULL, " \t\r\n");
        } // fim: if(strcmp(palavra, "|") != 0)

        // [99] Vetor temporário para montar o lado direito.
        int d[MAX_DIR];
        // [100] Quantos símbolos já estão em d.
        int n = 0;

        // [102] Pega o primeiro pedaço do lado direito.
        palavra = strtok(NULL, " \t\r\n");
        // [103] Enquanto houver pedaços nesta linha...
        while (palavra != NULL){
            // [104] É a barra? Terminou uma alternativa.
            if(strcmp(palavra, "|") == 0) {
                // [105] Guarda a produção a -> d.
                add_producao(a, d, n);
                // [106] Recomeça o lado direito do zero. O lado esquerdo a continua o mesmo.
                n = 0;
            // [107] Não é barra nem & (vazio): é um símbolo de verdade. O & não entra em d, por
            //      isso a produção vazia fica com n = 0.
            } else if (strcmp(palavra, "&") != 0) {
                // [108] Guarda o número do símbolo no lado direito.
                d[n] = busca_simbolo(palavra);
                // [109] Um símbolo a mais no lado direito.
                n++;
            } // fim: else if (strcmp(palavra, "&") != 0)
            // [111] Pega o próximo pedaço da linha.
            palavra = strtok(NULL, " \t\r\n");
        } // fim: while (palavra != NULL)
        // [113] A linha acabou: guarda a última alternativa, que não tem barra depois dela.
        add_producao(a, d, n);
    } // fim: while(fgets(linha, 500, f) != NULL)

    // [116] Fecha o arquivo. Neste ponto há 86 símbolos (37 variáveis + 49 terminais) e 92
    //      produções.
    fclose(f);
} // fim: void le_gramatica(char arquivo[])

/*
 * FUNÇÃO conta_variaveis - conta quantas variáveis têm pelo menos uma produção
 *
 * É daqui que saem os números 37, 37, 37, 28 e 118 mostrados pelo -g.
 */
// [119] Devolve a quantidade de variáveis em uso.
int conta_variaveis() {
    // [120] Contador.
    int cont = 0;
    // [121] Para cada símbolo...
    for (int a = 0; a < nsimb; a++) {
        // [122] ...procura uma produção...
        for (int p = 0; p < nprod; p++) {
            // [123] ...em que ele seja o lado esquerdo.
            if (esq[p] == a) {
                // [124] Achou: conta este símbolo...
                cont++;
                // [125] ...e para de procurar, para não contar duas vezes.
                break;
            } // fim: if (esq[p] == a)
        } // fim: for (int p = 0; p < nprod; p++)
    } // fim: for (int a = 0; a < nsimb; a++)
    // [129] Devolve o total.
    return cont;
} // fim: int conta_variaveis()

/*
 * FUNÇÃO imprime_gramatica - mostra a gramática atual na tela (opção -g)
 *
 * Junta as produções da mesma variável em uma linha só, separadas por barra.
 */
// [132] Usa a gramática que estiver em esq, tam e dir.
void imprime_gramatica() {
    // [133] Para cada símbolo a...
    for (int a = 0; a < nsimb; a++) {
        // [134] primeira = 1: ainda não imprimiu nenhuma produção de a.
        int primeira = 1;
        // [135] ...procura as produções...
        for (int p = 0; p < nprod; p++) {
            // [136] ...e pula as que são de outra variável.
            if (esq[p] != a) continue;

            // [138] Na primeira produção escreve "A ->".
            if (primeira) printf("  %s ->", simbolos[a]);
            // [139] Nas outras escreve só a barra.
            else printf(" |");
            // [140] A primeira já foi.
            primeira = 0;

            // [142] Escreve cada símbolo do lado direito...
            for (int j = 0; j < tam[p]; j++) {
                // [143] ...trocando o número pelo nome.
                printf(" %s", simbolos[dir[p][j]]);
            } // fim: for (int j = 0; j < tam[p]; j++)
            // [145] Lado direito vazio aparece como &.
            if (tam[p] == 0) printf(" &");
        } // fim: for (int p = 0; p < nprod; p++)
        // [147] Se imprimiu alguma coisa para este símbolo, pula de linha.
        if (!primeira) printf("\n");
    } // fim: for (int a = 0; a < nsimb; a++)
    // [149] Última linha do bloco: os totais. São esses números que estão na tabela do relatório.
    printf("  (%d variaveis, %d producoes)\n\n", conta_variaveis(), nprod);
} // fim: void imprime_gramatica()

/*
 * FUNÇÃO imprime_conjunto - mostra um conjunto no formato {A, B, C}
 *
 * Recebe um vetor de 0 e 1. Quem tem 1 pertence ao conjunto.
 */
// [152] marca[i] = 1 quer dizer que o símbolo i pertence ao conjunto.
void imprime_conjunto(int marca[]) {
    // [153] Controla a vírgula: o primeiro nome não tem vírgula antes.
    int primeiro = 1;
    // [154] Abre a chave do conjunto.
    printf("{");
    // [155] Passa por todos os símbolos.
    for (int i = 0; i < nsimb; i++) {
        // [156] Este pertence ao conjunto?
        if (marca[i]) {
            // [157] Se não é o primeiro, põe vírgula antes.
            if (!primeiro) printf(", ");
            // [158] Escreve o nome.
            printf("%s", simbolos[i]);
            // [159] Os próximos já precisam de vírgula.
            primeiro = 0;
        } // fim: if (marca[i])
    } // fim: for (int i = 0; i < nsimb; i++)
    // [162] Fecha a chave.
    printf("}");
} // fim: void imprime_conjunto(int marca[])

/*
 * FUNÇÃO tira_vazias - PASSO 1: exclusão das produções vazias
 *
 * TEORIA: 1) acha Ve, as variáveis que geram a palavra vazia;
 *         2) para cada produção, cria versões com e sem as variáveis de Ve;
 *         3) joga fora as produções A -> &;
 *         4) se o símbolo inicial estava em Ve, devolve S -> &.
 *
 * EXEMPLO REAL: Ve = {ListaCmd, Parametros, DeclLocais, Cmd}
 *    Bloco -> begin ListaCmd end    vira    Bloco -> begin ListaCmd end | begin end
 *
 * PARA FALAR: "Se uma variável pode sumir, eu crio a versão da produção sem ela. Assim a
 * produção vazia deixa de ser necessária e a linguagem continua a mesma."
 */
// [165] mostrar = 1 quando o usuário usou -g.
void tira_vazias(int mostrar) {
    // [166] anulavel[a] = 1 quer dizer que a está em Ve (gera a palavra vazia). Começa tudo em 0.
    int anulavel[MAX_SIMB] = {0};
    // [167] Começa em 1 só para entrar no while pela primeira vez.
    int mudou = 1;

    // [169] Repete até uma rodada inteira não descobrir nada novo (ponto fixo).
    while (mudou) {
        // [170] Nesta rodada ainda não mudou nada.
        mudou = 0;
        // [171] Testa cada produção.
        for (int p = 0; p < nprod; p++) {
            // [172] O lado esquerdo já está em Ve: nada a descobrir aqui.
            if (anulavel[esq[p]]) continue;
            // [173] Supõe que TODOS os símbolos da direita são anuláveis.
            int todos = 1;
            // [174] Confere um por um. Se a direita é vazia (tam 0), o laço nem roda e todos
            //      continua 1.
            for (int j = 0; j < tam[p]; j++) {
                // [175] Achou um que não some: esta produção não gera o vazio. Terminais nunca são
                //      anuláveis.
                if (!anulavel[dir[p][j]]) todos = 0;
            } // fim: for (int j = 0; j < tam[p]; j++)
            // [177] Todos somem?
            if (todos) {
                // [178] Então o lado esquerdo também some: entra em Ve.
                anulavel[esq[p]] = 1;
                // [179] Houve novidade. Precisa de outra rodada, porque ela pode tornar outras
                //      variáveis anuláveis (Cmd faz ListaCmd entrar).
                mudou = 1;
            } // fim: if (todos)
        } // fim: for (int p = 0; p < nprod; p++)
    } // fim: while (mudou)

    // [184] Guarda a gramática antiga na cópia e começa a montar a nova.
    copia_producoes();

    // [186] Para cada produção antiga...
    for (int p = 0; p < nprod2; p++) {
        // [187] ...se é vazia, não copia. É isso que exclui as produções A -> &.
        if (tam2[p] == 0) continue;

        // [189] Posições do lado direito em que há variável anulável.
        int pos[MAX_DIR];
        // [190] Quantas dessas posições existem.
        int k = 0;
        // [191] Percorre o lado direito.
        for (int j = 0; j < tam2[p]; j++) {
            // [192] Este símbolo está em Ve?
            if (anulavel[dir2[p][j]]) {
                // [193] Anota a POSIÇÃO dele.
                pos[k] = j;
                // [194] Uma posição a mais.
                k++;
            } // fim: if (anulavel[dir2[p][j]])
        } // fim: for (int j = 0; j < tam2[p]; j++)

        // [198] Com k posições anuláveis há 2 elevado a k combinações de tirar ou deixar. (1 << k)
        //      é 2 elevado a k. Cada bit de mascara é um "tira?" (1) ou "deixa?" (0).
        for (int mascara = 0; mascara < (1 << k); mascara++) {
            // [199] Lado direito da versão nova.
            int d[MAX_DIR];
            // [200] Tamanho da versão nova.
            int n = 0;
            // [201] Percorre o lado direito antigo.
            for (int j = 0; j < tam2[p]; j++) {
                // [202] A princípio o símbolo fica.
                int tira = 0;
                // [203] Olha cada posição anulável anotada...
                for (int b = 0; b < k; b++) {
                    // [204] ...se é esta posição e o bit dela está ligado, o símbolo sai. Ex.: k =
                    //      2 e mascara = 01 tira só a primeira.
                    if (pos[b] == j && (mascara & (1 << b))) tira = 1;
                } // fim: for (int b = 0; b < k; b++)
                // [206] O símbolo ficou?
                if (!tira) {
                    // [207] Copia para a versão nova.
                    d[n] = dir2[p][j];
                    // [208] Um símbolo a mais.
                    n++;
                } // fim: if (!tira)
            } // fim: for (int j = 0; j < tam2[p]; j++)
            // [211] Guarda a versão nova, desde que não tenha ficado vazia. Duplicatas são
            //      barradas em add_producao.
            if (n > 0) add_producao(esq2[p], d, n);
        } // fim: for (int mascara = 0; mascara < (1 << k); mascara++)
    } // fim: for (int p = 0; p < nprod2; p++)

    // [215] Se o símbolo inicial gera o vazio, a palavra vazia pertence à linguagem e é preciso
    //      devolver S -> &. Aqui isso NÃO acontece: Programa não está em Ve.
    if (anulavel[0]) add_producao(0, NULL, 0);

    // [217] Só para mostrar (-g). O trabalho já foi feito acima.
    if (mostrar) {
        // [218] Título do passo na tela.
        printf("PASSO 1 - EXCLUSAO DAS PRODUCOES VAZIAS\n");
        // [219] Começa a linha do conjunto Ve.
        printf("  Ve = ");
        // [220] Saída real: {ListaCmd, Parametros, DeclLocais, Cmd}.
        imprime_conjunto(anulavel);
        // [221] Pula de linha.
        printf("\n");
        // [222] Mostra a gramática depois deste passo: 37 variáveis e 108 produções.
        imprime_gramatica();
    } // fim: if (mostrar)
} // fim: void tira_vazias(int mostrar)

/*
 * FUNÇÃO tira_unitarias - PASSO 2: exclusão das produções A -> B
 *
 * TEORIA: 1) calcula o FECHO de cada variável: aonde ela chega só por produções unitárias;
 *         2) apaga as unitárias;
 *         3) se B está no fecho de A, A recebe as produções não unitárias de B.
 *
 * EXEMPLO REAL: FECHO-Expr = {ExprSimples, Termo, Fator}
 *    Como Fator -> num_int e Fator está no fecho de Expr, passa a existir Expr -> num_int.
 *
 * CUIDADO: A -> a (um TERMINAL) não é unitária. Essa forma é permitida na FNC.
 *
 * PARA FALAR: "Em vez de passar por Expr, ExprSimples, Termo e Fator, o Expr ganha direto
 * as produções do Fator. Por isso a gramática cresce aqui, de 108 para 228 produções."
 */
// [226] mostrar = 1 quando o usuário usou -g.
void tira_unitarias(int mostrar) {
    // [227] Dois laços para passar pela matriz inteira...
    for (int a = 0; a < nsimb; a++) {
        // [228] ...linha por linha, coluna por coluna...
        for (int b = 0; b < nsimb; b++) {
            // [229] ...e zerar o fecho.
            fecho[a][b] = 0;
        } // fim: for (int b = 0; b < nsimb; b++)
    } // fim: for (int a = 0; a < nsimb; a++)

    // [233] Procura as produções unitárias.
    for (int p = 0; p < nprod; p++) {
        // [234] Tamanho 1 e o símbolo é variável: é uma produção A -> B. Marca que A chega em B.
        if (tam[p] == 1 && !terminal[dir[p][0]]) fecho[esq[p]][dir[p][0]] = 1;
    } // fim: for (int p = 0; p < nprod; p++)

    // [237] k é o símbolo do MEIO do caminho (algoritmo de Warshall, fecho transitivo).
    for (int k = 0; k < nsimb; k++) {
        // [238] a é de onde sai.
        for (int a = 0; a < nsimb; a++) {
            // [239] b é aonde quer chegar.
            for (int b = 0; b < nsimb; b++) {
                // [240] Se a chega em k e k chega em b, então a chega em b. Ex.: Expr ->
                //      ExprSimples -> Termo, logo Expr chega em Termo.
                if (fecho[a][k] && fecho[k][b]) fecho[a][b] = 1;
            } // fim: for (int b = 0; b < nsimb; b++)
        } // fim: for (int a = 0; a < nsimb; a++)
    } // fim: for (int k = 0; k < nsimb; k++)

    // [245] Para cada símbolo...
    for (int a = 0; a < nsimb; a++) {
        // [246] ...tira ele mesmo do próprio fecho. Não adianta copiar de si mesmo.
        fecho[a][a] = 0;
    } // fim: for (int a = 0; a < nsimb; a++)

    // [249] Guarda a gramática antiga na cópia e começa a montar a nova.
    copia_producoes();

    // [251] Primeiro, as produções antigas...
    for (int p = 0; p < nprod2; p++) {
        // [252] ...menos as unitárias, que são justamente as excluídas...
        if (tam2[p] == 1 && !terminal[dir2[p][0]]) continue;
        // [253] ...são mantidas como estavam.
        add_producao(esq2[p], dir2[p], tam2[p]);
    } // fim: for (int p = 0; p < nprod2; p++)

    // [256] Agora, para cada variável a...
    for (int a = 0; a < nsimb; a++) {
        // [257] ...e cada símbolo b...
        for (int b = 0; b < nsimb; b++) {
            // [258] ...que esteja no fecho de a (se não está, pula)...
            if (!fecho[a][b]) continue;
            // [259] ...procura as produções de b...
            for (int p = 0; p < nprod2; p++) {
                // [260] ...que não sejam unitárias...
                if (esq2[p] == b && !(tam2[p] == 1 && !terminal[dir2[p][0]])) {
                    // [261] ...e dá para a também. Ex.: Fator -> num_int vira também Expr ->
                    //      num_int.
                    add_producao(a, dir2[p], tam2[p]);
                } // fim: if (esq2[p] == b && !(tam2[p] == 1 && !terminal[dir2[p][0]])
            } // fim: for (int p = 0; p < nprod2; p++)
        } // fim: for (int b = 0; b < nsimb; b++)
    } // fim: for (int a = 0; a < nsimb; a++)

    // [267] Só para mostrar (-g).
    if (mostrar) {
        // [268] Título do passo na tela.
        printf("PASSO 2 - EXCLUSAO DAS PRODUCOES A -> B\n");
        // [269] Para cada símbolo...
        for (int a = 0; a < nsimb; a++) {
            // [270] ...supõe que o fecho é vazio...
            int tem = 0;
            // [271] ...procura alguém no fecho...
            for (int b = 0; b < nsimb; b++) {
                // [272] ...e anota se achou.
                if (fecho[a][b]) tem = 1;
            } // fim: for (int b = 0; b < nsimb; b++)
            // [274] Só mostra quem tem fecho não vazio.
            if (tem) {
                // [275] Ex. de saída: FECHO-Expr = ...
                printf("  FECHO-%s = ", simbolos[a]);
                // [276] ...{ExprSimples, Termo, Fator}.
                imprime_conjunto(fecho[a]);
                // [277] Pula de linha.
                printf("\n");
            } // fim: if (tem)
        } // fim: for (int a = 0; a < nsimb; a++)
        // [280] Mostra a gramática depois deste passo: 37 variáveis e 228 produções.
        imprime_gramatica();
    } // fim: if (mostrar)
} // fim: void tira_unitarias(int mostrar)

/*
 * FUNÇÃO tira_inuteis - PASSO 3: exclusão dos símbolos inúteis
 *
 * Um símbolo é útil se passa nos DOIS testes:
 *    1) gera alguma sequência só de terminais   (vetor gera)
 *    2) é alcançado a partir de Programa        (vetor atinge)
 *
 * EXEMPLO REAL: saem SecaoVar, DeclProc, DeclFunc, Atribuicao, Chamada, CmdIf, CmdWhile,
 * CmdFor e CmdRepeat. Elas só apareciam em produções unitárias, como Cmd -> CmdIf. Depois do
 * passo 2, Cmd já tem as produções delas e ninguém mais as usa.
 *
 * PERGUNTA PROVÁVEL: "Então o if saiu da linguagem?" Não. Saiu só o NOME CmdIf. As produções
 * do if estão em Cmd.
 *
 * PARA FALAR: "Este passo vem por último porque os anteriores criam símbolos inúteis."
 */
// [284] mostrar = 1 quando o usuário usou -g.
void tira_inuteis(int mostrar) {
    // [285] gera[i] = 1 se o símbolo i consegue virar uma sequência só de terminais.
    int gera[MAX_SIMB] = {0};
    // [286] atinge[i] = 1 se o símbolo i pode aparecer em uma derivação que começa em Programa.
    int atinge[MAX_SIMB] = {0};
    // [287] tinha[i] = 1 se i tinha produção antes deste passo. Só serve para mostrar quem saiu.
    int tinha[MAX_SIMB] = {0};

    // [289] Para cada símbolo...
    for (int i = 0; i < nsimb; i++) {
        // [290] ...todo terminal já é uma sequência de terminais: é o ponto de partida.
        if (terminal[i]) gera[i] = 1;
    } // fim: for (int i = 0; i < nsimb; i++)
    // [292] Para cada produção...
    for (int p = 0; p < nprod; p++) {
        // [293] ...anota que o lado esquerdo tinha produção.
        tinha[esq[p]] = 1;
    } // fim: for (int p = 0; p < nprod; p++)

    // [296] TESTE 1 - quem gera terminais. De novo um ponto fixo.
    int mudou = 1;
    // [297] Repete até não descobrir mais nada.
    while (mudou) {
        // [298] Nesta rodada ainda não mudou nada.
        mudou = 0;
        // [299] Testa cada produção.
        for (int p = 0; p < nprod; p++) {
            // [300] O lado esquerdo já foi marcado: pula.
            if (gera[esq[p]]) continue;
            // [301] Supõe que todos os símbolos da direita geram terminais.
            int todos = 1;
            // [302] Confere um por um.
            for (int j = 0; j < tam[p]; j++) {
                // [303] Um que não gera já estraga a produção.
                if (!gera[dir[p][j]]) todos = 0;
            } // fim: for (int j = 0; j < tam[p]; j++)
            // [305] Todos geram?
            if (todos) {
                // [306] Então o lado esquerdo também gera.
                gera[esq[p]] = 1;
                // [307] Houve novidade: faz outra rodada.
                mudou = 1;
            } // fim: if (todos)
        } // fim: for (int p = 0; p < nprod; p++)
    } // fim: while (mudou)

    // [312] TESTE 2 - quem é alcançado. Começa por Programa, que é o símbolo 0.
    atinge[0] = 1;
    // [313] Para entrar no while.
    mudou = 1;
    // [314] Repete até não alcançar mais ninguém.
    while (mudou) {
        // [315] Nesta rodada ainda não mudou nada.
        mudou = 0;
        // [316] Olha cada produção...
        for (int p = 0; p < nprod; p++) {
            // [317] ...cujo lado esquerdo já foi alcançado (senão pula).
            if (!atinge[esq[p]]) continue;
            // [318] Todos os símbolos da direita...
            for (int j = 0; j < tam[p]; j++) {
                // [319] ...que ainda não foram alcançados...
                if (!atinge[dir[p][j]]) {
                    // [320] ...passam a ser.
                    atinge[dir[p][j]] = 1;
                    // [321] Houve novidade: faz outra rodada.
                    mudou = 1;
                } // fim: if (!atinge[dir[p][j]])
            } // fim: for (int j = 0; j < tam[p]; j++)
        } // fim: for (int p = 0; p < nprod; p++)
    } // fim: while (mudou)

    // [327] Guarda a gramática antiga na cópia e começa a montar a nova.
    copia_producoes();

    // [329] Para cada produção antiga...
    for (int p = 0; p < nprod2; p++) {
        // [330] ...o lado esquerdo precisa passar nos DOIS testes...
        int ok = gera[esq2[p]] && atinge[esq2[p]];
        // [331] ...e cada símbolo da direita...
        for (int j = 0; j < tam2[p]; j++) {
            // [332] ...precisa gerar terminais.
            if (!gera[dir2[p][j]]) ok = 0;
        } // fim: for (int j = 0; j < tam2[p]; j++)
        // [334] Só fica quem passou em tudo.
        if (ok) add_producao(esq2[p], dir2[p], tam2[p]);
    } // fim: for (int p = 0; p < nprod2; p++)

    // [337] Só para mostrar (-g).
    if (mostrar) {
        // [338] Conjunto das variáveis retiradas.
        int tirou[MAX_SIMB] = {0};
        // [339] Para cada símbolo...
        for (int i = 0; i < nsimb; i++) {
            // [340] ...se tinha produção e não passou nos dois testes, foi retirado.
            if (tinha[i] && !(gera[i] && atinge[i])) tirou[i] = 1;
        } // fim: for (int i = 0; i < nsimb; i++)
        // [342] Título do passo na tela.
        printf("PASSO 3 - EXCLUSAO DOS SIMBOLOS INUTEIS\n");
        // [343] Começa a linha das retiradas.
        printf("  variaveis retiradas = ");
        // [344] Mostra as 9 variáveis retiradas.
        imprime_conjunto(tirou);
        // [345] Pula de linha.
        printf("\n");
        // [346] Mostra a gramática depois deste passo: 28 variáveis e 204 produções.
        imprime_gramatica();
    } // fim: if (mostrar)
} // fim: void tira_inuteis(int mostrar)

/*
 * FUNÇÃO variavel_do_terminal - cria a variável T(a) com a produção T(a) -> a
 *
 * Na FNC, produção de tamanho 2 só pode ter VARIÁVEIS. Então o terminal ; é trocado pela
 * variável T(;), que só gera o ponto e vírgula.
 */
// [350] t = número do terminal. Devolve o número da variável T(t).
int variavel_do_terminal(int t) {
    // [351] Espaço para montar o nome.
    char nome[30];
    // [352] Monta o nome. Para o terminal ; fica "T(;)".
    snprintf(nome, sizeof(nome), "T(%s)", simbolos[t]);

    // [354] Anota quantos símbolos havia antes.
    int antes = nsimb;
    // [355] Procura T(;). Se não existe, cadastra.
    int v = busca_simbolo(nome);
    // [356] O total aumentou? Então a variável acabou de ser criada.
    if (nsimb > antes) {
        // [357] Marca como auxiliar, para não aparecer na árvore.
        auxiliar[v] = 1;
        // [358] Lado direito com um símbolo só: o próprio terminal.
        int d[1] = {t};
        // [359] Guarda T(;) -> ;
        add_producao(v, d, 1);
    } // fim: if (nsimb > antes)
    // [361] Devolve o número da variável.
    return v;
} // fim: int variavel_do_terminal(int t)

/*
 * FUNÇÃO acha_ou_cria - devolve uma variável auxiliar C que gera o par b c
 *
 * Se já existe uma auxiliar com esse par, reaproveita. Se não existe, cria C1, C2, C3...
 * O reaproveitamento deixou 67 variáveis C no total.
 */
// [364] b e c são os dois símbolos que a auxiliar precisa gerar.
int acha_ou_cria(int b, int c) {
    // [365] Procura entre as produções da gramática nova...
    for (int p = 0; p < nprod; p++) {
        // [366] ...uma variável auxiliar cujo lado direito seja exatamente b c. Achou:
        //      reaproveita. Variável que não é auxiliar não serve, porque pode ter outras
        //      produções.
        if (auxiliar[esq[p]] && tam[p] == 2 && dir[p][0] == b && dir[p][1] == c) return esq[p];
    } // fim: for (int p = 0; p < nprod; p++)

    // [369] Não achou. Vai criar: espaço para o nome.
    char nome[30];
    // [370] Próximo número.
    ncascata++;
    // [371] Monta o nome, por exemplo "C5".
    snprintf(nome, sizeof(nome), "C%d", ncascata);

    // [373] Cadastra o símbolo.
    int v = busca_simbolo(nome);
    // [374] Marca como auxiliar.
    auxiliar[v] = 1;
    // [375] Monta o lado direito b c...
    int d[2] = {b, c};
    // [376] ...e guarda, por exemplo C5 -> T(:) C4.
    add_producao(v, d, 2);
    // [377] Devolve o número da auxiliar.
    return v;
} // fim: int acha_ou_cria(int b, int c)

/*
 * FUNÇÃO converte_fnc - PASSO 4: Forma Normal de Chomsky
 *
 * Na FNC toda produção é  A -> B C  (duas variáveis)  ou  A -> a  (um terminal).
 *
 * EXEMPLO REAL:  DeclVar -> ListaId : Tipo ;
 *    1) terminais viram variáveis:  DeclVar -> ListaId T(:) Tipo T(;)
 *    2) junta o último par:         C4 -> Tipo T(;)     fica  DeclVar -> ListaId T(:) C4
 *    3) junta de novo:              C5 -> T(:) C4       fica  DeclVar -> ListaId C5
 *    Agora o lado direito tem 2 variáveis: está na FNC.
 *
 * PARA FALAR: "O CYK divide cada trecho em duas partes. Por isso precisa que toda produção
 * tenha exatamente duas variáveis ou um terminal."
 */
// [380] mostrar = 1 quando o usuário usou -g.
void converte_fnc(int mostrar) {
    // [381] Guarda a gramática antiga na cópia e começa a montar a nova.
    copia_producoes();

    // [383] Para cada produção antiga...
    for (int p = 0; p < nprod2; p++) {
        // [384] ...usa um vetor temporário que pode ser modificado.
        int d[MAX_DIR];
        // [385] n = tamanho do lado direito.
        int n = tam2[p];

        // [387] Percorre o lado direito.
        for (int j = 0; j < n; j++) {
            // [388] Copia o símbolo.
            d[j] = dir2[p][j];
            // [389] Produção com 2 ou mais símbolos não pode ter terminal: troca ; por T(;).
            //      Produção A -> a (n = 1) já está na FNC e fica como está.
            if (n >= 2 && terminal[d[j]]) d[j] = variavel_do_terminal(d[j]);
        } // fim: for (int j = 0; j < n; j++)

        // [392] Enquanto houver mais de 2 símbolos...
        while (n > 2) {
            // [393] ...junta os DOIS ÚLTIMOS em uma variável auxiliar C, que ocupa o lugar do
            //      penúltimo...
            d[n-2] = acha_ou_cria(d[n-2], d[n-1]);
            // [394] ...e o lado direito fica um símbolo menor.
            n--;
        } // fim: while (n > 2)

        // [397] Agora n é 1 ou 2: guarda a produção na FNC.
        add_producao(esq2[p], d, n);
    } // fim: for (int p = 0; p < nprod2; p++)

    // [400] Só para mostrar (-g).
    if (mostrar) {
        // [401] Título do passo na tela.
        printf("PASSO 4 - FORMA NORMAL DE CHOMSKY\n");
        // [402] Mostra a gramática final: 118 variáveis e 294 produções.
        imprime_gramatica();
    } // fim: if (mostrar)
} // fim: void converte_fnc(int mostrar)
