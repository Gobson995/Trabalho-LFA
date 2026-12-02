/*
 * O COORDENADOR: recebe o pedido, carrega as regras, chama o léxico e o CYK.
 * Leia em ordem. Quando aparecer ENTRE, siga a função indicada e volte à linha da chamada.
 * Os comentários [original Lx] usam a numeração da cópia de ENTREGA no momento deste estudo.
 */

#include <stdio.h> // [original L1] Ferramentas de entrada/saída: FILE, fopen, fgets, fclose e printf.
#include <string.h> // [original L2] Ferramentas de texto: strcmp compara, strcpy copia, strtok separa em pedaços.
#include <ctype.h> // [original L3] Ferramenta tolower: converte uma letra para minúscula.
#include "tokens.h" // [original L4] Lê as declarações dos números de categorias devolvidas pelo léxico.
#include "gramatica.h" // [original L5] Lê as declarações do cadastro, das fichas e das funções implementadas em gramatica.c.
#include "cyk.h" // [original L6] Lê as declarações da entrada em tokens e das funções do CYK.
#include "diagnostico.h" // [original L7] Lê a declaração da função de diagnóstico complementar.

extern FILE *yyin; // [original L9] O arquivo lido pelo analisador existe em lex.yy.c; extern apenas o declara aqui.
extern char *yytext; // [original L10] Texto reconhecido pelo último yylex; aponta para o conteúdo controlado pelo FLEX.
extern int yylineno; // [original L11] Número de linha atualizado pelo analisador gerado pelo FLEX.
int yylex(void); // [original L12] Declara a função gerada pelo FLEX; só executa quando aparece uma chamada yylex().
int yylex_destroy(void); // [original L13] Declara a função de limpeza dos recursos internos do analisador.

