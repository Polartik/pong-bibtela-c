@echo off
echo Compilando Projeto Pong Grafico Win32 (ANSI C + bibtela)...
gcc -ansi -Wall -Wextra -pedantic -O2 main.c bibtela.c -o pong.exe -static -lgdi32 -luser32 -lm
if %errorlevel% neq 0 (
    echo Erro na compilacao! Verifique se o MinGW esta configurado no PATH.
    exit /b %errorlevel%
)
echo Compilacao concluida com sucesso: pong.exey