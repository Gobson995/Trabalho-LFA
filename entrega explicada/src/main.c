/*
 * main.c - O MAESTRO DO PROGRAMA (leia este arquivo primeiro)
 *
 * Este arquivo não reconhece nada sozinho. Ele chama as etapas na ordem certa:
 *
 *   1. le as opções -g -p -a e o nome do arquivo .pas
 *   2. lê gramatica.txt e converte para a Forma Normal de Chomsky  (gramatica.c)
 *   3. lê o .pas token por token                                   (flex, lex.yy.c)
 *   4. roda o CYK sobre a sequência de tokens                      (cyk.c)
 *   5. se aceitou: imprime a árvore, se -a foi pedido              (cyk.c)
 *      se rejeitou: mostra onde está o erro                        (diagnostico.c)
 *
 * Como ler os comentários: o número entre colchetes, como [38], é a linha do mesmo
 * código em ENTREGA/src/main.c. O comentário explica a linha que vem logo ABAIXO dele.
 */

// [1] Biblioteca de entrada e saída: printf, fopen, fclose e o tipo FILE.
#include <stdio.h>
// [2] Biblioteca de textos: strcmp (compara), strcpy e strncpy (copiam).
#include <string.h>
// [3] Só para usar tolower, que transforma uma letra em minúscula.
#include <ctype.h>
// [4] Números dos tipos de token (T_PALAVRA, T_ID...) que o léxico devolve.
#include "tokens.h"
// [5] Variáveis e funções da gramática, que estão implementadas em gramatica.c.
#include "gramatica.h"
// [6] Variáveis e funções do CYK, que estão implementadas em cyk.c.
#include "cyk.h"
// [7] Função de diagnóstico de erro, que está em diagnostico.c.
#include "diagnostico.h"

// [9] extern = "esta variável existe em outro arquivo". yyin é o arquivo que o flex lê (está em
//      lex.yy.c).
extern FILE *yyin;
// [10] yytext é o texto exato do último token lido. Ex.: "begin" ou "x".
extern char *yytext;
// [11] yylineno é a linha atual do .pas. O flex conta sozinho por causa do %option yylineno.
extern int yylineno;
// [12] yylex é a função gerada pelo flex: cada chamada devolve o próximo token (ou 0 no fim do
//      arquivo).
int yylex(void);
// [13] yylex_destroy libera a memória interna do flex.
int yylex_destroy(void);

/*
 * FUNÇÃO main - ponto de entrada
 *
 * VALOR QUE DEVOLVE: 0 = arquivo aceito, 1 = arquivo rejeitado, 2 = erro de uso (sem arquivo,
 * arquivo que não abre, tokens demais). O make test usa esses números para conferir os testes.
 *
 * PARA FALAR: "O main junta as etapas: prepara a gramática, transforma o arquivo em tokens,
 * roda o CYK e mostra o resultado."
 */
