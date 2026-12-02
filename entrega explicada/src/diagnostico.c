/*
 * O INVESTIGADOR APÓS A REJEIÇÃO: Earley tenta acompanhar a sequência desde o começo.
 * Cada Item é uma tentativa: uma regra, o avanço nessa regra e a posição onde começou.
 * Conjunto reúne as tentativas numa posição. Não é pilha e não troca a decisão do CYK.
 * Quando nenhuma tentativa consegue ler o próximo token, mostra esse token e as continuações possíveis.
 */

#include <stdio.h> // [original L1] Ferramentas de entrada/saída: FILE, fopen, fgets, fclose e printf.
#include <stdlib.h> // [original L2] Ferramentas de memória e encerramento: malloc/calloc/realloc/free e exit.
#include "gramatica.h" // [original L3] Lê as declarações do cadastro, das fichas e das funções implementadas em gramatica.c.
#include "cyk.h" // [original L4] Lê as declarações da entrada em tokens e das funções do CYK.
#include "diagnostico.h" // [original L5] Lê a declaração da função de diagnóstico complementar.

typedef struct { // [original L7] Começa a definição de uma ficha que reúne campos relacionados.
    int producao, ponto, origem; // [original L8] Ficha Earley: número da regra, quantos símbolos já encaixaram e onde essa tentativa começou.
} Item; // [original L9] Batiza essa ficha como Item. Ex.: {p, 1, 0} = regra p avançou 1 símbolo desde o início.

typedef struct { // [original L11] Começa a definição de uma ficha que reúne campos relacionados.
    Item *itens; // [original L12] Endereço de uma lista de fichas Item, cujo espaço pode crescer.
    size_t quantidade, capacidade; // [original L13] quantidade conta fichas usadas; capacidade é o número de lugares reservados. size_t serve para tamanhos.
} Conjunto; // [original L14] Batiza a lista como Conjunto: a coleção de tentativas numa posição da entrada.

static int adiciona(Conjunto *c, Item item) { // [original L16] Insere uma tentativa sem duplicá-la. c aponta para a lista que será alterada; retorna 0 se falta memória.
    for (size_t i = 0; i < c->quantidade; i++) { // [original L17] Examina as fichas já presentes no conjunto c; -> acessa um campo por um ponteiro.
        Item outro = c->itens[i]; // [original L18] Copia uma ficha existente para comparar com a candidata item.
        if (outro.producao == item.producao && outro.ponto == item.ponto && // [original L19] A candidata tem a mesma regra E o mesmo avanço que esta ficha? O teste continua na linha seguinte.
            outro.origem == item.origem) return 1; // [original L20] E a mesma origem? Já existe: considera sucesso sem inserir uma cópia.
    } // [original L21] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    if (c->quantidade == c->capacidade) { // [original L22] Todos os lugares reservados estão usados? Precisa ampliar a lista.
        size_t capacidade = c->capacidade ? c->capacidade * 2 : 64; // [original L23] Se já havia espaço, dobra. Se a lista é nova, começa com 64 lugares. ?: escolhe entre dois valores.
        Item *novos = realloc(c->itens, capacidade * sizeof(*novos)); // [original L24] Pede espaço para mais fichas, preservando as antigas; sizeof calcula o tamanho de cada Item.
        if (novos == NULL) return 0; // [original L25] O sistema não conseguiu reservar: avisa falha sem perder o endereço antigo.
        c->itens = novos; // [original L26] Guarda o endereço válido da lista aumentada, que pode ter mudado.
        c->capacidade = capacidade; // [original L27] Atualiza quantos lugares agora cabem.
    } // [original L28] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    c->itens[c->quantidade++] = item; // [original L29] Guarda a ficha no lugar livre e depois incrementa a quantidade de fichas.
    return 1; // [original L30] A operação de inserir terminou com sucesso, não significa que o Pascal foi aceito.
} // [original L31] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

