@echo off
echo Compilando Projeto Pong Interativo (ANSI C + bibtela)...
gcc -ansi -Wall -Wextra -pedantic -O2 main.c bibtela.c -o pong.exe -static -lpdcurses -lm
if %errorlevel% neq 0 (
    echo Erro na compilacao! Verifique se o MinGW e o PDCurses estao configurados no PATH.
    exit /b %errorlevel%
)
echo Compilacao concluida com sucesso: pong.exe
