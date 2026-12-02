# Uma execução, sem pular chamadas

Vamos executar mentalmente a leitura da primeira linha REAL de `gramatica.txt`:

```text
Programa -> Cabecalho Corpo | Corpo
```

Ela significa duas alternativas: `Programa -> Cabecalho Corpo` OU `Programa -> Corpo`.
Nesta folha, os números são códigos reais da ordem de cadastro desta gramática.

## 1. Chamada do main

```c
le_gramatica("gramatica.txt");
```

Entramos em `le_gramatica`. `arquivo` recebe o nome `gramatica.txt`.
`fopen` abre o arquivo; se falhar, o programa encerra. `linha[500]` reserva a
bancada de texto e `a = -1` marca que ainda não existe uma esquerda identificada.
Nesse início global, `nsimb = 0` e `nprod = 0`.

## 2. Primeira leitura e primeira chamada

| Instrução | Valor depois da instrução |
|---|---|
| `fgets(linha, 500, f)` | `linha` contém a primeira linha acima. |
| `strtok(linha, " \t\r\n")` | `palavra` aponta para `"Programa"`. |
| `if (palavra == NULL)` | Falso: há uma palavra. |
| `if (strcmp(palavra, "|") != 0)` | Verdadeiro: `Programa` não é uma barra. |
| `a = busca_simbolo(palavra)` | A atribuição aguarda a função devolver um número. |

Entramos em `busca_simbolo`, com `nome = "Programa"`:

| Linha executada | Efeito real |
|---|---|
| `for (int i = 0; i < nsimb; i++)` | Testa `0 < 0`: falso. Não entra no laço. |
| `if (nsimb == MAX_SIMB)` | Falso: o cadastro está vazio, não cheio. |
| `strcpy(simbolos[nsimb], nome)` | Guarda `simbolos[0] = "Programa"`. |
| `terminal[nsimb] = !(...)` | `P` é maiúsculo; o teste é verdadeiro e `!` o inverte. Guarda `terminal[0] = 0`. |
| `auxiliar[nsimb] = 0` | Marca que não é um símbolo auxiliar da FNC. |
| `nsimb++` | Quantidade de nomes passa de 0 para 1. |
| `return nsimb - 1` | Retorna 0 e sai desta função. |

Voltamos à atribuição que ficou esperando. Agora ela termina: **`a = 0`**.
`a` não recebe o cadastro inteiro; só recebe o código de `Programa`.

## 3. Montagem da primeira direita

| Instrução no leitor | O que acontece |
|---|---|
| `strtok(NULL, ...)` | Consome a seta `->` e descarta o resultado. |
| `int d[MAX_DIR]` | Prepara a bandeja de códigos; só as posições menores que n serão lidas. |
| `int n = 0` | A bandeja ainda não possui códigos válidos. |
| `palavra = strtok(NULL, ...)` | Obtém `Cabecalho`. |
| `while (palavra != NULL)` | Entra porque existe um pedaço para processar. |
| Comparações com `|` e `&` | Não é nenhum deles: precisa guardar um símbolo comum. |
| `d[n] = busca_simbolo(palavra)` | Chama `busca_simbolo("Cabecalho")`. |

Dentro da busca, `nsimb = 1`. O laço examina `simbolos[0]`, que é `Programa`.
Os textos são diferentes: não executa `return i`. O laço termina sem encontrar.
O cadastro não está cheio. Copia `Cabecalho` para `simbolos[1]`, marca não terminal,
marca não auxiliar, aumenta `nsimb` para 2 e retorna 1.

Voltamos ao leitor. A atribuição termina com `d[0] = 1`.
`n++` faz n virar 1. A próxima chamada de `strtok(NULL, ...)` pega `Corpo`.

No próximo giro, chama `busca_simbolo("Corpo")`. A busca testa `Programa` e
`Cabecalho`, sem encontrar. Cadastra `Corpo` na posição 2, aumenta `nsimb` para 3
e retorna 2. De volta: `d[1] = 2`, depois `n = 2`.

Agora temos exatamente:

```text
Cadastro: 0=Programa, 1=Cabecalho, 2=Corpo
a = 0
d[0] = 1
d[1] = 2
n = 2
nsimb = 3
nprod = 0
```

## 4. Encontramos a barra: é hora de guardar uma ficha

`strtok` pega `|`. O teste de barra é verdadeiro. Chama:

```text
add_producao(a=0, d=[1,2], n=2)
```

Entramos em `add_producao`:

1. O laço de duplicatas não roda: `nprod = 0`.
2. O teste de capacidade é falso: ainda há espaço.
3. `esq[nprod] = a` grava `esq[0] = 0`.
4. `tam[nprod] = n` grava `tam[0] = 2`.
5. No laço de cópia, j=0 grava `dir[0][0] = 1`; j=1 grava `dir[0][1] = 2`.
6. `nprod++` passa a quantidade de fichas para 1.
7. Chega ao fim da função e volta ao leitor.

A ficha permanente número 0 agora representa **Programa -> Cabecalho Corpo**.
Ela está nos vetores globais, então a bandeja d pode ser reutilizada.

## 5. Depois da barra, mesma esquerda e outra direita

O leitor executa `n = 0`. Não muda `a`, que continua em 0.
O conteúdo antigo de d pode continuar fisicamente lá, mas só as primeiras n posições
contam. Não é preciso apagar o vetor inteiro.

`strtok` pega o último `Corpo`. `busca_simbolo("Corpo")` compara as posições 0, 1
e 2. Na posição 2, `strcmp` retorna 0: encontrou. Executa `return i`, devolvendo 2.
As linhas de cadastro abaixo desse `return` não são executadas.

De volta: `d[0] = 2`; `n++` faz n virar 1. `d[1]` antigo é ignorado porque n vale 1.

## 6. Fim desta linha do arquivo

A próxima chamada de `strtok` não encontra outro pedaço: retorna NULL.
O laço interno termina. A linha após ele chama:

```text
add_producao(a=0, d=[2], n=1)
```

Dentro dela, já há uma ficha. A antiga tem tamanho 2 e a nova tem tamanho 1,
então `continue` pula essa candidata a duplicata. A função grava:

```text
esq[1] = 0
tam[1] = 1
dir[1][0] = 2
nprod = 2
```

É a ficha **Programa -> Corpo**. Retorna ao leitor.

## 7. Próxima linha e fim do arquivo

O while externo lê `Cabecalho -> program id ;` e reutiliza o vetor `linha`.
Agora `a` vira 1. As buscas cadastram `program` como código 3, `id` como 4 e
`;` como 5. Esses nomes começam com minúscula ou pontuação: são terminais.
Ao final dessa linha a ficha número 2 é `1 -> 3 4 5`.

Ao ler uma linha em branco, `palavra` é NULL e `continue` passa à próxima linha.
Uma linha que começa com `|` reaproveita a esquerda anterior. Um `&` não entra em
d, pois representa vazio; uma alternativa só com `&` é guardada com tamanho 0.

Depois das 43 linhas, `fgets` retorna NULL. Sai do laço externo, fecha f e retorna
ao main. No arquivo desta versão, o último a é 65 (OpMul); `nsimb` é 86 e `nprod`
é 92. São contagens diferentes. Os 86 nomes são 37 não terminais e 49 terminais.

As variáveis locais a, d, n e linha encerram seu tempo de vida quando a função
termina. O cadastro `simbolos` e as fichas `esq`, `tam`, `dir` são globais e continuam
disponíveis para as próximas funções.
