/* CABEÇALHO: declara nomes para outros arquivos conhecerem; não executa as funções. */
#ifndef DIAGNOSTICO_H // [original L1] Se esta etiqueta ainda não existe, entra; impede duplicar declarações por inclusões repetidas.
#define DIAGNOSTICO_H // [original L2] Cria a etiqueta de proteção do cabeçalho.

/* Executado somente apos rejeicao: Earley sobre a mesma gramatica em FNC. */
void diagnostico_sintatico(const int linhas[], int linha_fim); // [original L5] Declara a função do investigador; recebe as linhas de origem dos tokens e a linha do fim.

#endif // [original L7] Termina a proteção iniciada no ifndef.
