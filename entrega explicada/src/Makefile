# CÓPIA DE ESTUDO: veja também ../COMANDOS_EXPLICADOS.md.
# Compilador C padrão; ?= só atribui se a variável não tiver sido configurada.
CC ?= cc
# gnu99: aceita 'for (int i...)' até no GCC antigo do Code::Blocks; avisos e otimização.
CFLAGS ?= -std=gnu99 -Wall -Wextra -Wpedantic -O2

# Nome do executável que esta cópia de estudo vai produzir.
TARGET = main
# Arquivos de implementação que precisam ser compilados juntos.
SOURCES = main.c gramatica.c cyk.c diagnostico.c lex.yy.c
# Cabeçalhos que também podem exigir recompilação quando alterados.
HEADERS = tokens.h gramatica.h cyk.h diagnostico.h

# São nomes de tarefas, não arquivos comuns.
.PHONY: all test demo passos flex clean

# Tarefa padrão: primeiro garante que o executável exista e esteja atualizado.
all: $(TARGET)

# Dependências do executável; a receita abaixo só roda quando precisa recompilar.
$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

# Usa o lex.yy.c ja entregue; este alvo so e necessario apos mudar pascal.l.
# Botão para regerar o analisador de caracteres a partir das regras pascal.l.
flex:
	flex -o lex.yy.c pascal.l

# Botão para conferir válidos e inválidos. As linhas com barra final são um mesmo comando de shell.
test: $(TARGET)
	@status=0; \
	echo "Devem ser aceitos:"; \
	for file in ../testes/validos/*.pas; do \
		if ./$(TARGET) "$$file" >/dev/null; then \
			echo "  $$file  ok"; \
		else \
			echo "  $$file  ERRO"; status=1; \
		fi; \
	done; \
	echo "Devem ser rejeitados:"; \
	for file in ../testes/invalidos/*.pas; do \
		if ./$(TARGET) "$$file" >/dev/null; then \
			echo "  $$file  ERRO"; status=1; \
		else \
			code=$$?; \
			if [ "$$code" -eq 1 ]; then \
				echo "  $$file  ok"; \
			else \
				echo "  $$file  ERRO (codigo $$code)"; status=1; \
			fi; \
		fi; \
	done; \
	exit $$status

# Botão para o teste original do professor com árvore.
demo: $(TARGET)
	./$(TARGET) -a ../testes/validos/01_teste_professor.pas

# Botão para o exemplo pequeno com gramática, CYK detalhado e árvore.
passos: $(TARGET)
	./$(TARGET) -g -p -a exemplo.pas

# Botão para remover apenas os produtos gerados listados na linha abaixo.
clean:
	rm -f $(TARGET) main.exe passo_a_passo.txt
