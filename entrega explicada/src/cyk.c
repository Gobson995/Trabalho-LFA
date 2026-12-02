/*
 * O QUADRO DE ENCAIXES: V[r][s] diz quais variáveis geram o trecho que começa em r e mede s tokens.
 * Metáfora: cada célula é uma caixa com etiquetas dos nomes que conseguem montar aquele trecho.
 * Caixas pequenas são resolvidas primeiro; duas caixas menores ajudam a preencher uma maior.
 * A árvore explica UM encaixe encontrado. Não executa o Pascal nem verifica tipos.
 */

#include <stdio.h> // [original L1] Ferramentas de entrada/saída: FILE, fopen, fgets, fclose e printf.
#include <stdlib.h> // [original L2] Ferramentas de memória e encerramento: malloc/calloc/realloc/free e exit.
#include <string.h> // [original L3] Ferramentas de texto: strcmp compara, strcpy copia, strtok separa em pedaços.
#include <time.h> // [original L4] Relógio de CPU para medir o trabalho do CYK.
#include "gramatica.h" // [original L5] Lê as declarações do cadastro, das fichas e das funções implementadas em gramatica.c.
#include "cyk.h" // [original L6] Lê as declarações da entrada em tokens e das funções do CYK.

int palavra[MAX_TOKENS]; // [original L8] Entrada traduzida em códigos. palavra[i] é o código do terminal do token i, não uma palavra de texto.
char lexema[MAX_TOKENS][100]; // [original L9] Texto original de cada token, para a árvore e os erros. Ex.: código id, mas lexema contador.
int ntokens = 0; // [original L10] Quantidade de tokens lidos do Pascal, compartilhada com main e diagnóstico.
long combinacoes = 0; // [original L11] Conta todas as divisões (s,r,k) visitadas pelos três laços do CYK.
long combinacoes_uteis = 0; // [original L12] Conta divisões cujas duas células tinham ao menos uma variável.
double tempo = 0; // [original L13] Tempo medido somente no preenchimento CYK, em milissegundos.

char *tabela; // [original L15] Endereço do grande quadro de etiquetas 0/1. Cada célula tem uma etiqueta por símbolo.
char *ocupada; // [original L16] Atalho: uma etiqueta por célula informa se existe alguma variável nela.

char *celula(int r, int s) { // [original L18] Recebe início r e tamanho s da subsequência. Devolve o começo dessa célula no quadro linear.
    long pos = (long)(s - 1) * ntokens + (r - 1); // [original L19] Transforma dois índices (começando em 1) numa posição linear. Reserva uma grade n por n.
    return tabela + pos * nsimb; // [original L20] Cada célula ocupa nsimb bytes; avança até o início da célula pedida.
} // [original L21] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

int tem_algo(int r, int s) { // [original L23] Consulta só a etiqueta rápida da célula; evita testar regras quando ela está vazia.
    return ocupada[(s - 1) * ntokens + (r - 1)]; // [original L24] Entrega 1 se a célula já contém algum símbolo, ou 0 se ninguém foi marcado.
} // [original L25] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void marca(int r, int s, int a) { // [original L27] Marca que a variável de código a gera o trecho de início r e tamanho s.
    celula(r, s)[a] = 1; // [original L28] ENTRE em celula e volte: liga a etiqueta de a dentro dessa célula.
    ocupada[(s - 1) * ntokens + (r - 1)] = 1; // [original L29] Atualiza também o atalho: esta célula deixou de estar vazia.
} // [original L30] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void imprime_celula(int r, int s) { // [original L32] Abre a célula e mostra os nomes cujas etiquetas estão ligadas.
    int primeiro = 1; // [original L33] Ainda não imprimiu nenhum nome; evita vírgula antes do primeiro.
    printf("{"); // [original L34] Abre visualmente o conjunto na saída.
    for (int a = 0; a < nsimb; a++) { // [original L35] Percorre os códigos do cadastro, de zero até o último nome existente.
        if (celula(r, s)[a]) { // [original L36] O símbolo a está marcado como membro desta célula?
            if (!primeiro) printf(", "); // [original L37] Já imprimiu um nome? Acrescenta vírgula antes do próximo.
            printf("%s", simbolos[a]); // [original L38] Troca o código a pelo nome legível do cadastro e imprime.
            primeiro = 0; // [original L39] Marca que o primeiro nome já apareceu.
        } // [original L40] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L41] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    printf("}"); // [original L42] Fecha visualmente o conjunto na saída.
} // [original L43] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

