# O que há nas 1932 linhas automáticas de lex.yy.c

O arquivo veio da ferramenta FLEX, não foi escrito manualmente pelo grupo. As
regras autorais estão em pascal.l, que está explicado linha por linha nesta pasta.
No lex.yy.c desta cópia há notas de navegação antes dos blocos centrais. Os números
abaixo correspondem ao original, antes dessas notas.

| Linhas originais aproximadas | Papel |
|---|---|
| 1–268 | Definições de tipos, macros e estrutura do buffer de leitura. |
| 269–350 | Estado interno e funções de buffers; yyin é o arquivo lido. |
| 355 | yylineno começa em 1 e é atualizado ao consumir quebras de linha. |
| 386–575 | Tabelas numéricas do autômato geradas a partir das expressões regulares. |
| 590 | yytext aponta para o texto que acabou de casar com uma regra. |
| 612–777 | Declarações e macros de apoio, incluindo leitura do arquivo. |
| 778–1090 | Corpo de yylex: anda no autômato, escolhe uma regra e executa sua ação. |
| 883–952 | Ações copiadas de pascal.l, como return T_ID e return T_ERRO. |
| 1095–1723 | Recarga, troca e gerenciamento de buffers de caracteres. |
| 1724–1840 | Mensagens de erro e funções para consultar/ajustar estado do léxico. |
| 1840–1932 | Inicialização, limpeza (yylex_destroy) e funções de alocação. |

Na chamada `token = yylex()`, o analisador lê caracteres até determinar o maior
trecho que casa com uma regra. Prepara yytext e executa a ação daquela regra.
Se a ação retorna T_ID, por exemplo, yylex devolve esse número ao main. Espaços e
comentários têm ação vazia: continua procurando até achar um token ou fim do arquivo.
Um empate de comprimento é resolvido pela ordem das regras em pascal.l.

As tabelas yy_base, yy_nxt, yy_chk e outras são a codificação gerada das transições;
seus números não são os códigos de símbolos do nosso gramatica.c.
Da mesma forma, a pilha interna de buffers do FLEX não é uma pilha de reconhecimento
da sintaxe Pascal. Quem reconhece a sintaxe neste projeto é a tabela do CYK.

Os comandos #line no gerado ajudam a apontar erros de compilação para pascal.l.
Eles não são chamadas de função. Se rodar make flex, as notas inseridas no gerado
serão substituídas junto com ele; o pascal.l comentado e este guia permanecem.
