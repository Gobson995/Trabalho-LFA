/*
 * O CADASTRO E AS FICHAS DE REGRAS.
 * Cadastro: simbolos[código] = nome. nsimb = quantidade de nomes, NÃO o código da esquerda.
 * Ficha p: esq[p] = esquerda, tam[p] = quantidade à direita, dir[p][j] = cada código da direita.
 * Na leitura: a = esquerda atual; d = bandeja temporária da direita; n = quantos códigos há em d.
 * Comece em le_gramatica; entre em busca_simbolo e add_producao quando forem chamadas.
 * Abaixo cada linha executável tem uma explicação e sua linha original.
 */

#include <stdio.h> // [original L1] Ferramentas de entrada/saída: FILE, fopen, fgets, fclose e printf.
#include <stdlib.h> // [original L2] Ferramentas de memória e encerramento: malloc/calloc/realloc/free e exit.
#include <string.h> // [original L3] Ferramentas de texto: strcmp compara, strcpy copia, strtok separa em pedaços.
#include "gramatica.h" // [original L4] Lê as declarações do cadastro, das fichas e das funções implementadas em gramatica.c.

char simbolos[MAX_SIMB][30]; // [original L6] Cadastro de nomes. Ex.: simbolos[0] = Programa. A posição é o código; cada nome ocupa até 30 bytes.
int terminal[MAX_SIMB]; // [original L7] Etiqueta por código: 1 = terminal, como begin; 0 = não terminal, como Bloco.
int auxiliar[MAX_SIMB]; // [original L8] Etiqueta por código: 1 = símbolo criado para FNC, escondido na impressão da árvore.
int nsimb = 0; // [original L9] Quantidade de nomes no cadastro; global, permanece entre chamadas de busca_simbolo.

int esq[MAX_PROD]; // [original L11] Fichas de regras: esq[p] é o código à esquerda da regra p.
int tam[MAX_PROD]; // [original L12] tam[p] conta símbolos do lado direito da regra p; zero significa palavra vazia.
int dir[MAX_PROD][MAX_DIR]; // [original L13] dir[p][j] é o código do símbolo j à direita da regra p.
int nprod = 0; // [original L14] Número de regras guardadas; também indica a próxima ficha livre.

int esq2[MAX_PROD]; // [original L16] Cópia de trabalho dos lados esquerdos antes de reconstruir as regras.
int tam2[MAX_PROD]; // [original L17] Cópia dos tamanhos antigos, para não perder as fichas durante uma transformação.
int dir2[MAX_PROD][MAX_DIR]; // [original L18] Cópia dos lados direitos antigos.
int nprod2 = 0; // [original L19] Quantidade de regras na cópia de trabalho.

int fecho[MAX_SIMB][MAX_SIMB]; // [original L21] Mapa de atalhos: fecho[a][b] = 1 quando a chega a b usando regras unitárias.
int ncascata = 0; // [original L22] Contador para batizar auxiliares C1, C2, C3...

