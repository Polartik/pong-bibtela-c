# Diário de Registro de Uso de IA

Este documento registra todas as interações da equipe com ferramentas de Inteligência Artificial durante o desenvolvimento do projeto **Pong Interativo com `bibtela` em ANSI C**, para a disciplina de **Programação Estruturada** (Prof. Jose Eleudson Gurgel Queiroz).

## Equipe
- **Samuel Moreira Alencar**
- **Luidi** (`Patomer27`)
- **Sávio** (`saviogmzzz`)

---

## Registro de Interações

### Interação #01 — Estruturação completa, expansão da `bibtela`, implementação do Pong, compilação e documentação
- **Data:** 30/11/2026
- **Hora aproximada:** 14:01 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity (IDE agêntica)
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Verificar o ambiente MinGW/curses no Windows, criar e expandir a biblioteca `bibtela` (`bibtela.h` e `bibtela.c`) em ANSI C, implementar o jogo Pong interativo (`main.c`), compilar o executável `pong.exe`, gerar a documentação obrigatória e versionar o projeto no Git/GitHub.

#### Prompt utilizado na íntegra:
```text
Você vai desenvolver um projeto completo em linguagem C (ANSI C) dentro do diretório:
C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong

### 1. Contexto e Especificação da Tarefa
- Disciplina: Programação Estruturada (Professor: Jose Eleudson Gurgel Queiroz)
- Idioma do código, comentários, interface e documentação: Português (Pt-Br)
- Equipe (3 integrantes): Samuel Moreira Alencar, Luidi (Patomer27) e Sávio (saviogmzzz)

Enunciado original da atividade:
"""
1. Forme uma equipe de no máximo 3 integrantes;
2. Estudem o Roteiro Prático: Programação Estruturada, Matrizes e Interfaces TUI com a Biblioteca bibtela em ANSI C, especialmente o código do jogo Pong não interativo;
3. Pesquisem como utilizar teclas de movimentação com a biblioteca ncurses;
4. Crie na bibtela as funções necessárias para movimentação das raquetes e interação com o usuário, criando assim a versão da biblioteca da equipe;
5. Utilize as funções de interação e movimentação criadas na bibtela para programar o jogo pong de forma interativa;
6. Suba na tarefa o arquivo zip com código do projeto. Se houver, suba também o diário de registro de uso de IA e o roteiro de configuração do ambiente de desenvolvimento utilizado pela equipe.

Observações:
- O programa deve exibir o placar no topo da matriz, tratar colisões da bola com bordas e raquetes, movimentar ambas as raquetes e deve permitir uma nova partida.
- Se a equipe utilizar IA, deve registrar cada interação com data, hora, modelo e versão utilizado, quem foi o integrante da equipe que utilizou e registrando todos os prompts utilizados em um texto a ser entregue com o código final do projeto. Informe também o passo a passo para configurar o ambiente de desenvolvimento com IA utilizado.
- Critérios de avaliação: atualização da bibtela (2,0 pts), jogo Pong funcional usando a bibtela adaptada (3,0 pts), arguição oral individual (3,0 pts) e inovação na interface/interação (2,0 pts).
"""

### 2. Requisitos Técnicos de Implementação e Compilação
1. Arquivos base: Verifique primeiro se já existem arquivos na pasta C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong (como bibtela.h, bibtela.c ou código base do Pong). Se existirem, preserve a estrutura da matriz de tela da bibtela e expanda-a. Se não existirem, crie bibtela.h e bibtela.c baseados no padrão TUI com matriz de caracteres em ANSI C integrado ao ncurses / pdcurses.
2. Atualização da bibtela: Adicione funções claras, modulares e bem comentadas em português para:
   - Inicializar e encerrar o modo interativo de teclado sem bloqueio (nodelay / timeout, keypad, noecho, curs_set(0)).
   - Capturar entrada do usuário (teclas de movimentação e controle).
   - Atualizar e desenhar a matriz da tela com suporte a cores (start_color, init_pair).
   - Movimentar raquetes dentro dos limites da matriz e desenhar placar/menus.
3. Jogo Pong (main.c):
   - Exibir o placar atualizado no topo da matriz.
   - Tratar colisões da bola com bordas superior/inferior, pontuação nas laterais e rebote nas raquetes (com variação de ângulo/velocidade conforme o ponto de impacto).
   - Movimentação fluida de ambas as raquetes (ex.: W/S para Jogador 1 e Seta Cima/Seta Baixo para Jogador 2, além de tecla para pausar e sair).
   - Tela de fim de partida com opção de iniciar uma nova partida sem fechar o programa.
4. Inovações (para garantir os 2,0 pontos de inovação):
   - Menu inicial interativo com seleção de modo: 1 Jogador (vs. CPU com dificuldade ajustável) ou 2 Jogadores (Local).
   - Uso de cores via ncurses/pdcurses para bordas, raquetes, bola, placar e mensagens.
   - Efeito visual simples ou aumento gradual da velocidade da bola a cada rebatida.
5. Compilação no Windows (MinGW / GCC):
   - Verifique como a biblioteca ncurses ou pdcurses está instalada no MinGW deste computador Windows.
   - Compile o projeto gerando obrigatoriamente o executável pong.exe dentro de C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong\pong.exe sem erros de compilação.
   - Inclua um Makefile ou script compilar.bat com o comando exato usado para compilar.

### 3. Documentação Obrigatória na Pasta
Crie os seguintes arquivos na raiz do projeto:
1. DIARIO_USO_IA.md: Registro formal contendo data (30/11/2026), hora aproximada, ferramenta/modelo/versão utilizados (Antigravity / Gemini 4 Hydrogen High e Gemini), integrante responsável (Samuel Moreira Alencar) e o registro integral dos prompts utilizados até aqui, deixando um modelo pronto no final caso a equipe faça novos prompts.
2. ROTEIRO_AMBIENTE.md: Passo a passo claro de como configurar o ambiente de desenvolvimento (MinGW/GCC, biblioteca ncurses/pdcurses no Windows, VS Code e Antigravity) e como compilar e executar o pong.exe.
3. README.md: Visão geral do projeto, integrantes da equipe, controles do jogo, resumo das funções adicionadas na bibtela (para facilitar o estudo para a arguição oral) e instruções de compilação.

### 4. Instruções de Git e GitHub (executar após finalizar e testar o projeto)
1. Verifique se o Git já está inicializado na pasta C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong; se não estiver, rode git init.
2. Crie ou atualize um arquivo .gitignore adequado para projetos em C/Windows (ignorando arquivos temporários de compilação como .o e .obj, mas mantendo todos os arquivos-fonte .c, .h, o executável pong.exe, Makefile/compilar.bat, DIARIO_USO_IA.md, ROTEIRO_AMBIENTE.md e README.md).
3. Confira se o nome e o e-mail do usuário Git estão configurados localmente; se não estiverem, configure com o nome "Samuel Moreira Alencar" antes do commit.
4. Adicione todos os arquivos relevantes do projeto com git add . e realize o commit inicial com a mensagem: feat: implementa jogo Pong interativo em C com bibtela e ncurses.
5. Renomeie a branch principal para main (git branch -M main), adicione o repositório remoto origin apontando para https://github.com/Polartik/pong-bibtela-c.git e envie os arquivos com git push -u origin main.
6. Ao final, mostre a saída do git status, liste os arquivos gerados e explique brevemente cada função criada na bibtela e no main.c.
```

