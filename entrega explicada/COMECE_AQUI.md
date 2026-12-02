# Cópia para estudar junto com a explicação

Esta pasta é a cópia de estudo de `ENTREGA`. A lógica do programa foi preservada.
Nos arquivos C, cada linha de código tem um comentário simples e a marca
`[original L...]`, indicando a linha correspondente no original no momento da cópia.
As linhas desta versão ficam maiores; no VS Code, use **Option + Z** para alternar a
quebra visual de linhas no Mac. Um comentário que começa com `//` não é executado.

Use as metáforas como apoio, sempre olhando a variável real ao lado:

| Imagem | Nome real | O que guarda |
|---|---|---|
| Coordenador | `main.c` | Organiza as chamadas, os arquivos e o resultado. |
| Porteiro das peças | `pascal.l` e o léxico gerado | Reconhecem tokens como `begin`, `id` e `;`. |
| Cadastro de nomes | `simbolos` | `simbolos[codigo]` contém o nome. |
| Contador do cadastro | `nsimb` | Quantos nomes já foram registrados. |
| Ficha de regra | `esq[p]`, `tam[p]`, `dir[p]` | Esquerda, tamanho da direita e códigos à direita. |
| Bancada de leitura | `linha` | Texto de UMA linha do arquivo, reutilizado na próxima rodada. |
| Etiqueta da esquerda | `a` em `le_gramatica` | Um código, não uma lista e não um contador. |
| Bandeja provisória | `d` e `n` em `le_gramatica` | Códigos da direita e quantos lugares estão sendo usados. |
| Quadro de encaixes | Tabela do CYK | Variáveis que geram cada trecho da entrada. |
| Investigador | `diagnostico.c` | Localiza onde uma entrada rejeitada deixou de poder continuar. |

Não confunda duas entradas: `gramatica.txt` contém as regras; um `.pas` contém
o texto que será testado com essas regras. O programa não executa esse Pascal.

## Percurso da leitura

1. Abra `src/main.c`, na chamada `le_gramatica("gramatica.txt")`.
2. Vá a `src/gramatica.c`, função `le_gramatica`.
3. Quando ela chamar `busca_simbolo`, vá ao começo de `gramatica.c`. O `return`
   devolve o número e a execução continua na linha da chamada.
4. Quando chegar a `add_producao`, entre nessa função, acompanhe a ficha e volte.
5. Use `DEBUG_DA_PRIMEIRA_REGRA.md` para acompanhar os valores reais, sem adivinhar.
6. Ao terminar a leitura, volte ao `main`. Siga as transformações de regras,
   depois os tokens, o CYK e a árvore. Deixe o diagnóstico Earley por último.

As funções do arquivo não são executadas simplesmente porque você leu de cima
para baixo. `main` começa a execução; uma chamada entra em outra função; `return`
volta para quem chamou. Variáveis globais permanecem entre chamadas. As locais,
como `a` e `d` dentro de `le_gramatica`, pertencem àquela chamada da função.

## Pequeno dicionário do C usado aqui

- `=` guarda um valor; `==` compara valores; `!=` pergunta se são diferentes.
- `strcmp(x, y) == 0` significa que os textos são iguais. Não significa que x vale zero.
- `strcpy(destino, origem)` copia texto; `strtok` separa texto em pedaços.
- `strtok(NULL, separadores)` continua no texto anterior. Não reinicia a leitura.
- `vetor[0]` é a primeira posição. Em `dir[p][j]`, p escolhe a ficha e j a posição da direita.
- `i++` aumenta i em um. `n--` diminui n em um.
- `!` inverte verdadeiro/falso; `&&` exige as duas condições; `||` aceita pelo menos uma.
- `continue` vai à próxima rodada do laço; `break` sai do laço mais próximo.
- `return valor` encerra a função e devolve o valor; `exit(2)` encerra o programa inteiro.
- `NULL` é a indicação de ponteiro nulo. Não é o texto `"NULL"` nem o número de uma regra.
- `int *p` é um ponteiro para inteiro; `&x` pega o endereço de x. Um ponteiro local
  pode alterar o objeto para o qual aponta, como o `Conjunto` do Earley.

## Compilar e conferir esta cópia

Do diretório principal do trabalho:

```sh
cd "entrega explicada/src"
make
make test
./main -g -p -a exemplo.pas
```

`make flex` só é necessário se modificar as regras de `pascal.l`. Ele substitui o
`lex.yy.c` por uma versão recém-gerada. Esse arquivo tem código automático do FLEX:
os pontos principais receberam notas de navegação, e `LEX_GERADO.md` explica seus
blocos. As expressões que escolhem os tokens estão comentadas no `pascal.l`.

`src/GRAMATICA_EXPLICADA.md` explica cada linha de `gramatica.txt`. A gramática
continua sem comentários porque seu leitor não aceita comentários dentro do arquivo.
Os scripts e o Makefile têm um guia em `COMANDOS_EXPLICADOS.md`.

Os `.pas` e o relatório foram copiados para consulta. O material de estudo não
é adicionado ao ZIP de entrega do professor.
