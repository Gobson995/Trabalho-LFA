/* CABEÇALHO: declara nomes para outros arquivos conhecerem; não executa as funções. */
#define MAX_TOKENS 2000 // [original L1] Limite de tokens, não de caracteres ou linhas do Pascal.

extern int palavra[MAX_TOKENS]; // [original L3] Declara o vetor de códigos dos tokens, definido em cyk.c.
extern char lexema[MAX_TOKENS][100]; // [original L4] Declara o caderno com o texto original de cada token.
extern int ntokens; // [original L5] Declara quantos tokens já foram lidos.
extern long combinacoes; // [original L6] Declara a contagem de todas as divisões tentadas.
extern long combinacoes_uteis; // [original L7] Declara a contagem de divisões com duas células preenchidas.
extern double tempo; // [original L8] Declara a medição do CYK em milissegundos.

int cyk(int mostrar); // [original L10] Promete o reconhecedor: mostrar controla os detalhes; devolve a aceitação.
void imprime_arvore(int a, int r, int s, int nivel); // [original L11] Promete desenhar a derivação da variável a para o trecho (r,s) com este recuo.
void libera_cyk(void); // [original L12] Promete liberar os blocos de memória da tabela.