int busca_simbolo(char nome[]){ // [original L24] Recebe UM nome e devolve SEU código; procura primeiro e cadastra apenas se for novo.

    for(int i = 0; i < nsimb; i++){ // [original L26] Examina cada nome já cadastrado; com nsimb = 0, não executa nenhuma rodada.
        if(strcmp(simbolos[i], nome) == 0) return i; // [original L27] Achou texto igual: devolve a posição i e sai da função; não duplica o nome.
    } // [original L28] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if(nsimb == MAX_SIMB){ // [original L30] Verifica se o cadastro chegou à capacidade máxima.
        printf("Simbolos demais na gramatica\n"); // [original L31] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        exit(2); // [original L32] Encerra o programa inteiro, inclusive se estivermos dentro de uma função auxiliar.
    } // [original L33] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    strcpy(simbolos[nsimb], nome); // [original L35] Copia o nome para a próxima posição livre. Primeira chamada: simbolos[0] = Programa.
    terminal[nsimb] = !(nome[0] >= 'A' && nome[0] <= 'Z'); // [original L36] Primeira letra maiúscula? É não terminal (0). O ! inverte o teste de maiúscula.
    auxiliar[nsimb] = 0; // [original L37] Um nome recém-cadastrado começa marcado como não auxiliar.
    nsimb++; // [original L38] Aumenta a quantidade de nomes. O código recém-criado é a posição anterior ao incremento.
    return nsimb - 1; // [original L39] Devolve o índice cadastrado. Se nsimb passou a 1, devolve 0. Retorna à linha da chamada.
} // [original L40] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void add_producao(int a, int d[], int n) { // [original L42] Recebe esquerda a, lista direita d e tamanho n. Guarda uma ficha se ainda não existir igual.
    for (int p = 0; p < nprod; p++) { // [original L43] Examina uma ficha de produção por rodada, entre as regras atuais.
        if (esq[p] != a || tam[p] != n) continue; // [original L44] Esquerda ou tamanho diferentes? Esta ficha não é cópia da nova; passe à próxima.
        int igual = 1; // [original L45] Começa supondo que os lados direitos são iguais; qualquer diferença derruba a hipótese.
        for (int j = 0; j < n; j++) { // [original L46] Percorre apenas as primeiras n posições válidas do lado direito.
            if (dir[p][j] != d[j]) igual = 0; // [original L47] Compara a posição j da ficha antiga com a nova e registra se encontrou diferença.
        } // [original L48] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (igual) return; // [original L49] Já existe uma regra idêntica: termina a função sem acrescentar outra.
    } // [original L50] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (nprod == MAX_PROD) { // [original L52] Não há espaço para outra ficha? Avisa e encerra com erro.
        printf("Producoes demais na gramatica\n"); // [original L53] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        exit(2); // [original L54] Encerra o programa inteiro, inclusive se estivermos dentro de uma função auxiliar.
    } // [original L55] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    esq[nprod] = a; // [original L57] Guarda a esquerda na próxima ficha. Ex.: esq[0] = 0 significa Programa.
    tam[nprod] = n; // [original L58] Guarda quantos códigos existem à direita. Ex.: 2 em Programa -> Cabecalho Corpo.
    for (int j = 0; j < n; j++) { // [original L59] Percorre apenas as primeiras n posições válidas do lado direito.
        dir[nprod][j] = d[j]; // [original L60] Copia um código do vetor temporário d para o lado direito da ficha permanente.
    } // [original L61] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    nprod++; // [original L62] Conta a regra recém-guardada e muda a posição da próxima ficha livre.
} // [original L63] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void copia_producoes() { // [original L65] Copia todas as fichas atuais para os vetores com sufixo 2 e esvazia o contador principal.
    nprod2 = nprod; // [original L66] Lembra quantas fichas antigas serão lidas durante a transformação.
    for (int p = 0; p < nprod; p++) { // [original L67] Examina uma ficha de produção por rodada, entre as regras atuais.
        esq2[p] = esq[p]; // [original L68] Copia o lado esquerdo da ficha p.
        tam2[p] = tam[p]; // [original L69] Copia o comprimento do lado direito da ficha p.
        for (int j = 0; j < tam[p]; j++) { // [original L70] Percorre os símbolos do lado direito da produção p.
            dir2[p][j] = dir[p][j]; // [original L71] Copia cada código do lado direito da ficha p.
        } // [original L72] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L73] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    nprod = 0; // [original L74] Reabre o arquivo de fichas principais desde a posição zero. A cópia antiga continua nos vetores 2.
} // [original L75] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void le_gramatica(char arquivo[]){ // [original L77] Entrada da leitura. main passa o nome gramatica.txt; esta função não lê o Pascal.

    FILE *f = fopen(arquivo, "r"); // [original L79] Abre o arquivo cujo nome foi recebido; r significa leitura.

    if(f == NULL){ // [original L81] Se a abertura falhou, não há arquivo para ler.
        printf("Nao foi possivel abrir %s\n", arquivo); // [original L82] Informa qual arquivo não pôde ser aberto.
        exit(2); // [original L83] Encerra o programa inteiro, inclusive se estivermos dentro de uma função auxiliar.
    } // [original L84] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    char linha[500]; // [original L86] Bancada temporária: uma linha de até 499 caracteres mais o fim de texto; não são 500 linhas.
    int a = -1; // [original L87] Etiqueta do lado esquerdo atual. -1 significa que nenhum foi lido ainda; não é contador.

    while(fgets(linha, 500, f) != NULL){ // [original L89] Lê uma linha por rodada, substituindo a bancada linha; sai no fim do arquivo ou erro de leitura.

        char *palavra = strtok(linha, " \t\r\n"); // [original L91] Começa a dividir a linha por espaços/tabulações/quebras. Primeiro pedaço real: Programa.
        if(palavra == NULL) continue; // [original L92] Linha sem pedaços, por exemplo em branco: passa à próxima leitura do arquivo.

        if(strcmp(palavra, "|") != 0){ // [original L94] Se não começa com |, esta linha apresenta um novo lado esquerdo. Se começa com |, reutiliza a.
            a = busca_simbolo(palavra); // [original L95] ENTRE em busca_simbolo acima; ao voltar, a recebe o código da esquerda. Primeira vez: a = 0.
            strtok(NULL, " \t\r\n"); // [original L96] Continua na mesma linha e consome a seta ->. Não guarda o resultado: pula a seta.
        } // [original L97] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        int d[MAX_DIR]; // [original L99] Bandeja temporária dos códigos do lado direito; só as primeiras n posições serão usadas.
        int n = 0; // [original L100] Quantidade de códigos na bandeja d. Ainda não há nenhum.

        palavra = strtok(NULL, " \t\r\n"); // [original L102] Pega o próximo pedaço da MESMA linha. NULL manda continuar; ao acabar, devolve NULL.
        while (palavra != NULL){ // [original L103] Processa um pedaço da direita por rodada. Não volta ao começo do texto.
            if(strcmp(palavra, "|") == 0) { // [original L104] A barra encerra uma alternativa. Ex.: acabamos de montar Cabecalho Corpo.
                add_producao(a, d, n); // [original L105] ENTRE em add_producao: fotografa a bandeja numa ficha. No | salva a alternativa; após o laço salva a última.
                n = 0; // [original L106] Esvazia a contagem da bandeja para montar outra alternativa; a esquerda a NÃO muda.
            } else if (strcmp(palavra, "&") != 0) { // [original L107] Se não é | nem &, é um nome de símbolo. & representa vazio e não ocupa uma posição.
                d[n] = busca_simbolo(palavra); // [original L108] ENTRE em busca_simbolo. Ao voltar, põe o código obtido na próxima posição da bandeja.
                n++; // [original L109] Conta o símbolo que acabou de entrar em d e avança a próxima posição livre.
            } // [original L110] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            palavra = strtok(NULL, " \t\r\n"); // [original L111] Pega o próximo pedaço da MESMA linha. NULL manda continuar; ao acabar, devolve NULL.
        } // [original L112] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        add_producao(a, d, n); // [original L113] ENTRE em add_producao: fotografa a bandeja numa ficha. No | salva a alternativa; após o laço salva a última.
    } // [original L114] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    fclose(f); // [original L116] Fecha o arquivo de regras. Ao terminar esta função, volta ao main com o cadastro e as fichas preenchidos.
} // [original L117] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