#### Resultados e validação realizados pela equipe:
- Verificação da instalação do `MinGW` (`GCC 6.3.0`) em `C:\MinGW` e instalação da biblioteca **PDCurses 3.4** (`mingw32-libpdcurses` e `mingw32-pdcurses`) via `mingw-get`.
- Criação e revisão de `bibtela.h`, `bibtela.c` e `main.c` em **ANSI C (`-ansi -Wall -Wextra -pedantic`)** sem erros nem avisos.
- Execução de testes unitários automatizados sobre manipulação da matriz, limites das raquetes e renderização de placar na `bibtela`.
- Geração do executável `pong.exe` ligado estaticamente com `libpdcurses.a` (sem necessidade de DLLs externas para execução).

---

## Modelo para Novas Interações (Copiar e Preencher)

Caso algum integrante da equipe realize novas consultas à IA para ajustes, testes ou preparação da arguição oral, adicione uma nova seção abaixo seguindo o modelo:

```markdown
### Interação #XX — [Título breve da interação]
- **Data:** DD/MM/AAAA
- **Hora aproximada:** HH:MM (UTC-3)
- **Ferramenta / Plataforma:** [Ex.: Antigravity / ChatGPT / Gemini Web / Copilot]
- **Modelo / Versão:** [Ex.: Gemini 4 Hydrogen (High) / GPT-x / etc.]
- **Integrante responsável:** [Nome completo do integrante]
- **Objetivo:** [Resumo objetivo do que foi solicitado]

#### Prompt utilizado na íntegra:
```text
[Cole aqui o texto exato do prompt enviado à IA]
```

#### Observações / Ajustes feitos pelo integrante:
- [Descreva brevemente o que foi aproveitado, corrigido ou validado no código]
```