// [15] argc = quantos textos foram digitados no comando. argv = esses textos. Em "./main -a
//      x.pas", argc = 3.
int main (int argc, char *argv[]){

    // [17] Vira 1 se o usuário digitar -g (mostrar a conversão da gramática).
    int mostrar_gramatica = 0;
    // [18] Vira 1 se o usuário digitar -p (mostrar o CYK passo a passo).
    int passo_a_passo = 0;
    // [19] Vira 1 se o usuário digitar -a (mostrar a árvore de derivação).
    int mostrar_arvore = 0;
    // [20] Nome do arquivo .pas. Começa NULL, que quer dizer "ainda não informado".
    char *arquivo = NULL;
    // [21] linhas[i] = em que linha do .pas estava o token i. Só serve para a mensagem de erro.
    int linhas[MAX_TOKENS];

    // [23] Percorre o que foi digitado. Começa em 1 porque argv[0] é o próprio nome do programa.
    for(int i = 1; i < argc; i++){
        // [24] strcmp devolve 0 quando os textos são IGUAIS. Se for "-g", liga a opção.
        if(strcmp(argv[i], "-g") == 0) mostrar_gramatica = 1;
        // [25] Se for "-p", liga o passo a passo.
        else if(strcmp(argv[i], "-p") == 0) passo_a_passo = 1;
        // [26] Se for "-a", liga a árvore.
        else if(strcmp(argv[i], "-a") == 0) mostrar_arvore = 1;
        // [27] Qualquer outro texto é tratado como o nome do arquivo.
        else arquivo = argv[i];
    } // fim: for(int i = 1; i < argc; i++)

    // [30] Ninguém informou arquivo?
    if(arquivo == NULL){
        // [31] Então mostra como o programa deve ser usado...
        printf("Uso: main [-g] [-p] [-a] arquivo.pas\n");
        // [32] ...explica a opção -g...
        printf("  -g  mostra a conversao da gramatica para a FNC\n");
        // [33] ...explica a opção -p...
        printf("  -p  mostra o CYK passo a passo\n");
        // [34] ...explica a opção -a...
        printf("  -a  mostra a arvore de derivacao\n");
        // [35] ...e termina com código 2 (erro de uso, não é rejeição da linguagem).
        return 2;
    } // fim: if(arquivo == NULL)

    // [38] ETAPA 1: lê as 92 produções de gramatica.txt para a memória. (vá para gramatica.c,
    //      le_gramatica)
    le_gramatica("gramatica.txt");

    // [40] Com -g, mostra a gramática como foi escrita, antes de qualquer transformação.
    if(mostrar_gramatica){
        // [41] Título que aparece na tela.
        printf("GRAMATICA ORIGINAL\n");
        // [42] Imprime as 37 variáveis e 92 produções originais.
        imprime_gramatica();
    } // fim: if(mostrar_gramatica)

    // [45] ETAPA 2a: tira as produções vazias (A -> &). De 92 para 108 produções.
    tira_vazias(mostrar_gramatica);
    // [46] ETAPA 2b: tira as produções unitárias (A -> B). De 108 para 228 produções.
    tira_unitarias(mostrar_gramatica);
    // [47] ETAPA 2c: tira os símbolos inúteis. De 37 para 28 variáveis e de 228 para 204
    //      produções.
    tira_inuteis(mostrar_gramatica);
    // [48] ETAPA 2d: converte para a FNC, que o CYK exige. Fica com 118 variáveis e 294 produções.
    //      A conversão acontece SEMPRE; o -g só decide se ela aparece na tela.
    converte_fnc(mostrar_gramatica);

    // [50] ETAPA 3: abre o .pas para leitura e entrega ao flex, guardando em yyin.
    yyin = fopen(arquivo, "r");

    // [52] fopen devolve NULL quando não consegue abrir (nome errado, por exemplo).
    if(yyin == NULL){
        // [53] Avisa qual arquivo não abriu.
        printf("Nao foi possivel abrir %s\n", arquivo);
        // [54] Termina com 2: é erro de operação, não rejeição.
        return 2;
    } // fim: if(yyin == NULL)

    // [57] Título da lista de tokens na tela.
    printf("ANALISE LEXICA\n");
    // [58] Pede o PRIMEIRO token ao flex.
    int token = yylex();
    // [59] Repete enquanto houver token. O flex devolve 0 no fim do arquivo.
    while(token != 0){

        // [61] T_ERRO = o flex achou um caractere que não existe na linguagem, como @.
        if(token == T_ERRO){
            // [62] Mostra a linha e o caractere errado.
            printf("\nErro lexico na linha %d: '%s' nao pertence a linguagem\n", yylineno, yytext);
            // [63] ERRO LÉXICO: rejeita aqui mesmo, o CYK nem chega a rodar.
            printf("REJEITADA\n");
            // [64] Fecha o arquivo .pas. Tem que ser ANTES do yylex_destroy, que zera o yyin.
            fclose(yyin);
            // [65] Libera a memória do flex.
            yylex_destroy();
            // [66] Termina com 1 = rejeitado.
            return 1;
        } // fim: if(token == T_ERRO)

        // [69] nome = nome do TERMINAL da gramática que corresponde a este token.
        char nome[30];
        // [70] Palavra reservada (begin, if, integer...): o terminal é a própria palavra, em
        //      minúsculas.
        if(token == T_PALAVRA){
            // [71] Posição da letra que está sendo copiada.
            int i;
            // [72] Copia letra por letra em minúscula, até o fim do texto. Assim BEGIN vira
            //      "begin", igual na gramática.
            for(i = 0; yytext[i] != '\0'; i++) nome[i] = tolower(yytext[i]);
            // [73] Todo texto em C termina com '\0'. Sem isso o C não saberia onde a palavra
            //      acaba.
            nome[i] = '\0';
        } // fim: if(token == T_PALAVRA)

        // [76] Símbolo (; := + ...): o terminal é o próprio símbolo.
        if(token == T_SIMBOLO) strcpy(nome, yytext);
        // [77] Identificador: qualquer nome (x, soma, var1) vira o terminal "id". Para a sintaxe,
        //      tanto faz qual é o nome.
        if(token == T_ID) strcpy(nome, "id");
        // [78] Número inteiro: 10 vira "num_int".
        if(token == T_INTEIRO) strcpy(nome, "num_int");
        // [79] Número real: 0.75 vira "num_real".
        if(token == T_REAL) strcpy(nome, "num_real");
        // [80] Texto entre apóstrofos: 'oi' vira "texto".
        if(token == T_TEXTO) strcpy(nome, "texto");

        // [82] Já tem 2000 tokens guardados? Não cabe mais.
        if(ntokens == MAX_TOKENS){

            // [84] Avisa o limite.
            printf("Arquivo muito grande\n");
            // [85] Fecha o arquivo (antes do yylex_destroy).
            fclose(yyin);
            // [86] Libera a memória do flex.
            yylex_destroy();
            // [87] Termina com 2: o limite é do programa, não da linguagem.
            return 2;

        } // fim: if(ntokens == MAX_TOKENS)

        // [91] Guarda o CÓDIGO do terminal. É este vetor palavra[] que o CYK vai reconhecer: é o w
        //      da teoria.
        palavra[ntokens] = busca_simbolo(nome);
        // [92] Guarda o texto original (até 99 letras), para a árvore mostrar "id  x" e não só
        //      "id".
        strncpy(lexema[ntokens], yytext, 99);
        // [93] Guarda a linha deste token, para a mensagem de erro.
        linhas[ntokens] = yylineno;
        // [94] Mostra na tela: número do token, linha, terminal e texto original. Ex.: "1  linha 1
        //      id  x".
        printf("  %3d  linha %3d  %-10s %s\n", ntokens + 1, yylineno, nome, yytext);
        // [95] Um token a mais guardado.
        ntokens++;

        // [97] Pede o PRÓXIMO token e volta para o while.
        token = yylex();
    } // fim: while(token != 0)

    // [100] Guarda a última linha do arquivo antes de desmontar o flex. Serve para "fim do arquivo
    //      inesperado".
    int linha_fim = yylineno;
    // [101] Fecha o .pas. Vem ANTES do yylex_destroy, porque ele coloca NULL em yyin.
    fclose(yyin);
    // [102] Libera a memória do flex.
    yylex_destroy();

    // [104] Arquivo vazio, ou só com espaços e comentários?
    if(ntokens == 0){

        // [106] A palavra vazia não pertence à linguagem, porque Programa não é anulável.
        printf("Arquivo vazio\nREJEITADA\n");
        // [107] Mostra com o que um programa poderia começar.
        diagnostico_sintatico(linhas, linha_fim);
        // [108] Termina com 1 = rejeitado.
        return 1;

    } // fim: if(ntokens == 0)

    // [112] Título da etapa do CYK.
    printf("\nALGORITMO CYK\n");
    // [113] ETAPA 4: roda o CYK. Devolve 1 se a sequência de tokens pertence à linguagem e 0 se
    //      não pertence.
    int aceita = cyk(passo_a_passo);
    // [114] Resumo. Ex. real do teste do professor: 72 tokens, 62196 combinações, 481 com as duas
    //      células preenchidas.
    printf("%d tokens, %ld combinacoes (s, r, k), %ld com as duas celulas preenchidas, %.1f ms\n", ntokens, combinacoes, combinacoes_uteis, tempo);

    // [116] O CYK aceitou?
    if(aceita){
        // [117] Programa está na célula V[1][n], a que representa a entrada INTEIRA. Por isso
        //      aceita.
        printf("ACEITA: Programa pertence a V[1][%d]\n", ntokens);
    } // fim: if(aceita)
    // [119] O CYK rejeitou.
    else{
        // [120] Programa NÃO está em V[1][n].
        printf("REJEITADA: Programa nao pertence a V[1][%d]\n", ntokens);
        // [121] A tabela não será mais usada: libera a memória.
        libera_cyk();
        // [122] ETAPA 5: roda o Earley só para mostrar ONDE a entrada parou de fazer sentido. Não
        //      muda a decisão.
        diagnostico_sintatico(linhas, linha_fim);
        // [123] Termina com 1 = rejeitado.
        return 1;
    } // fim: else

    // [126] Só chega aqui se foi aceito. Com -a, mostra a árvore.
    if(mostrar_arvore){
        // [127] Título da árvore.
        printf("\nARVORE DE DERIVACAO\n");
        // [128] Começa no símbolo 0 (Programa), no token 1, cobrindo os ntokens tokens, com recuo
        //      0.
        imprime_arvore(0, 1, ntokens, 0);
    } // fim: if(mostrar_arvore)

    // [131] Libera a memória da tabela do CYK.
    libera_cyk();

    // [133] Termina com 0 = aceito.
    return 0;
} // fim: int main (int argc, char *argv[])
