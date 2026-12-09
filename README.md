# Reconhecedor de miniPascal com CYK

Trabalho final de Linguagens Formais e Autômatos (UDESC, prof. Leandro Israel Pinto).

## O que o trabalho pedia

Fazer um programa que **lê um código em miniPascal e diz se ele é válido ou não**, usando um dos
algoritmos de reconhecimento vistos em aula, e **mostrar os passos** desse algoritmo funcionando.

## O que foi feito

O reconhecimento acontece em duas etapas:

1. **Análise léxica (flex):** o arquivo `.pas` é quebrado em tokens (`begin`, `id`, `:=`, `num_int`...).
   O flex gera um autômato finito que faz isso. Caractere inválido já é rejeitado aqui.
2. **Análise sintática (CYK):** escrevemos uma gramática livre de contexto do miniPascal
   ([gramatica.txt](ENTREGA/src/gramatica.txt)). O programa simplifica essa gramática, converte para a
   **Forma Normal de Chomsky** e roda o **algoritmo CYK** sobre os tokens. Se o símbolo inicial
   aparece no topo da tabela, o programa é aceito.

Extras:

- Mostra a conversão para FNC, a tabela do CYK passo a passo e a árvore de derivação.
- Quando rejeita, indica a **linha** e o que era **esperado** naquele ponto.

## Como rodar

Tudo fica em `ENTREGA/src`. Precisa só de um compilador C (o `lex.yy.c` já vem pronto).

**Windows**

```
cd ENTREGA\src
COMPILAR.bat
main.exe ..\testes\validos\02_enunciado.pas
```

**Linux / macOS**

```sh
cd ENTREGA/src
make
./main ../testes/validos/02_enunciado.pas
make test
```

**Opções**

```
main [-g] [-p] [-a] arquivo.pas
  -g   conversão da gramática para FNC
  -p   CYK passo a passo
  -a   árvore de derivação
```

Para ver tudo num exemplo pequeno: `main -g -p -a exemplo.pas`.
