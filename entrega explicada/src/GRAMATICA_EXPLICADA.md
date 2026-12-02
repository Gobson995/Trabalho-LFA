# Cada linha da gramática

A gramática executável está intacta em `gramatica.txt`: o leitor não aceita comentários ali.
Maiúscula inicial identifica não terminal. `&` significa vazio; `|` significa alternativa.
As setas e barras orientam o leitor, mas não viram símbolos cadastrados.

### Linha 1

```text
Programa       -> Cabecalho Corpo | Corpo
```

Uma entrada pode ter cabeçalho seguido de corpo, ou só corpo. | significa OU.

### Linha 2

```text
Cabecalho      -> program id ;
```

O cabeçalho é a palavra program, um identificador e ponto e vírgula.

### Linha 3

```text
Corpo          -> ListaDecl | ListaDecl BlocoPrincipal | BlocoPrincipal
```

O corpo pode ser só declarações, declarações com bloco principal ou só bloco principal.

### Linha 4

```text
BlocoPrincipal -> begin ListaCmd end .
```

O bloco principal termina em ponto, diferente de um bloco interno.

### Linha 5

```text
ListaDecl      -> Decl | Decl ListaDecl
```

Uma ou várias declarações em sequência; a regra chama ListaDecl novamente para continuar.

### Linha 6

```text
Decl           -> DeclVar | SecaoVar | DeclProc | DeclFunc
```

Cada declaração pode ser variável direta, seção var, procedimento ou função.

### Linha 8

```text
DeclVar        -> ListaId : Tipo ;
```

Uma declaração de variável contém nomes, dois-pontos, tipo e ponto e vírgula.

### Linha 9

```text
ListaId        -> id | id , ListaId
```

Um nome ou um nome seguido de vírgula e mais nomes.

### Linha 10

```text
Tipo           -> integer | real | boolean | char | string
```

Tipos de dados que este subconjunto permite escrever.

### Linha 11

```text
SecaoVar       -> var ListaVar
```

Uma seção começa com var e contém sua lista de declarações de variáveis.

### Linha 12

```text
ListaVar       -> DeclVar | DeclVar ListaVar
```

Uma declaração de variável ou uma declaração seguida de outras.

### Linha 14

```text
DeclProc       -> procedure id Parametros ; DeclLocais Bloco ;
```

Procedimento: nome, parâmetros opcionais, ponto e vírgula, declarações locais, bloco e ponto e vírgula.

### Linha 15

```text
DeclFunc       -> function id Parametros : Tipo ; DeclLocais Bloco ;
```

Função: como procedimento, mas possui dois-pontos e tipo de retorno antes do corpo.

### Linha 16

```text
Parametros     -> ( ListaParam ) | &
```

Parênteses com lista de parâmetros, ou vazio (&). Não admite parênteses vazios aqui.

### Linha 17

```text
ListaParam     -> Param | Param ; ListaParam
```

Um grupo de parâmetros ou um grupo seguido de ponto e vírgula e outros grupos.

### Linha 18

```text
Param          -> ListaId : Tipo | var ListaId : Tipo
```

Grupo normal de parâmetros ou grupo por referência, precedido de var.

### Linha 19

```text
DeclLocais     -> DeclLocal DeclLocais | &
```

Zero ou mais declarações locais: & permite nenhuma.

### Linha 20

```text
DeclLocal      -> SecaoVar | DeclProc | DeclFunc
```

Declaração local pode ser seção var ou sub-rotina aninhada.

### Linha 22

```text
Bloco          -> begin ListaCmd end
```

Bloco interno: begin, lista de comandos e end, sem ponto final obrigatório nesta regra.

### Linha 23

```text
ListaCmd       -> Cmd | Cmd ; ListaCmd
```

Um comando ou um comando separado dos seguintes por ponto e vírgula.

### Linha 24

```text
Cmd            -> Atribuicao | Chamada | CmdIf | CmdWhile | CmdFor | CmdRepeat
```

Primeiras alternativas de Cmd; a linha seguinte continua essa mesma esquerda.

### Linha 25

```text
                  | Bloco | &
```

Mais alternativas de Cmd: bloco ou vazio. Comando vazio permite bloco vazio e ; final.

### Linha 26

```text
Atribuicao     -> id := Expr
```

Atribuição: nome, operador := e expressão. Não calcula a expressão.

### Linha 27

```text
Chamada        -> id | id ( ListaExpr )
```

Chamada sem argumentos escritos ou com lista não vazia entre parênteses.

### Linha 28

```text
CmdIf          -> if Expr then Cmd | if Expr then Cmd else Cmd
```

Comando condicional com else opcional; pode produzir o conhecido else pendurado.

### Linha 29

```text
CmdWhile       -> while Expr do Cmd
```

Repetição while com uma expressão e um comando após do.

### Linha 30

```text
CmdFor         -> for id := Expr Direcao Expr do Cmd
```

Laço for com variável, valor inicial, direção, valor final e comando.

### Linha 31

```text
Direcao        -> to | downto
```

Direção crescente to ou decrescente downto.

### Linha 32

```text
CmdRepeat      -> repeat ListaCmd until Expr
```

Laço repeat com lista de comandos e condição após until.

### Linha 34

```text
Expr           -> ExprSimples | ExprSimples OpRel ExprSimples
```

Expressão simples ou duas expressões simples ligadas por um operador relacional.

### Linha 35

```text
ExprSimples    -> Termo | Sinal Termo | ExprSimples OpAd Termo
```

Soma/subtração/or ficam neste nível; sinal unário pode iniciar uma expressão simples.

### Linha 36

```text
Termo          -> Fator | Termo OpMul Fator
```

Multiplicação/divisão/div/mod/and ficam neste nível, com prioridade sobre soma.

### Linha 37

```text
Fator          -> id | id ( ListaExpr ) | num_int | num_real | texto | true | false
```

Peças básicas: identificadores, chamadas, números, texto e booleanos.

### Linha 38

```text
                  | ( Expr ) | not Fator
```

Continua Fator com expressão entre parênteses ou not aplicado a outro fator.

### Linha 39

```text
ListaExpr      -> Expr | Expr , ListaExpr
```

Uma expressão ou expressões separadas por vírgulas, usadas em chamadas.

### Linha 40

```text
Sinal          -> + | -
```

Sinal unário: mais ou menos.

### Linha 41

```text
OpRel          -> = | <> | < | > | <= | >=
```

Operadores relacionais disponíveis.

### Linha 42

```text
OpAd           -> + | - | or
```

Operadores aditivos, incluindo or.

### Linha 43

```text
OpMul          -> * | / | div | mod | and
```

Operadores multiplicativos, incluindo div, mod e and.
