# Comandos e scripts: botões para o mesmo programa

O Makefile e os arquivos bat não reconhecem Pascal. Eles apenas chamam o compilador,
o FLEX ou o executável, poupando digitação.

## Makefile, de cima para baixo

`CC ?= cc`: escolhe um compilador C padrão se não houver outro configurado.
`CFLAGS ?= ...`: escolhe padrão C11, avisos e otimização.
`TARGET = main`: nome do executável. `SOURCES` lista os cinco arquivos C;
`HEADERS` lista as declarações compartilhadas.

`.PHONY` avisa que nomes como test e demo são tarefas, não arquivos a procurar.
`all: $(TARGET)` faz a tarefa padrão pedir o executável.
`$(TARGET): $(SOURCES) $(HEADERS)` diz de quais arquivos o executável depende.
A linha com `$(CC)` chama o compilador; `$@` é o nome do alvo, main.

`flex:` chama `flex -o lex.yy.c pascal.l`. É necessário só após alterar as regras
do léxico. Esse comando sobrescreve o arquivo gerado, não o pascal.l.

`test:` primeiro garante que main foi compilado. Depois inicia status=0 e percorre
os arquivos válidos. Cada um deve retornar 0. Se não retornar, marca status=1.
Depois percorre os inválidos: cada um deve retornar exatamente 1. Retorno 0 seria
aceitação incorreta; outro código seria falha operacional. No fim `exit` entrega
o status da suíte ao terminal. `>/dev/null` oculta as saídas longas de cada teste.
`$$` permite que o Make entregue um `$` ao shell; as barras no fim das linhas
fazem o shell continuar o mesmo comando. Nenhum desses laços é o CYK.

`demo:` executa o teste do professor com -a. `passos:` executa o exemplo pequeno
com -g, -p e -a. `clean:` remove executáveis e a saída passo_a_passo.txt; não
apaga os arquivos C nem as regras.

## Scripts Windows

- `COMPILAR.bat`: chama gcc com main.c, gramatica.c, cyk.c, diagnostico.c e
  lex.yy.c. `-o main.exe` escolhe o nome de saída; `pause` aguarda uma tecla.
- `RUN FLEX.bat`: chama o gerador FLEX e depois espera uma tecla.
- `RUN TESTE.bat`: executa o teste do professor com -a e espera uma tecla.
- `RUN PASSO A PASSO.bat`: usa -g -p -a no exemplo pequeno; `>` salva a saída
  em passo_a_passo.txt e `notepad` abre esse texto no Bloco de Notas.
- `testes/rodar_testes.bat`: muda para src e executa os arquivos válidos e
  inválidos; `> nul` esconde a saída e `errorlevel` consulta o retorno.
  Esse script antigo trata qualquer retorno não zero como rejeição nos inválidos;
  o Makefile é mais estrito e distingue retorno 1 de falha operacional.

Execute os bat a partir das respectivas pastas indicadas no LEIAME. Eles são
exclusivos do Windows. No Mac/Linux use make, make test, make demo e make passos.
