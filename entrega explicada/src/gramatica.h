/* CABEÇALHO: declara nomes para outros arquivos conhecerem; não executa as funções. */
#define MAX_SIMB 400 // [original L1] Limite de nomes de símbolos que cabem no cadastro.
#define MAX_PROD 1000 // [original L2] Limite de fichas de produção.
#define MAX_DIR 12 // [original L3] Limite de símbolos à direita de uma regra.

extern char simbolos[MAX_SIMB][30]; // [original L5] Declara o cadastro que está definido em gramatica.c; extern não cria uma segunda cópia.
extern int terminal[MAX_SIMB]; // [original L6] Declara as etiquetas terminal/não terminal do cadastro.
extern int auxiliar[MAX_SIMB]; // [original L7] Declara as etiquetas de auxiliares da FNC.
extern int nsimb; // [original L8] Declara o contador compartilhado de nomes cadastrados.

extern int esq[MAX_PROD]; // [original L10] Declara as esquerdas das fichas guardadas em gramatica.c.
extern int tam[MAX_PROD]; // [original L11] Declara os comprimentos das direitas.
extern int dir[MAX_PROD][MAX_DIR]; // [original L12] Declara as sequências de códigos das direitas.
extern int nprod; // [original L13] Declara o contador de regras atuais.

int busca_simbolo(char nome[]); // [original L15] Promete uma função que recebe um nome e devolve seu código; corpo em gramatica.c.
void le_gramatica(char arquivo[]); // [original L16] Promete a função que lê o arquivo de regras e preenche o cadastro e as fichas.
void imprime_gramatica(); // [original L17] Promete a função que mostra a gramática atual.
void tira_vazias(int mostrar); // [original L18] Promete a simplificação de regras que geram vazio.
void tira_unitarias(int mostrar); // [original L19] Promete a remoção de atalhos unitários A -> B.
void tira_inuteis(int mostrar); // [original L20] Promete a remoção de símbolos inúteis.
void converte_fnc(int mostrar); // [original L21] Promete a conversão para regras de um terminal ou dois não terminais.
