cd /d "%~dp0"
gcc -std=gnu99 -Wall -O2 -o main.exe main.c gramatica.c cyk.c diagnostico.c lex.yy.c
pause
