# Diário de Registro de Uso de IA

Este documento registra as etapas realizadas manualmente pela equipe e as interações com ferramentas de Inteligência Artificial durante o desenvolvimento do projeto **Pong Interativo com `bibtela` em ANSI C**, para a disciplina de **Programação Estruturada** (Prof. Jose Eleudson Gurgel Queiroz).

## Equipe
- **Samuel Moreira Alencar**
- **Luidi** (`Patomer27`)
- **Sávio** (`saviogmzzz`)

---

## Trabalho Realizado Manualmente pela Equipe (Sem IA)

- **Estudo do roteiro e arquitetura modular (Samuel, Luidi e Sávio):** análise do modelo de matriz de tela do roteiro prático da disciplina e definição da divisão entre a biblioteca de interface (`bibtela.h` / `bibtela.c`) e a lógica do jogo (`main.c`).
- **Definição das regras e mecânicas do Pong (Samuel, Luidi e Sávio):** escolha da meta de 7 pontos, controles locais (`W/S` para o Jogador 1 e `Setas` para o Jogador 2), três níveis de dificuldade para a CPU, aceleração gradual da bola e variação do ângulo de rebote conforme o ponto de impacto na raquete.
- **Testes em diferentes terminais e diagnóstico de problemas (Samuel, Luidi e Sávio):** execução e gravação de testes no Prompt de Comando e no Windows Terminal em janelas maximizadas, identificando o alinhamento no canto superior esquerdo na primeira versão e os engasgos de taxa de quadros e repetição de teclado na segunda versão.
- **Revisão de código, compilação e documentação (Samuel, Luidi e Sávio):** inspeção das funções em ANSI C (`-ansi -Wall -Wextra -pedantic`), ajustes nos textos de instruções, revisão do `README.md` e organização do repositório no GitHub.

---

## Registro de Interações com IA

### Interação #01 — Estruturação da `bibtela`, implementação base do Pong e compilação no Windows
- **Data:** 30/11/2026
- **Hora aproximada:** 14:01 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Configurar a integração com PDCurses no MinGW/Windows, expandir a biblioteca `bibtela` (`bibtela.h` e `bibtela.c`) em ANSI C com entrada não bloqueante, cores, movimentação de raquetes e placar, e implementar a primeira versão funcional do jogo Pong (`main.c`).

#### Prompt utilizado:
```text
Desenvolva a estrutura base do projeto Pong Interativo em linguagem ANSI C para a disciplina de Programação Estruturada (equipe: Samuel Moreira Alencar, Luidi e Sávio):
1. Atualize a biblioteca bibtela (bibtela.h e bibtela.c) preservando a matriz de caracteres e adicionando funções modulares em português para leitura de teclado sem bloqueio (nodelay, keypad, noecho, curs_set), suporte a cores (start_color, init_pair), movimentação de raquetes dentro dos limites da matriz e desenho de placar e menu.
2. Implemente o jogo Pong em main.c com placar no topo, colisões da bola com bordas e raquetes (variando o ângulo de rebote conforme o ponto de impacto), aumento gradual de velocidade, modo 1 Jogador (CPU com dificuldade ajustável) e 2 Jogadores (W/S vs Setas), pausa e opção de nova partida.
3. Configure a compilação no Windows com MinGW/GCC e PDCurses em padrão ANSI C (-ansi -Wall -Wextra -pedantic) e crie o roteiro de configuração do ambiente.
```

#### Validação realizada pela equipe:
- Verificação da instalação do `MinGW` (`GCC 6.3.0`) e da biblioteca **PDCurses 3.4**, compilação estática de `pong.exe` sem avisos e testes manuais de movimentação e colisão.

---

### Interação #02 — Centralização da TUI, fluidez a ~60 FPS e animação de ponto
- **Data:** 30/11/2026
- **Hora aproximada:** 14:30 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Centralizar a matriz na janela real do terminal usando `getmaxyx`, compensar a proporção vertical/horizontal dos caracteres para suavizar diagonais e adicionar efeito visual ao marcar ponto nas laterais.