int cyk(int mostrar) { // [original L45] Decisão principal: constrói o quadro e devolve 1 se Programa gera a entrada inteira.
    int n = ntokens; // [original L46] Apelido local para o comprimento da entrada em TOKENS, não em caracteres.
    tabela = calloc((long)n * n * nsimb, 1); // [original L47] Pede n*n*nsimb bytes e zera as etiquetas. A parte útil da grade é triangular.
    ocupada = calloc((long)n * n, 1); // [original L48] Reserva e zera a grade de ocupação rápida: uma etiqueta para cada célula.
    if (tabela == NULL || ocupada == NULL) { // [original L49] Se alguma reserva de memória falhou, não podemos preencher o quadro.
        printf("Sem memoria para a tabela\n"); // [original L50] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        exit(2); // [original L51] Encerra o programa inteiro, inclusive se estivermos dentro de uma função auxiliar.
    } // [original L52] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    clock_t inicio = clock(); // [original L54] Anota o relógio de CPU antes de começar o algoritmo.

    for (int r = 1; r <= n; r++) { // [original L56] Percorre os tokens para montar a base: os trechos de comprimento 1.
        for (int p = 0; p < nprod; p++) { // [original L57] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (tam[p] == 1 && dir[p][0] == palavra[r-1]) marca(r, 1, esq[p]); // [original L58] Se a regra é A -> este token, ENTRE em marca e inclua A em V[r][1]. r-1 acessa o vetor que começa em 0.
        } // [original L59] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (mostrar) { // [original L60] Só mostra detalhes se o interruptor de exibição foi ligado.
            printf("V[%d][1] = ", r); // [original L61] Escreve os índices da célula antes de mostrar seu conjunto de nomes.
            imprime_celula(r, 1); // [original L62] Mostra as variáveis que geram somente o token da posição r.
            printf("   (%s)\n", simbolos[palavra[r-1]]); // [original L63] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        } // [original L64] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L65] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int s = 2; s <= n; s++) { // [original L67] Monta trechos de tamanho 2, depois 3, até n; os trechos menores já estão prontos.
        for (int r = 1; r <= n - s + 1; r++) { // [original L68] Experimenta cada início onde um trecho de tamanho s ainda cabe na entrada.
            for (int k = 1; k <= s - 1; k++) { // [original L69] Divide o trecho em dois pedaços não vazios: esquerda com k tokens, direita com s-k.
                combinacoes++; // [original L70] Conta uma divisão examinada, mesmo que seja impossível combiná-la.

                if (mostrar) { // [original L72] Só mostra detalhes se o interruptor de exibição foi ligado.
                    printf("s=%d r=%d k=%d: B em V[%d][%d] = ", s, r, k, r, k); // [original L73] Mostra a divisão atual: comprimento s, início r e tamanho k do lado esquerdo.
                    imprime_celula(r, k); // [original L74] Mostra o conjunto de variáveis que geram o pedaço esquerdo.
                    printf(", C em V[%d][%d] = ", r + k, s - k); // [original L75] Escreve os índices da célula antes de mostrar seu conjunto de nomes.
                    imprime_celula(r + k, s - k); // [original L76] Mostra o conjunto de variáveis que geram o pedaço direito, logo após os k tokens.
                    printf("\n"); // [original L77] Pula uma linha apenas na saída; não mexe no arquivo de entrada.
                } // [original L78] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

                if (!tem_algo(r, k) || !tem_algo(r + k, s - k)) continue; // [original L80] Se algum pedaço é vazio de variáveis, nenhuma regra A -> B C vai encaixar; tenta o próximo k.
                combinacoes_uteis++; // [original L81] As duas células tinham algo; conta como divisão potencialmente útil, ainda sem garantir um encaixe.

                for (int p = 0; p < nprod; p++) { // [original L83] Examina uma ficha de produção por rodada, entre as regras atuais.
                    if (tam[p] != 2) continue; // [original L84] Nesta fase só servem fichas A -> B C, com exatamente dois símbolos à direita.
                    if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1]]) { // [original L85] B gera o pedaço esquerdo E C gera o direito? Consulta as etiquetas usando os códigos da regra p.
                        marca(r, s, esq[p]); // [original L86] ENTRE em marca: se B e C encaixam, a esquerda A gera o trecho inteiro e entra em V[r][s].
                        if (mostrar) { // [original L87] Só mostra detalhes se o interruptor de exibição foi ligado.
                            printf("    %s -> %s %s\n", simbolos[esq[p]], simbolos[dir[p][0]], simbolos[dir[p][1]]); // [original L88] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
                        } // [original L89] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
                    } // [original L90] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
                } // [original L91] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } // [original L92] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (mostrar) { // [original L93] Só mostra detalhes se o interruptor de exibição foi ligado.
                printf("V[%d][%d] = ", r, s); // [original L94] Escreve os índices da célula antes de mostrar seu conjunto de nomes.
                imprime_celula(r, s); // [original L95] Mostra o resultado do trecho inteiro após tentar suas divisões.
                printf("\n\n"); // [original L96] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
            } // [original L97] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L98] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L99] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    tempo = 1000.0 * (clock() - inicio) / CLOCKS_PER_SEC; // [original L101] Converte os ticks de CPU gastos em milissegundos; com -p inclui o trabalho de impressão dentro do laço.

    return celula(1, n)[0]; // [original L103] Decide: a etiqueta de Programa (código 0) está ligada na célula da entrada inteira?
} // [original L104] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void recuo(int nivel) { // [original L106] Ajuda a desenhar a árvore: cada nível imprime dois espaços antes do texto.
    for (int i = 0; i < nivel; i++) { // [original L107] Repete uma vez por nível de profundidade da árvore.
        printf("  "); // [original L108] Imprime dois espaços para desenhar o recuo de um nível.
    } // [original L109] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L110] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void imprime_arvore(int a, int r, int s, int nivel) { // [original L112] Explica uma derivação de a para este trecho; pode chamar a si mesma para desenhar os filhos.
    int nivel_filhos = nivel; // [original L113] Começa com o mesmo recuo; só aumenta quando o pai realmente aparece na impressão.

    if (!auxiliar[a]) { // [original L115] Variáveis da FNC ficam invisíveis; só mostra nomes não marcados como auxiliares.
        recuo(nivel); // [original L116] Imprime espaços à esquerda do pai, para mostrar sua profundidade.
        printf("%s\n", simbolos[a]); // [original L117] Mostra o nome da variável pai nesta derivação.
        nivel_filhos = nivel + 1; // [original L118] Os filhos de um pai visível aparecem um nível mais para dentro.
    } // [original L119] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (s == 1) { // [original L121] Chegou a um token só: a folha da árvore, não há divisão em dois filhos.
        char *nome = simbolos[palavra[r-1]]; // [original L122] Consulta o nome do terminal dessa posição da entrada.
        recuo(nivel_filhos); // [original L123] Alinha a folha ou os filhos abaixo do pai visível.
        if (strcmp(nome, "id") == 0 || strcmp(nome, "num_int") == 0 || strcmp(nome, "num_real") == 0 || strcmp(nome, "texto") == 0) { // [original L124] Categorias genéricas precisam do texto original para mostrar qual nome, número ou string apareceu.
            printf("%s  %s\n", nome, lexema[r-1]); // [original L125] Exemplo de folha: id contador, ou num_int 42.
        } else { // [original L126] Se a condição anterior não aconteceu, executa esta alternativa.
            printf("%s\n", nome); // [original L127] Palavras e símbolos já identificam o token; mostra por exemplo begin ou ;.
        } // [original L128] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        return; // [original L129] Termina esta chamada; ao desenhar um ramo, devolve o controle à chamada do pai.
    } // [original L130] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int k = 1; k <= s - 1; k++) { // [original L132] Divide o trecho em dois pedaços não vazios: esquerda com k tokens, direita com s-k.
        for (int p = 0; p < nprod; p++) { // [original L133] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (esq[p] != a || tam[p] != 2) continue; // [original L134] Procura só fichas cujo pai é a e que possuem os dois filhos necessários.
            if (celula(r, k)[dir[p][0]] && celula(r + k, s - k)[dir[p][1]]) { // [original L135] B gera o pedaço esquerdo E C gera o direito? Consulta as etiquetas usando os códigos da regra p.
                imprime_arvore(dir[p][0], r, k, nivel_filhos); // [original L136] ENTRE novamente nesta função para desenhar o filho esquerdo B e seu trecho.
                imprime_arvore(dir[p][1], r + k, s - k, nivel_filhos); // [original L137] Depois de voltar do esquerdo, ENTRE para desenhar o filho direito C e seu trecho.
                return; // [original L138] Termina esta chamada; ao desenhar um ramo, devolve o controle à chamada do pai.
            } // [original L139] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L140] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L141] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L142] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void libera_cyk(void) { // [original L144] Desmonta o quadro quando ele já não será consultado pela árvore.
    free(tabela); // [original L145] Devolve ao sistema o bloco do quadro completo.
    free(ocupada); // [original L146] Devolve o bloco das etiquetas rápidas de ocupação.
    tabela = NULL; // [original L147] Limpa o ponteiro para não manter endereço de memória já liberada.
    ocupada = NULL; // [original L148] Limpa também o endereço da grade rápida.
} // [original L149] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
