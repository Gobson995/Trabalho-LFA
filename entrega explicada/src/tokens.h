/* CABEÇALHO: declara nomes para outros arquivos conhecerem; não executa as funções. */
#define T_PALAVRA 1 // [original L1] Categoria palavra reservada, como begin ou then. O lexema distingue cada palavra.
#define T_ID 2 // [original L2] Categoria identificador: nomes diferentes viram o terminal id no main.
#define T_INTEIRO 3 // [original L3] Categoria número inteiro, por exemplo 42.
#define T_REAL 4 // [original L4] Categoria número real, por exemplo 0.75.
#define T_TEXTO 5 // [original L5] Categoria texto entre apóstrofos.
#define T_SIMBOLO 6 // [original L6] Categoria pontuação/operador, como ; ou :=. O lexema mantém o símbolo.
#define T_ERRO 7 // [original L7] Categoria erro de caractere que não casou com as regras do léxico.
