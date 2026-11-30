# Roteiro de Configuração do Ambiente de Desenvolvimento

Este guia descreve passo a passo como configurar o ambiente utilizado pela equipe (**Samuel Moreira Alencar**, **Luidi** e **Sávio**) para desenvolver, compilar e executar o projeto **Pong Interativo com `bibtela` em ANSI C** no Windows (e alternativa em Linux).

---

## 1. Instalação do Compilador C (MinGW / GCC) no Windows

1. Baixe o instalador oficial **MinGW Installation Manager (`mingw-get-setup.exe`)** no site oficial do MinGW (`osdn.net` / `sourceforge.net/projects/mingw`).
2. Execute o instalador e mantenha o diretório padrão:
   - `C:\MinGW`
3. No gerenciador gráfico do MinGW, marque para instalação:
   - `mingw32-base` (inclui o compilador `gcc.exe`)
   - `mingw32-make` (opcional, para usar `Makefile`)
4. Adicione `C:\MinGW\bin` às **Variáveis de Ambiente do Windows (`PATH`)**:
   - Pressione `Win + S` e abra **Editar as variáveis de ambiente do sistema**.
   - Clique em **Variáveis de Ambiente...**.
   - Em **Variáveis do sistema**, selecione `Path` -> **Editar** -> **Novo** -> adicione `C:\MinGW\bin`.
5. Abra um novo terminal (Prompt de Comando ou PowerShell) e valide:
   ```powershell
   gcc --version
   ```
   Saída esperada no ambiente da equipe: `gcc.exe (MinGW.org GCC-6.3.0-1) 6.3.0`.

---

## 2. Instalação da Biblioteca `pdcurses` (equivalente `ncurses` no Windows)

No Windows com MinGW tradicional, utiliza-se o **PDCurses** (implementação compatível com a API X/Open Curses e `ncurses`).

1. Com o `C:\MinGW\bin` no `PATH`, execute no terminal:
   ```powershell
   mingw-get install mingw32-libpdcurses mingw32-pdcurses
   ```
2. Verifique se os arquivos abaixo foram instalados corretamente:
   - Cabeçalho: `C:\MinGW\include\curses.h`
   - Biblioteca estática: `C:\MinGW\lib\libpdcurses.a`
   - Biblioteca dinâmica: `C:\MinGW\bin\libpdcurses.dll`

> **Observação para Linux / WSL / MSYS2:**  
> Em distribuições Linux baseadas em Debian/Ubuntu, instale o `ncurses` com:
> ```bash
> sudo apt update && sudo apt install build-essential libncurses5-dev libncursesw5-dev
> ```
> O arquivo `bibtela.h` detecta o sistema operacional automaticamente (`<curses.h>` no Windows/MinGW e `<ncurses.h>` no Linux).

---

## 3. Configuração do VS Code (Opcional para Edição Manual)

1. Instale o **Visual Studio Code**.
2. Instale a extensão oficial **C/C++ (`ms-vscode.cpptools`)** da Microsoft.
3. Abra a pasta do projeto (`projeto-ping-pong`).
4. Caso a extensão peça o caminho do compilador/headers, aponte para `C:\MinGW\bin\gcc.exe` e inclua `C:\MinGW\include`.

---

## 4. Configuração do Ambiente com IA (Antigravity)

A equipe utilizou o **Antigravity** com o modelo **Gemini 4 Hydrogen (High) / Gemini** como ambiente assistido por IA para estruturação, revisão de ANSI C e testes.

1. Instale e abra o **Antigravity IDE** no Windows.
2. Faça login com a conta configurada e selecione o modelo **Gemini 4 Hydrogen (High)** no seletor de modelos.
3. Abra o diretório do projeto como workspace:
   - `C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong`
4. Utilize o terminal integrado do ambiente para compilar e validar os códigos gerados, garantindo que todas as alterações passem com `gcc -ansi -Wall -Wextra -pedantic`.
5. Registre cada prompt enviado, com data, hora, modelo e integrante responsável, no arquivo [`DIARIO_USO_IA.md`](DIARIO_USO_IA.md).

---

## 5. Como Compilar e Executar o `pong.exe`

### Opção A — Usando o script `compilar.bat` (Windows)
No diretório do projeto, execute:
```bat
compilar.bat
```

### Opção B — Comando direto do GCC (Windows / MinGW)
```powershell
gcc -ansi -Wall -Wextra -pedantic -O2 main.c bibtela.c -o pong.exe -static -lpdcurses -lm
```
> A flag `-static` vincula `libpdcurses.a` diretamente no executável, permitindo executar `pong.exe` em qualquer computador Windows sem precisar copiar arquivos `.dll`.

### Opção C — Usando `Makefile`
- No Windows (MinGW):
  ```powershell
  mingw32-make
  ```
- No Linux:
  ```bash
  make
  ```

### Executando o jogo
No terminal (Prompt de Comando, PowerShell ou Windows Terminal com tamanho mínimo de `80x24` caracteres):
```powershell
.\pong.exe
```