int main (int argc, char *argv[]){ // [original L15] O coordenador começa aqui. argc conta os textos do comando; argv guarda cada texto.

    int mostrar_gramatica = 0; // [original L17] Interruptor -g desligado: 0 = não mostrar; 1 = mostrar as regras e suas transformações.
    int passo_a_passo = 0; // [original L18] Interruptor -p desligado: controla a explicação de cada passo do CYK.
    int mostrar_arvore = 0; // [original L19] Interruptor -a desligado: controla a impressão de uma árvore da entrada aceita.
    char *arquivo = NULL; // [original L20] Etiqueta ainda vazia para o nome do arquivo Pascal; não cria nem abre arquivo.
    int linhas[MAX_TOKENS]; // [original L21] Caderno: linhas[i] guardará a linha de origem do token i, para o diagnóstico.

    for(int i = 1; i < argc; i++){ // [original L23] Percorre os textos digitados; começa em 1 porque argv[0] é o nome do executável.
        if(strcmp(argv[i], "-g") == 0) mostrar_gramatica = 1; // [original L24] Se o texto é -g, liga o interruptor da gramática; strcmp retorna 0 para textos iguais.
        else if(strcmp(argv[i], "-p") == 0) passo_a_passo = 1; // [original L25] Se o texto é -p, liga os detalhes do CYK.
        else if(strcmp(argv[i], "-a") == 0) mostrar_arvore = 1; // [original L26] Se o texto é -a, pede também a árvore.
        else arquivo = argv[i]; // [original L27] Guarda este texto como nome do arquivo; se houver vários nomes, fica o último.
    } // [original L28] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if(arquivo == NULL){ // [original L30] Se a etiqueta do arquivo ficou vazia, falta informar o que será analisado.
        printf("Uso: main [-g] [-p] [-a] arquivo.pas\n"); // [original L31] Explica como escrever o comando caso o usuário não tenha informado arquivo.
        printf("  -g  mostra a conversao da gramatica para a FNC\n"); // [original L32] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        printf("  -p  mostra o CYK passo a passo\n"); // [original L33] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        printf("  -a  mostra a arvore de derivacao\n"); // [original L34] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        return 2; // [original L35] Encerra por problema de uso, limite ou abertura de arquivo, não por uma frase Pascal inválida.
    } // [original L36] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    le_gramatica("gramatica.txt"); // [original L38] ENTRE em gramatica.c > le_gramatica: carrega as fichas de regras. Ao retornar, continue aqui.

    if(mostrar_gramatica){ // [original L40] Só abre esta vitrine se -g foi solicitado; as regras são carregadas mesmo sem -g.
        printf("GRAMATICA ORIGINAL\n"); // [original L41] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        imprime_gramatica(); // [original L42] ENTRE em gramatica.c > imprime_gramatica: exibe as regras atualmente na memória.
    } // [original L43] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    tira_vazias(mostrar_gramatica); // [original L45] ENTRE em gramatica.c > tira_vazias: cria alternativas sem os símbolos que podem desaparecer.
    tira_unitarias(mostrar_gramatica); // [original L46] ENTRE em gramatica.c > tira_unitarias: resolve atalhos A -> B copiando regras úteis.
    tira_inuteis(mostrar_gramatica); // [original L47] ENTRE em gramatica.c > tira_inuteis: retira fichas que não ajudam a gerar uma entrada.
    converte_fnc(mostrar_gramatica); // [original L48] ENTRE em gramatica.c > converte_fnc: divide receitas longas em pares para o CYK.

    yyin = fopen(arquivo, "r"); // [original L50] Abre o Pascal para leitura e entrega ao léxico por yyin; não é o arquivo da gramática.

    if(yyin == NULL){ // [original L52] Se a abertura do Pascal falhou, entra no tratamento de erro.
        printf("Nao foi possivel abrir %s\n", arquivo); // [original L53] Informa qual arquivo não pôde ser aberto.
        return 2; // [original L54] Encerra por problema de uso, limite ou abertura de arquivo, não por uma frase Pascal inválida.
    } // [original L55] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    printf("ANALISE LEXICA\n"); // [original L57] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
    int token = yylex(); // [original L58] ENTRE no analisador gerado em lex.yy.c: lê o primeiro token segundo pascal.l.
    while(token != 0){ // [original L59] Processa um token por rodada; 0 é o sinal de fim do arquivo, não um token comum.

        if(token == T_ERRO){ // [original L61] O porteiro léxico encontrou um caractere não reconhecido; rejeita antes do CYK.
            printf("\nErro lexico na linha %d: '%s' nao pertence a linguagem\n", yylineno, yytext); // [original L62] Mostra a linha e o texto que o léxico devolveu como erro.
            printf("REJEITADA\n"); // [original L63] Mostra a rejeição na tela; esta impressão não decide o resultado sozinha.
            yylex_destroy(); // [original L64] Libera a memória interna do analisador FLEX; não fecha o FILE aberto pelo main.
            fclose(yyin); // [original L65] Fecha o arquivo Pascal que abrimos para leitura.
            return 1; // [original L66] Encerra o programa avisando ao terminal: entrada rejeitada.
        } // [original L67] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        char nome[30]; // [original L69] Etiqueta para o terminal da gramática que representará este token.
        if(token == T_PALAVRA){ // [original L70] Uma palavra reservada mantém seu nome, por exemplo begin.
            int i; // [original L71] Contador de letras da palavra, diferente do contador de argumentos lá do início.
            for(i = 0; yytext[i] != '\0'; i++) nome[i] = tolower(yytext[i]); // [original L72] Copia letra por letra em minúsculas; o laço termina no marcador de fim do texto.
            nome[i] = '\0'; // [original L73] Coloca o marcador de fim da palavra copiada; não é o caractere '0'.
        } // [original L74] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        if(token == T_SIMBOLO) strcpy(nome, yytext); // [original L76] Pontuação mantém seu texto: := continua :=, e ; continua ;.
        if(token == T_ID) strcpy(nome, "id"); // [original L77] Qualquer nome de variável vira a categoria id; o nome original será guardado separadamente.
        if(token == T_INTEIRO) strcpy(nome, "num_int"); // [original L78] Exemplo: 42 vira o terminal num_int.
        if(token == T_REAL) strcpy(nome, "num_real"); // [original L79] Exemplo: 0.75 vira o terminal num_real.
        if(token == T_TEXTO) strcpy(nome, "texto"); // [original L80] Uma string entre apóstrofos vira o terminal texto.

        if(ntokens == MAX_TOKENS){ // [original L82] Evita escrever além do caderno de tokens, cujo limite é 2000.

            printf("Arquivo muito grande\n"); // [original L84] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
            yylex_destroy(); // [original L85] Libera a memória interna do analisador FLEX; não fecha o FILE aberto pelo main.
            fclose(yyin); // [original L86] Fecha o arquivo Pascal que abrimos para leitura.
            return 2; // [original L87] Encerra por problema de uso, limite ou abertura de arquivo, não por uma frase Pascal inválida.

        } // [original L89] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        palavra[ntokens] = busca_simbolo(nome); // [original L91] ENTRE em gramatica.c > busca_simbolo: palavra[] guarda o código numérico deste terminal.
        strncpy(lexema[ntokens], yytext, 99); // [original L92] Guarda até 99 caracteres do texto original para mostrar depois; o vetor global começou zerado.
        linhas[ntokens] = yylineno; // [original L93] Anota a linha que o FLEX informou para este token.
        printf("  %3d  linha %3d  %-10s %s\n", ntokens + 1, yylineno, nome, yytext); // [original L94] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        ntokens++; // [original L95] Conta o token que acabou de ser guardado; a próxima posição livre muda.

        token = yylex(); // [original L97] Pede o próximo token. Depois volta à condição do while, sem reler o primeiro token.
    } // [original L98] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    int linha_fim = yylineno; // [original L100] Guarda a linha do fim do arquivo antes de desmontar o léxico.
    yylex_destroy(); // [original L101] Libera a memória interna do analisador FLEX; não fecha o FILE aberto pelo main.
    fclose(yyin); // [original L102] Fecha o arquivo Pascal que abrimos para leitura.

    if(ntokens == 0){ // [original L104] Nenhum token chegou: arquivo vazio ou contendo apenas comentários/espaços.

        printf("Arquivo vazio\nREJEITADA\n"); // [original L106] Mostra a rejeição na tela; esta impressão não decide o resultado sozinha.
        diagnostico_sintatico(linhas, linha_fim); // [original L107] ENTRE em diagnostico.c: procura onde a leitura sintática parou e as continuações possíveis.
        return 1; // [original L108] Encerra o programa avisando ao terminal: entrada rejeitada.

    } // [original L110] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    printf("\nALGORITMO CYK\n"); // [original L112] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
    int aceita = cyk(passo_a_passo); // [original L113] ENTRE em cyk.c > cyk: decide pela tabela se Programa gera a sequência inteira.
    printf("%d tokens, %ld combinacoes (s, r, k), %ld com as duas celulas preenchidas, %.1f ms\n", ntokens, combinacoes, combinacoes_uteis, tempo); // [original L114] Mostra quantidade de tokens, contagens e tempo; não altera os dados do algoritmo.

    if(aceita){ // [original L116] Valor diferente de 0 significa que o símbolo inicial foi encontrado na célula final.
        printf("ACEITA: Programa pertence a V[1][%d]\n", ntokens); // [original L117] Mostra a aceitação que já foi decidida pelo algoritmo.
    }  // [original L118] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    else{ // [original L119] Executa o caminho contrário ao if anterior.
        printf("REJEITADA: Programa nao pertence a V[1][%d]\n", ntokens); // [original L120] Mostra a rejeição na tela; esta impressão não decide o resultado sozinha.
        libera_cyk(); // [original L121] ENTRE em cyk.c > libera_cyk: devolve a memória da tabela ao sistema.
        diagnostico_sintatico(linhas, linha_fim); // [original L122] ENTRE em diagnostico.c: procura onde a leitura sintática parou e as continuações possíveis.
        return 1; // [original L123] Encerra o programa avisando ao terminal: entrada rejeitada.
    } // [original L124] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if(mostrar_arvore){ // [original L126] A entrada já foi aceita; imprime a árvore somente quando -a foi solicitado.
        printf("\nARVORE DE DERIVACAO\n"); // [original L127] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        imprime_arvore(0, 1, ntokens, 0); // [original L128] ENTRE em cyk.c: começa em Programa (código 0), token 1, entrada inteira e recuo 0.
    } // [original L129] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    libera_cyk(); // [original L131] ENTRE em cyk.c > libera_cyk: devolve a memória da tabela ao sistema.

    return 0; // [original L133] O coordenador termina avisando ao terminal: entrada aceita.
} // [original L134] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