#### Prompt utilizado:
```text
Aplique as seguintes melhorias no projeto Pong em ANSI C:
1. Centralize horizontalmente e verticalmente a interface TUI na janela do terminal utilizando getmaxyx(stdscr, ...), reorganizando o layout para aproveitar bem a altura útil da janela.
2. Ajuste a taxa de atualização do loop principal e compense a proporção ~1:2 dos caracteres do terminal usando coordenadas fracionárias (double) para deixar o movimento diagonal da bola e das raquetes mais contínuo.
3. Adicione uma animação curta ao marcar ponto nas laterais esquerda ou direita, exibindo partículas no ponto de impacto e piscando a borda lateral atingida e o placar antes do próximo saque.
```

#### Validação realizada pela equipe:
- Testes visuais em janelas redimensionadas do Windows Terminal para confirmar a centralização e o alinhamento do placar, rede e bordas.

---

### Interação #03 — Otimização de renderização e leitura contínua de teclado no Windows
- **Data:** 30/11/2026
- **Hora aproximada:** 16:17 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Corrigir o engasgo observado pela equipe durante os testes em vídeo no Windows Terminal, evitando redesenhar toda a tela a cada quadro e eliminando o atraso de repetição de teclas.

#### Prompt utilizado:
```text
Com base nos testes do jogo em execução no Windows Terminal, corrija o travamento de quadros e a resposta das raquetes:
1. Elimine o atraso de repetição de teclas do sistema operacional combinando GetAsyncKeyState no Windows (para movimentação simultânea das raquetes) com getch() para teclas de controle como pausar, confirmar e sair.
2. Evite redesenhar toda a matriz do terminal a cada frame, atualizando apenas as células modificadas desde o quadro anterior, e mantenha o movimento contínuo da bola nos dois eixos antes de arredondar para a matriz.
```

#### Validação realizada pela equipe:
- Implementação do buffer sombra em `tela_renderizar` e teste prático de resposta simultânea das duas raquetes no modo 2 Jogadores.

---

### Interação #04 — Revisão final de desempenho e testes de estabilidade
- **Data:** 09/12/2026
- **Hora aproximada:** 10:28 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Concluir a integração da leitura contínua de teclado no `main.c`, validar a estabilidade da bola em velocidades altas e revisar os critérios da atividade.

#### Prompt utilizado:
```text
Revise o comportamento da bola e das raquetes após a otimização de renderização, verifique se todos os requisitos da especificação da disciplina foram atendidos (placar no topo, colisões, movimentação de ambas as raquetes, nova partida e documentação) e aponte possíveis melhorias de desempenho ou correções de bugs.
```

#### Validação realizada pela equipe:
- Recompilação completa via `compilar.bat` sem avisos em ANSI C e testes de partida até o placar final (7 pontos).

---

### Interação #05 — Refatoração estrutural, limpeza e suporte ao Linux (`ncurses`)
- **Data:** 12/12/2026
- **Hora aproximada:** 00:06 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Simplificar a arquitetura do `main.c` e da `bibtela`, limpar o fundo da janela de pausa e corrigir a temporização e movimentação de raquetes para compilação também em ambientes Linux com `ncurses`.

#### Prompt utilizado:
```text
Refatore o código do projeto Pong mantendo todas as funcionalidades visuais e de jogabilidade (cores, menu, modos 1P/2P, ângulo de rebote, aceleração gradual, rastro, animação de ponto e centralização), aplicando as seguintes melhorias:
1. Adicione tela_preencher_retangulo na bibtela para limpar o fundo interno da caixa de pausa e remova dependências não utilizadas.
2. Simplifique as estruturas e o fluxo principal do main.c (struct Quadra, enum EstadoFluxo, passo fixo de ~60 FPS e leitura de entradas separada), corrigindo também a temporização e o movimento das raquetes no fallback para Linux/ncurses.
3. Atualize o README.md com o resumo das funções e o link do repositório.
```

#### Validação realizada pela equipe:
- Execução dos testes de compilação com `gcc -ansi -Wall -Wextra -pedantic -O2`, conferência do `Makefile` e validação final do executável `pong.exe`.