static void mostra_erro(const Conjunto *c, int pos, const int linhas[], int linha_fim) { // [original L33] Traduz as tentativas que ainda eram possíveis para uma mensagem compreensível ao usuário.
    int esperados[MAX_SIMB] = {0}; // [original L34] Etiquetas dos terminais que poderiam ser lidos agora; todas começam desligadas.
    int fim = 0; // [original L35] Etiqueta para saber se parar o arquivo aqui também seria uma continuação válida.
    for (size_t i = 0; i < c->quantidade; i++) { // [original L36] Examina as fichas já presentes no conjunto c; -> acessa um campo por um ponteiro.
        Item item = c->itens[i]; // [original L37] Examina uma das tentativas que estavam ativas na posição do erro.
        int p = item.producao; // [original L38] Apelido p para o número da regra que esta ficha está tentando reconhecer.
        if (item.ponto < tam[p]) { // [original L39] Ainda falta reconhecer algum símbolo do lado direito da regra p?
            int s = dir[p][item.ponto]; // [original L40] Pega o código do próximo símbolo que essa tentativa aguardava.
            if (terminal[s]) esperados[s] = 1; // [original L41] Se é um terminal, inclui seu nome nas continuações esperadas; as variáveis foram expandidas no fecho.
        } else if (esq[p] == 0 && item.origem == 0) { // [original L42] A regra de Programa foi completada desde o início da entrada? Então a entrada poderia acabar aqui.
            fim = 1; // [original L43] Marca fim de arquivo como uma opção esperada.
        } // [original L44] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L45] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    printf("\nDIAGNOSTICO SINTATICO (analise complementar Earley)\n"); // [original L46] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
    if (pos < ntokens) { // [original L47] Existe um token real nessa posição? Mostra a linha e o lexema dele.
        printf("Linha %d: encontrado '%s'.\n", linhas[pos], lexema[pos]); // [original L48] Mostra o texto original e a linha do primeiro token que não pode continuar.
    } else { // [original L49] Se a condição anterior não aconteceu, executa esta alternativa.
        printf("Linha %d: fim do arquivo inesperado.\n", linha_fim); // [original L50] Acabaram os tokens, mas ainda faltava completar a estrutura.
    } // [original L51] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    printf("Esperado: "); // [original L52] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
    int primeiro = 1; // [original L53] Ainda não imprimiu nenhum nome; evita vírgula antes do primeiro.
    for (int s = 0; s < nsimb; s++) { // [original L54] Percorre os códigos para imprimir apenas os terminais marcados como esperados.
        if (!esperados[s]) continue; // [original L55] Não é uma continuação terminal possível: não mostra esse nome.
        printf("%s'%s'", primeiro ? "" : ", ", simbolos[s]); // [original L56] Imprime o nome esperado; antes do primeiro não coloca vírgula.
        primeiro = 0; // [original L57] Marca que o primeiro nome já apareceu.
    } // [original L58] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    if (fim) printf("%sfim do arquivo", primeiro ? "" : ", "); // [original L59] Inclui fim do arquivo se já havia um Programa completo nessa posição.
    printf(".\n"); // [original L60] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
    printf("Local indicado: primeiro token que nao permite continuar a derivacao.\n"); // [original L61] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
} // [original L62] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.

void diagnostico_sintatico(const int linhas[], int linha_fim) { // [original L64] Análise complementar chamada depois da rejeição; não substitui a decisão do CYK.
    Conjunto *estados = calloc((size_t)ntokens + 1, sizeof(*estados)); // [original L65] Cria um conjunto para cada posição entre tokens, incluindo antes do primeiro e depois do último.
    if (estados == NULL) { // [original L66] Sem espaço para o diagnóstico: mantém a rejeição já dada e só informa a indisponibilidade.
        printf("Diagnostico indisponivel: sem memoria.\n"); // [original L67] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
        return; // [original L68] Encerra só esta chamada de função e retorna ao lugar de onde ela foi chamada.
    } // [original L69] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    for (int p = 0; p < nprod; p++) { // [original L70] Examina uma ficha de produção por rodada, entre as regras atuais.
        if (esq[p] == 0 && !adiciona(&estados[0], (Item){p, 0, 0})) goto sem_memoria; // [original L71] Inicia cada regra de Programa no conjunto zero. ENTRE em adiciona; se falhar, vá à limpeza de erro.
    } // [original L72] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    for (int pos = 0; pos <= ntokens; pos++) { // [original L73] Avança posição por posição da sequência de tokens.
        Conjunto *atual = &estados[pos]; // [original L74] atual aponta para a lista de tentativas desta posição; & pega o endereço.
        /* A FNC usada aqui nao tem producoes vazias. O fecho inclui predicao
           e conclusao; cada item e inserido uma unica vez por conjunto. */
        for (size_t i = 0; i < atual->quantidade; i++) { // [original L77] Visita também novas fichas inseridas nesta rodada, até fechar predições e conclusões sem duplicatas.
            Item item = atual->itens[i]; // [original L78] Copia a ficha antes de trabalhar: a lista pode mudar de endereço se crescer.
            int p = item.producao; // [original L79] Apelido p para o número da regra que esta ficha está tentando reconhecer.
            if (item.ponto == tam[p]) { // [original L80] CONCLUSÃO: esta ficha já reconheceu toda a direita da sua regra.
                Conjunto *origem = &estados[item.origem]; // [original L81] Volta ao conjunto onde a tentativa começou para encontrar quem esperava esse resultado.
                for (size_t j = 0; j < origem->quantidade; j++) { // [original L82] Consulta todas as tentativas daquele conjunto de origem.
                    Item anterior = origem->itens[j]; // [original L83] Copia uma tentativa antiga que talvez possa avançar com a regra concluída.
                    if (anterior.ponto < tam[anterior.producao] && // [original L84] A tentativa antiga ainda espera algum símbolo? O teste continua na linha seguinte.
                        dir[anterior.producao][anterior.ponto] == esq[p]) { // [original L85] O próximo símbolo esperado é justamente a variável que acabamos de concluir?
                        anterior.ponto++; // [original L86] Marca um símbolo a mais como reconhecido na tentativa antiga.
                        if (!adiciona(atual, anterior)) goto sem_memoria; // [original L87] ENTRE em adiciona: põe a tentativa avançada no conjunto atual; em falha, faz a limpeza.
                    } // [original L88] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
                } // [original L89] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } else { // [original L90] Se a condição anterior não aconteceu, executa esta alternativa.
                int s = dir[p][item.ponto]; // [original L91] Pega o código do próximo símbolo que essa tentativa aguardava.
                if (!terminal[s]) { // [original L92] PREDIÇÃO: o próximo símbolo é uma variável; precisa abrir suas alternativas de regras.
                    for (int q = 0; q < nprod; q++) { // [original L93] Procura todas as fichas da gramática que podem expandir a variável esperada.
                        if (esq[q] == s && !adiciona(atual, (Item){q, 0, pos})) goto sem_memoria; // [original L94] Abre uma tentativa da regra q, ainda sem avanço, começando aqui. adiciona impede ciclos de fichas idênticas.
                    } // [original L95] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
                } // [original L96] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
            } // [original L97] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L98] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (pos == ntokens) { // [original L99] Fechou as tentativas na posição final, mas o CYK já rejeitou: é falta de continuação antes do fim.
            mostra_erro(atual, pos, linhas, linha_fim); // [original L100] ENTRE em mostra_erro: traduz os terminais esperados para nomes, linhas e lexemas.
            break; // [original L101] Para de avançar na entrada: o ponto do diagnóstico já foi localizado.
        } // [original L102] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        for (size_t i = 0; i < atual->quantidade; i++) { // [original L103] Visita também novas fichas inseridas nesta rodada, até fechar predições e conclusões sem duplicatas.
            Item item = atual->itens[i]; // [original L104] Copia a ficha antes de trabalhar: a lista pode mudar de endereço se crescer.
            if (item.ponto < tam[item.producao] && // [original L105] LEITURA: esta tentativa ainda tem um símbolo para consumir? O teste continua abaixo.
                dir[item.producao][item.ponto] == palavra[pos]) { // [original L106] O símbolo esperado coincide com o token real desta posição?
                item.ponto++; // [original L107] Consome o token, avançando um símbolo na ficha.
                if (!adiciona(&estados[pos + 1], item)) goto sem_memoria; // [original L108] ENTRE em adiciona: leva essa tentativa avançada ao conjunto da próxima posição.
            } // [original L109] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        } // [original L110] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
        if (estados[pos + 1].quantidade == 0) { // [original L111] Nenhuma tentativa conseguiu consumir este token; encontrou onde a sequência ficou impossível.
            mostra_erro(atual, pos, linhas, linha_fim); // [original L112] ENTRE em mostra_erro: traduz os terminais esperados para nomes, linhas e lexemas.
            break; // [original L113] Para de avançar na entrada: o ponto do diagnóstico já foi localizado.
        } // [original L114] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    } // [original L115] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
    goto libera; // [original L116] Terminou o diagnóstico normalmente; pula a mensagem de falta de memória e vai liberar os conjuntos.
sem_memoria: // [original L117] Rótulo de destino para as falhas de reserva; goto apenas muda o ponto de execução dentro da função.
    printf("Diagnostico indisponivel: sem memoria.\n"); // [original L118] Escreve esta informação na tela. %s recebe texto; %d recebe inteiro; \n é quebra de linha.
libera: // [original L119] Rótulo da limpeza comum, usado tanto em sucesso de diagnóstico quanto em falha de memória.
    for (int i = 0; i <= ntokens; i++) free(estados[i].itens); // [original L120] Devolve cada lista de fichas ao sistema; free(NULL) também é permitido para listas vazias.
    free(estados); // [original L121] Por fim devolve o vetor que agrupava os conjuntos.
} // [original L122] Fim deste bloco; o fluxo segue a condição, repetição ou retorno da função que o abriu.
