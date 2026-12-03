CC ?= cc
CFLAGS ?= -std=gnu11 -Wall -Wextra -Wpedantic -O2

TARGET = main
SOURCES = main.c gramatica.c cyk.c diagnostico.c lex.yy.c
HEADERS = tokens.h gramatica.h cyk.h diagnostico.h

.PHONY: all test demo passos flex clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

# Usa o lex.yy.c ja entregue; este alvo so e necessario apos mudar pascal.l.
flex:
	flex -o lex.yy.c pascal.l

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

demo: $(TARGET)
	./$(TARGET) -a ../testes/validos/01_teste_professor.pas

passos: $(TARGET)
	./$(TARGET) -g -p -a exemplo.pas

clean:
	rm -f $(TARGET) main.exe passo_a_passo.txt
