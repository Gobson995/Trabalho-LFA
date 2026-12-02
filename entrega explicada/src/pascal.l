/* O PORTEIRO: reconhece as peças, não decide se a ordem delas forma um programa. */
    /* [original L1] Abre o trecho C que o FLEX copiará para o analisador gerado. */
%{
    /* [original L2] Lê os números T_PALAVRA, T_ID e demais categorias do nosso projeto. */
#include "tokens.h"
    /* [original L3] Fecha o trecho de código C inicial. */
%}

    /* [original L5] Não precisa de yywrap nem de uma biblioteca extra para terminar no fim do arquivo. */
%option noyywrap
    /* [original L6] Ignora diferença de maiúsculas e minúsculas ao casar os padrões. */
%option caseless
    /* [original L7] Pede ao FLEX que conte linhas na variável yylineno. */
%option yylineno
    /* [original L8] Não gera a função unput, que este projeto não utiliza. */
%option nounput
    /* [original L9] Não gera a função input, que este projeto não utiliza. */
%option noinput

    /* [original L11] Dá o apelido DIGITO ao padrão de um algarismo de 0 a 9. */
DIGITO   [0-9]
    /* [original L12] LETRA aceita uma letra de a a z ou sublinhado; caseless permite também maiúsculas. */
LETRA    [a-z_]

    /* [original L14] Primeiro separador: começam as regras padrão -> ação. FLEX escolhe o casamento mais longo; empate usa a primeira regra. */
%%

    /* [original L16] Reconhece palavras reservadas de estrutura. Todas retornam uma categoria, mas yytext mantém a palavra exata. */
program|var|procedure|function|begin|end|if|then|else|while|do|for|to|downto|repeat|until  return T_PALAVRA;
    /* [original L17] Reconhece tipos, booleanos e operadores escritos por extenso. */
integer|real|boolean|char|string|true|false|and|or|not|div|mod                             return T_PALAVRA;

    /* [original L19] Um ou mais dígitos, ponto literal, um ou mais dígitos: real como 12.50. */
{DIGITO}+"."{DIGITO}+           return T_REAL;
    /* [original L20] Um ou mais dígitos sem a parte decimal: inteiro como 12. */
{DIGITO}+                       return T_INTEIRO;
    /* [original L21] Identificador começa com letra/sublinhado e continua com letras, sublinhados ou dígitos. */
{LETRA}({LETRA}|{DIGITO})*      return T_ID;
    /* [original L22] Texto entre apóstrofos, sem quebra de linha; dois apóstrofos internos representam apóstrofo no texto. */
'([^'\n]|'')*'                  return T_TEXTO;

    /* [original L24] Operadores de dois caracteres. O token informa símbolo; yytext informa qual deles. */
":="|"<>"|"<="|">="             return T_SIMBOLO;
    /* [original L25] Aceita um dos caracteres da lista como símbolo de um caractere. */
[:;,.()+*/=<>-]                 return T_SIMBOLO;

    /* [original L27] Comentário entre chaves: consome o trecho e não retorna token. A ação é vazia. */
"{"[^}]*"}"                     ;
    /* [original L28] Comentário entre parêntese-asterisco e asterisco-parêntese: consome sem retornar token. */
"(*"([^*]|"*"+[^*)])*"*"+")"    ;
    /* [original L29] Comentário de duas barras até o fim da linha: ignorado. */
"//".*                          ;
    /* [original L30] Consome um ou mais espaços, tabulações ou quebras de linha sem gerar token. */
[ \t\r\n]+                      ;

    /* [original L32] Último recurso: um caractere restante vira T_ERRO, rejeitado pelo main. */
.                               return T_ERRO;

    /* [original L34] Segundo separador: terminam as regras; aqui não há funções C adicionais. */
%%