int conta_variaveis() { // [original L119] Conta nomes que aparecem à esquerda de pelo menos uma regra; não conta todos os terminais.
    int cont = 0; // [original L120] Contador local das variáveis encontradas.
    for (int a = 0; a < nsimb; a++) { // [original L121] Percorre os códigos do cadastro, de zero até o último nome existente.
        for (int p = 0; p < nprod; p++) { // [original L122] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (esq[p] == a) { // [original L123] A ficha p tem o símbolo a como lado esquerdo?
                cont++; // [original L124] Achou uma variável com regra: conta uma vez.
                break; // [original L125] Encerra só o laço mais próximo, para não contar o mesmo nome outra vez.
            } // [original L126] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L127] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L128] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    return cont; // [original L129] Devolve a quantidade de variáveis contadas.
} // [original L130] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void imprime_gramatica() { // [original L132] Mostra as fichas por nome, reunindo alternativas da mesma esquerda com |.
    for (int a = 0; a < nsimb; a++) { // [original L133] Percorre os códigos do cadastro, de zero até o último nome existente.
        int primeira = 1; // [original L134] Ainda não imprimiu nenhuma regra desta esquerda.
        for (int p = 0; p < nprod; p++) { // [original L135] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (esq[p] != a) continue; // [original L136] Esta ficha pertence a outra esquerda; pule para a próxima.

            if (primeira) printf("  %s ->", simbolos[a]); // [original L138] Na primeira regra desta esquerda, escreve o nome e a seta.
            else printf(" |"); // [original L139] Nas alternativas seguintes, escreve somente a barra.
            primeira = 0; // [original L140] Marca que a primeira alternativa já foi mostrada.

            for (int j = 0; j < tam[p]; j++) { // [original L142] Percorre os símbolos do lado direito da produção p.
                printf(" %s", simbolos[dir[p][j]]); // [original L143] Pega o código na ficha e consulta o cadastro para imprimir o nome correspondente.
            } // [original L144] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (tam[p] == 0) printf(" &"); // [original L145] Nenhum símbolo à direita: imprime & para representar vazio.
        } // [original L146] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (!primeira) printf("\n"); // [original L147] Se mostrou alguma alternativa, termina essa linha de saída.
    } // [original L148] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    printf("  (%d variaveis, %d producoes)\n\n", conta_variaveis(), nprod); // [original L149] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
} // [original L150] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void imprime_conjunto(int marca[]) { // [original L152] Recebe etiquetas 0/1 e mostra os nomes cujas posições estão marcadas com 1.
    int primeiro = 1; // [original L153] Controle de pontuação: o primeiro nome não precisa de vírgula antes.
    printf("{"); // [original L154] Abre visualmente o conjunto na saída.
    for (int i = 0; i < nsimb; i++) { // [original L155] Visita cada símbolo cadastrado uma vez.
        if (marca[i]) { // [original L156] Esta posição foi marcada? Só então mostra o nome.
            if (!primeiro) printf(", "); // [original L157] Já mostrou algum nome? Se sim, separa o próximo por vírgula.
            printf("%s", simbolos[i]); // [original L158] Mostra o nome que corresponde ao código i.
            primeiro = 0; // [original L159] A partir de agora os próximos nomes precisam de separador.
        } // [original L160] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L161] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    printf("}"); // [original L162] Fecha visualmente o conjunto na saída.
} // [original L163] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void tira_vazias(int mostrar) { // [original L165] Descobre símbolos capazes de virar vazio e cria combinações omitindo suas ocorrências.
    int anulavel[MAX_SIMB] = {0}; // [original L166] Lista de etiquetas inicialmente zeradas: anulavel[a] = 1 significa que a pode desaparecer.
    int mudou = 1; // [original L167] Liga uma primeira rodada de descobertas.

    while (mudou) { // [original L169] Repete enquanto a rodada anterior descobriu novas etiquetas; é um cálculo até estabilizar.
        mudou = 0; // [original L170] Começa a rodada supondo que nada novo será encontrado.
        for (int p = 0; p < nprod; p++) { // [original L171] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (anulavel[esq[p]]) continue; // [original L172] Já sabemos que essa esquerda gera vazio; não precisamos descobri-la de novo.
            int todos = 1; // [original L173] Supõe que todos os símbolos da direita têm a propriedade; um contraexemplo basta para negar.
            for (int j = 0; j < tam[p]; j++) { // [original L174] Percorre os símbolos do lado direito da produção p.
                if (!anulavel[dir[p][j]]) todos = 0; // [original L175] Se algum símbolo da direita não é anulável, esta regra ainda não prova que a esquerda é.
            } // [original L176] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (todos) { // [original L177] Todos os símbolos satisfazem a condição. Uma direita vazia também satisfaz, pois não houve contraexemplo.
                anulavel[esq[p]] = 1; // [original L178] Registra que a esquerda pode gerar vazio.
                mudou = 1; // [original L179] Houve uma descoberta; será preciso outra rodada para propagar a informação.
            } // [original L180] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L181] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L182] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    copia_producoes(); // [original L184] ENTRE em copia_producoes: guarda as regras antigas nos vetores 2 e reinicia as fichas principais.

    for (int p = 0; p < nprod2; p++) { // [original L186] Examina as fichas antigas da cópia de trabalho; as novas são montadas separadamente.
        if (tam2[p] == 0) continue; // [original L187] Não copia diretamente as regras vazias antigas; vai construir alternativas não vazias.

        int pos[MAX_DIR]; // [original L189] Anota em quais posições da direita existem símbolos anuláveis.
        int k = 0; // [original L190] Quantidade de ocorrências anuláveis encontradas nesta regra.
        for (int j = 0; j < tam2[p]; j++) { // [original L191] Percorre os símbolos do lado direito da ficha antiga p.
            if (anulavel[dir2[p][j]]) { // [original L192] O símbolo na posição j pode desaparecer?
                pos[k] = j; // [original L193] Anota a posição j, não o código do símbolo.
                k++; // [original L194] Conta mais uma ocorrência que pode ser retirada.
            } // [original L195] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L196] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        for (int mascara = 0; mascara < (1 << k); mascara++) { // [original L198] Enumera as 2^k escolhas de manter/retirar ocorrências. Cada bit funciona como um interruptor.
            int d[MAX_DIR]; // [original L199] Bandeja temporária dos códigos do lado direito; só as primeiras n posições serão usadas.
            int n = 0; // [original L200] Quantidade de códigos na bandeja d. Ainda não há nenhum.
            for (int j = 0; j < tam2[p]; j++) { // [original L201] Percorre os símbolos do lado direito da ficha antiga p.
                int tira = 0; // [original L202] Para este símbolo, começa com a decisão de manter.
                for (int b = 0; b < k; b++) { // [original L203] Consulta cada ocorrência anulável e seu interruptor na máscara.
                    if (pos[b] == j && (mascara & (1 << b))) tira = 1; // [original L204] Se j é aquela ocorrência e o bit está ligado, decide retirar esse símbolo nesta alternativa.
                } // [original L205] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
                if (!tira) { // [original L206] Símbolo mantido: coloca seu código na bandeja da nova alternativa.
                    d[n] = dir2[p][j]; // [original L207] Copia o código antigo para a bandeja que está sendo montada.
                    n++; // [original L208] Conta o símbolo que acabou de entrar em d e avança a próxima posição livre.
                } // [original L209] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } // [original L210] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (n > 0) add_producao(esq2[p], d, n); // [original L211] ENTRE em add_producao: guarda só alternativas não vazias e elimina duplicatas.
        } // [original L212] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L213] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (anulavel[0]) add_producao(0, NULL, 0); // [original L215] Preservaria o vazio do símbolo inicial. Na gramática desta entrega Programa NÃO é anulável.

    if (mostrar) { // [original L217] A transformação já foi feita. Este bloco só mostra a explicação se -g foi pedido.
        printf("PASSO 1 - EXCLUSAO DAS PRODUCOES VAZIAS\n"); // [original L218] Identifica na tela a transformação que acabou de ser realizada.
        printf("  Ve = "); // [original L219] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        imprime_conjunto(anulavel); // [original L220] Mostra os nomes que foram descobertos como anuláveis.
        printf("\n"); // [original L221] Pula uma linha apenas na saída; não mexe no arquivo de entrada.
        imprime_gramatica(); // [original L222] ENTRE em imprime_gramatica: mostra o estado das fichas após esta transformação.
    } // [original L223] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L224] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void tira_unitarias(int mostrar) { // [original L226] Resolve atalhos A -> B entre variáveis; preserva A -> terminal.
    for (int a = 0; a < nsimb; a++) { // [original L227] Percorre os códigos do cadastro, de zero até o último nome existente.
        for (int b = 0; b < nsimb; b++) { // [original L228] Percorre um segundo código do cadastro, para examinar pares de símbolos.
            fecho[a][b] = 0; // [original L229] Limpa a etiqueta de alcance unitário entre a e b.
        } // [original L230] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L231] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int p = 0; p < nprod; p++) { // [original L233] Examina uma ficha de produção por rodada, entre as regras atuais.
        if (tam[p] == 1 && !terminal[dir[p][0]]) fecho[esq[p]][dir[p][0]] = 1; // [original L234] Uma direita de tamanho 1 que é não terminal é um atalho; registra esse caminho direto.
    } // [original L235] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int k = 0; k < nsimb; k++) { // [original L237] Experimenta cada símbolo como ponte intermediária entre a e b.
        for (int a = 0; a < nsimb; a++) { // [original L238] Percorre os códigos do cadastro, de zero até o último nome existente.
            for (int b = 0; b < nsimb; b++) { // [original L239] Percorre um segundo código do cadastro, para examinar pares de símbolos.
                if (fecho[a][k] && fecho[k][b]) fecho[a][b] = 1; // [original L240] Se a chega a k e k chega a b, então a chega a b; inclui caminhos indiretos.
            } // [original L241] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L242] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L243] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int a = 0; a < nsimb; a++) { // [original L245] Percorre os códigos do cadastro, de zero até o último nome existente.
        fecho[a][a] = 0; // [original L246] Não precisamos copiar as próprias regras de a para a.
    } // [original L247] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    copia_producoes(); // [original L249] ENTRE em copia_producoes: guarda as regras antigas nos vetores 2 e reinicia as fichas principais.

    for (int p = 0; p < nprod2; p++) { // [original L251] Examina as fichas antigas da cópia de trabalho; as novas são montadas separadamente.
        if (tam2[p] == 1 && !terminal[dir2[p][0]]) continue; // [original L252] Não recopia os atalhos unitários antigos para a gramática nova.
        add_producao(esq2[p], dir2[p], tam2[p]); // [original L253] ENTRE em add_producao: mantém esta ficha antiga, que passou nos filtros.
    } // [original L254] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    for (int a = 0; a < nsimb; a++) { // [original L256] Percorre os códigos do cadastro, de zero até o último nome existente.
        for (int b = 0; b < nsimb; b++) { // [original L257] Percorre um segundo código do cadastro, para examinar pares de símbolos.
            if (!fecho[a][b]) continue; // [original L258] Não existe atalho de a para b? Não há nada de b para herdar por este par.
            for (int p = 0; p < nprod2; p++) { // [original L259] Examina as fichas antigas da cópia de trabalho; as novas são montadas separadamente.
                if (esq2[p] == b && !(tam2[p] == 1 && !terminal[dir2[p][0]])) { // [original L260] Seleciona as regras de b que não são outros atalhos unitários.
                    add_producao(a, dir2[p], tam2[p]); // [original L261] Guarda a mesma direita com esquerda a: a herda o que b gera sem usar o atalho.
                } // [original L262] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } // [original L263] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L264] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L265] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (mostrar) { // [original L267] A transformação já foi feita. Este bloco só mostra a explicação se -g foi pedido.
        printf("PASSO 2 - EXCLUSAO DAS PRODUCOES A -> B\n"); // [original L268] Identifica na tela a transformação que acabou de ser realizada.
        for (int a = 0; a < nsimb; a++) { // [original L269] Percorre os códigos do cadastro, de zero até o último nome existente.
            int tem = 0; // [original L270] Começa supondo que esse fecho não contém outros símbolos.
            for (int b = 0; b < nsimb; b++) { // [original L271] Percorre um segundo código do cadastro, para examinar pares de símbolos.
                if (fecho[a][b]) tem = 1; // [original L272] Encontrou ao menos um símbolo no fecho; haverá algo para imprimir.
            } // [original L273] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (tem) { // [original L274] Só mostra fechos que possuem algum alcance.
                printf("  FECHO-%s = ", simbolos[a]); // [original L275] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
                imprime_conjunto(fecho[a]); // [original L276] Mostra os nomes alcançados a partir de a por regras unitárias.
                printf("\n"); // [original L277] Pula uma linha apenas na saída; não mexe no arquivo de entrada.
            } // [original L278] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L279] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        imprime_gramatica(); // [original L280] ENTRE em imprime_gramatica: mostra o estado das fichas após esta transformação.
    } // [original L281] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L282] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void tira_inuteis(int mostrar) { // [original L284] Descobre quem gera terminais e quem é alcançado do início; filtra as fichas.
    int gera[MAX_SIMB] = {0}; // [original L285] Etiqueta: 1 se este símbolo consegue gerar uma sequência formada só por terminais.
    int atinge[MAX_SIMB] = {0}; // [original L286] Etiqueta: 1 se este nome é alcançável a partir de Programa.
    int tinha[MAX_SIMB] = {0}; // [original L287] Lembra quais nomes tinham regras antes do filtro, para explicar o que saiu.

    for (int i = 0; i < nsimb; i++) { // [original L289] Visita cada símbolo cadastrado uma vez.
        if (terminal[i]) gera[i] = 1; // [original L290] Um terminal já é uma sequência terminal de um elemento: ponto de partida.
    } // [original L291] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    for (int p = 0; p < nprod; p++) { // [original L292] Examina uma ficha de produção por rodada, entre as regras atuais.
        tinha[esq[p]] = 1; // [original L293] Marca que a esquerda desta ficha possuía uma regra.
    } // [original L294] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    int mudou = 1; // [original L296] Liga uma primeira rodada de descobertas.
    while (mudou) { // [original L297] Repete enquanto a rodada anterior descobriu novas etiquetas; é um cálculo até estabilizar.
        mudou = 0; // [original L298] Começa a rodada supondo que nada novo será encontrado.
        for (int p = 0; p < nprod; p++) { // [original L299] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (gera[esq[p]]) continue; // [original L300] Esta esquerda já foi classificada como geradora; passa à próxima ficha.
            int todos = 1; // [original L301] Supõe que todos os símbolos da direita têm a propriedade; um contraexemplo basta para negar.
            for (int j = 0; j < tam[p]; j++) { // [original L302] Percorre os símbolos do lado direito da produção p.
                if (!gera[dir[p][j]]) todos = 0; // [original L303] Se algum símbolo da direita ainda não gera terminais, a regra não comprova geração.
            } // [original L304] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            if (todos) { // [original L305] Todos os símbolos satisfazem a condição. Uma direita vazia também satisfaz, pois não houve contraexemplo.
                gera[esq[p]] = 1; // [original L306] Todos da direita geram terminais; então a esquerda também gera.
                mudou = 1; // [original L307] Houve uma descoberta; será preciso outra rodada para propagar a informação.
            } // [original L308] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L309] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L310] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    atinge[0] = 1; // [original L312] O início Programa (código 0) é o primeiro nome alcançável.
    mudou = 1; // [original L313] Houve uma descoberta; será preciso outra rodada para propagar a informação.
    while (mudou) { // [original L314] Repete enquanto a rodada anterior descobriu novas etiquetas; é um cálculo até estabilizar.
        mudou = 0; // [original L315] Começa a rodada supondo que nada novo será encontrado.
        for (int p = 0; p < nprod; p++) { // [original L316] Examina uma ficha de produção por rodada, entre as regras atuais.
            if (!atinge[esq[p]]) continue; // [original L317] Ainda não chegamos à esquerda desta regra, então não seguimos seus caminhos.
            for (int j = 0; j < tam[p]; j++) { // [original L318] Percorre os símbolos do lado direito da produção p.
                if (!atinge[dir[p][j]]) { // [original L319] Encontrou um nome da direita que ainda não tinha sido alcançado.
                    atinge[dir[p][j]] = 1; // [original L320] Marca esse nome como alcançável a partir do início.
                    mudou = 1; // [original L321] Houve uma descoberta; será preciso outra rodada para propagar a informação.
                } // [original L322] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } // [original L323] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L324] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L325] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    copia_producoes(); // [original L327] ENTRE em copia_producoes: guarda as regras antigas nos vetores 2 e reinicia as fichas principais.

    for (int p = 0; p < nprod2; p++) { // [original L329] Examina as fichas antigas da cópia de trabalho; as novas são montadas separadamente.
        int ok = gera[esq2[p]] && atinge[esq2[p]]; // [original L330] Uma ficha candidata precisa ter esquerda geradora E alcançável.
        for (int j = 0; j < tam2[p]; j++) { // [original L331] Percorre os símbolos do lado direito da ficha antiga p.
            if (!gera[dir2[p][j]]) ok = 0; // [original L332] Se um nome da direita nunca gera terminais, elimina esta ficha candidata.
        } // [original L333] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (ok) add_producao(esq2[p], dir2[p], tam2[p]); // [original L334] Só guarda a ficha que passou por todos os filtros.
    } // [original L335] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (mostrar) { // [original L337] A transformação já foi feita. Este bloco só mostra a explicação se -g foi pedido.
        int tirou[MAX_SIMB] = {0}; // [original L338] Etiquetas usadas somente para mostrar quais variáveis foram retiradas.
        for (int i = 0; i < nsimb; i++) { // [original L339] Visita cada símbolo cadastrado uma vez.
            if (tinha[i] && !(gera[i] && atinge[i])) tirou[i] = 1; // [original L340] Tinha regra antes, mas não é geradora e alcançável? Marca para o resumo.
        } // [original L341] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        printf("PASSO 3 - EXCLUSAO DOS SIMBOLOS INUTEIS\n"); // [original L342] Identifica na tela a transformação que acabou de ser realizada.
        printf("  variaveis retiradas = "); // [original L343] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        imprime_conjunto(tirou); // [original L344] Imprime os nomes retirados, não modifica as fichas.
        printf("\n"); // [original L345] Pula uma linha apenas na saída; não mexe no arquivo de entrada.
        imprime_gramatica(); // [original L346] ENTRE em imprime_gramatica: mostra o estado das fichas após esta transformação.
    } // [original L347] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L348] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

int variavel_do_terminal(int t) { // [original L350] Recebe o código de um terminal e devolve o código de uma variável como T(;).
    char nome[30]; // [original L351] Espaço temporário para escrever o nome do novo símbolo auxiliar.
    snprintf(nome, sizeof(nome), "T(%s)", simbolos[t]); // [original L352] Monta o nome do intermediário. Ex.: para ; escreve T(;), respeitando o tamanho do vetor.

    int antes = nsimb; // [original L354] Fotografa a quantidade de nomes antes da busca, para descobrir se ela vai cadastrar um novo.
    int v = busca_simbolo(nome); // [original L355] ENTRE em busca_simbolo: procura/cadastra o nome e devolve o código v.
    if (nsimb > antes) { // [original L356] A quantidade cresceu? O intermediário acabou de ser criado e precisa de uma regra.
        auxiliar[v] = 1; // [original L357] Marca este intermediário para ocultá-lo da árvore simplificada.
        int d[1] = {t}; // [original L358] Monta uma direita de um símbolo: o terminal t.
        add_producao(v, d, 1); // [original L359] Guarda a ponte v -> t. Ex.: T(;) -> ;.
    } // [original L360] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    return v; // [original L361] Entrega o código da variável auxiliar à função que pediu.
} // [original L362] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

int acha_ou_cria(int b, int c) { // [original L364] Procura uma variável auxiliar que já gere o par b c; cria uma só se não existir.
    for (int p = 0; p < nprod; p++) { // [original L365] Examina uma ficha de produção por rodada, entre as regras atuais.
        if (auxiliar[esq[p]] && tam[p] == 2 && dir[p][0] == b && dir[p][1] == c) return esq[p]; // [original L366] Já há um auxiliar com esse par exato? Reutiliza sua esquerda e encerra.
    } // [original L367] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    char nome[30]; // [original L369] Espaço temporário para escrever o nome do novo símbolo auxiliar.
    ncascata++; // [original L370] Reserva o próximo número da sequência C1, C2, C3...
    snprintf(nome, sizeof(nome), "C%d", ncascata); // [original L371] Escreve o nome do novo auxiliar, por exemplo C5.

    int v = busca_simbolo(nome); // [original L373] ENTRE em busca_simbolo: procura/cadastra o nome e devolve o código v.
    auxiliar[v] = 1; // [original L374] Marca este intermediário para ocultá-lo da árvore simplificada.
    int d[2] = {b, c}; // [original L375] Prepara o par que o novo auxiliar vai representar.
    add_producao(v, d, 2); // [original L376] Guarda a nova regra v -> b c.
    return v; // [original L377] Entrega o código da variável auxiliar à função que pediu.
} // [original L378] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void converte_fnc(int mostrar) { // [original L380] Padroniza as fichas: A -> B C ou A -> terminal, depois das simplificações.
    copia_producoes(); // [original L381] ENTRE em copia_producoes: guarda as regras antigas nos vetores 2 e reinicia as fichas principais.

    for (int p = 0; p < nprod2; p++) { // [original L383] Examina as fichas antigas da cópia de trabalho; as novas são montadas separadamente.
        int d[MAX_DIR]; // [original L384] Bandeja temporária dos códigos do lado direito; só as primeiras n posições serão usadas.
        int n = tam2[p]; // [original L385] Começa com a quantidade de símbolos da direita antiga.

        for (int j = 0; j < n; j++) { // [original L387] Percorre apenas as primeiras n posições válidas do lado direito.
            d[j] = dir2[p][j]; // [original L388] Copia o símbolo antigo para uma bandeja que podemos modificar.
            if (n >= 2 && terminal[d[j]]) d[j] = variavel_do_terminal(d[j]); // [original L389] Em regra de vários símbolos, troca terminal por sua ponte não terminal; ENTRE em variavel_do_terminal.
        } // [original L390] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        while (n > 2) { // [original L392] Enquanto a direita tem mais de dois símbolos, junta o último par num intermediário.
            d[n-2] = acha_ou_cria(d[n-2], d[n-1]); // [original L393] ENTRE em acha_ou_cria: substitui o penúltimo símbolo pelo código do auxiliar que representa o último par.
            n--; // [original L394] O último par virou um símbolo só; a direita encolhe uma posição.
        } // [original L395] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

        add_producao(esq2[p], d, n); // [original L397] Guarda a regra com a mesma esquerda, agora com direita no formato exigido.
    } // [original L398] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

    if (mostrar) { // [original L400] A transformação já foi feita. Este bloco só mostra a explicação se -g foi pedido.
        printf("PASSO 4 - FORMA NORMAL DE CHOMSKY\n"); // [original L401] Identifica na tela a transformação que acabou de ser realizada.
        imprime_gramatica(); // [original L402] ENTRE em imprime_gramatica: mostra o estado das fichas após esta transformação.
    } // [original L403] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
} // [original L404] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
