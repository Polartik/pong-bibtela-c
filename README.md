# Pong Interativo em ANSI C com `bibtela` e `ncurses` / `pdcurses`

**Repositório GitHub:** https://github.com/Polartik/pong-bibtela-c

Projeto desenvolvido para a disciplina de **Programação Estruturada** (Prof. **Jose Eleudson Gurgel Queiroz**), expandindo a biblioteca de interface textual baseada em matriz de caracteres (`bibtela`) com suporte a entrada não bloqueante, cores, controle de quadros, movimentação de raquetes, placar dinâmico e menus interativos.

## Equipe
- **Samuel Moreira Alencar**
- **Luidi** (`Patomer27`)
- **Sávio** (`saviogmzzz`)

---

## Visão Geral e Inovações Implementadas

1. **Menu Inicial Interativo:** seleção de modo entre **1 Jogador vs. CPU** (com 3 níveis de dificuldade: Fácil, Médio e Difícil), **2 Jogadores (Local)** e tela de **Instruções e Controles**.
2. **Suporte Completo a Cores:** bordas, placar, raquetes de cada jogador, rede central, bola, mensagens de alerta e destaques de menu renderizados com pares de cores do `curses`.
3. **Física Aprimorada e Efeitos Visuais:**
   - Rebote nas raquetes com **variação de ângulo** proporcional ao ponto de impacto (centro = tiro reto; extremidades = ângulo aberto).
   - **Aceleração gradual** da velocidade da bola a cada rebatida no *rally* (de `100%` até `185%`), com verificação direta de cruzamento da coluna das raquetes.
   - **Rastro visual da bola** (`O`, `*`, `.`), destaque nas bordas superior/inferior ao quicar e **animação de explosão de partículas + piscar de borda lateral e placar** ao marcar ponto.
4. **Interface Centralizada e Responsiva (~60 FPS):** uso de `getmaxyx(stdscr, ...)` para centralizar vertical e horizontalmente a matriz na janela do terminal, adaptando a área útil (`24x80` até `34x108`) sem espaços vazios excessivos, com compensação de proporção `1:2` para diagonais contínuas e movimentação suave das raquetes.

---

## Controles do Jogo

| Ação | Tecla(s) |
| :--- | :--- |
| Navegar nos menus | `Setas Cima/Baixo` ou `W` / `S` |
| Confirmar opção | `Enter` ou `Espaço` |
| Mover Raquete Jogador 1 (Esquerda) | `W` (subir) e `S` (descer) *(ou Setas no modo 1P)* |
| Mover Raquete Jogador 2 (Direita, modo 2P) | `Seta Cima` e `Seta Baixo` |
| Pausar / Retomar partida | `P` |
| Voltar ao menu / Sair | `ESC` ou `Q` |

---

## Resumo da Arquitetura e Funções (Guia para Arguição Oral)

### 1. Biblioteca `bibtela` ([`bibtela.h`](bibtela.h) e [`bibtela.c`](bibtela.c))

A `bibtela` mantém uma matriz lógica de caracteres `char matriz[34][108]` acompanhada de uma matriz paralela `int cores[34][108]` na `struct Tela`, adaptando `linhas` (`24..34`) e `colunas` (`80..108`) ao terminal real, além da `struct Raquete`. Toda a lógica de desenho escreve primeiro na matriz em memória e só depois sincroniza com o centro da janela do terminal.

#### Ciclo de vida e leitura de teclado
- `tela_inicializar(Tela *tela, int atraso_ms)`: inicia o modo `curses` (`initscr`), desabilita buffer de linha (`cbreak`), oculta o eco de teclas (`noecho`), ativa teclas especiais como setas (`keypad`), esconde o cursor (`curs_set(0)`), configura a paleta de cores (`start_color` + `init_pair`), ajusta as dimensões da matriz ao terminal e define o bloqueio inicial do teclado.
- `tela_atualizar_dimensoes(Tela *tela)`: lê o tamanho real da janela via `getmaxyx(stdscr, ...)` e ajusta `tela->linhas` e `tela->colunas` entre `24x80` e `34x108`.
- `tela_encerrar(void)`: restaura o terminal ao estado normal (`nocbreak`, `echo`, `curs_set(1)`, `endwin`).
- `tela_configurar_bloqueio(int atraso_ms)`: alterna dinamicamente entre entrada não bloqueante (`nodelay(stdscr, TRUE)` quando `0`, usada durante a partida), espera limitada (`timeout(ms)` quando `> 0`, usada em menus para economizar CPU) e modo bloqueante (`< 0`).
- `tela_capturar_tecla(void)`: lê uma tecla via `getch()`, ignorando `KEY_RESIZE`, normalizando variações de `Enter` (`\r`, `\n`, `KEY_ENTER`) para `TECLA_ENTER` e retornando `TECLA_NENHUMA` (`ERR`) se nenhuma tecla foi pressionada.
- `tela_tecla_pressionada(int codigo_tecla)` e `tela_suporta_leitura_continua(void)`: permitem leitura contínua em tempo real das teclas de movimentação no Windows (`GetAsyncKeyState`) sem depender do atraso de repetição do sistema operacional.
- `tela_aguardar_ms(int ms)`: pausa a execução pelo tempo informado (`Sleep` no Windows / `napms` no Linux) para manter o ritmo fixo de ~60 FPS (`FRAME_MS = 16`).

#### Manipulação da matriz e renderização
- `tela_limpar_matriz(Tela *tela)`: preenche a matriz de caracteres com espaços `' '` e zera a matriz de cores.
- `tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor)`: grava um caractere e sua cor verificando os limites ativos `[0..linhas-1]` e `[0..colunas-1]` (evitando invasão de memória).
- `tela_escrever_texto(...)` e `tela_escrever_centralizado(...)`: escrevem textos completos reutilizando `tela_definir_caractere` com alinhamento automático.
- `tela_preencher_retangulo(...)`: preenche uma região retangular da matriz com um caractere e cor (usada, por exemplo, para limpar o fundo interno da caixa de pausa).
- `tela_desenhar_retangulo(...)` e `tela_desenhar_linha_vertical_pontilhada(...)`: constroem molduras, caixas de menu e a rede central da quadra.
- `tela_renderizar(const Tela *tela)` e `tela_invalidar_render(void)`: centralizam a matriz com `getmaxyx(stdscr, ...)` e usam **renderização diferencial** (buffer sombra) para chamar `mvaddch()` apenas nas células que mudaram desde o quadro anterior, eliminando travamentos no Windows Terminal.

#### Elementos específicos do Pong
- `tela_inicializar_raquete(...)`: inicializa posição `(x, y)`, altura, cor e símbolo de uma `Raquete`.
- `tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max)`: desloca a raquete verticalmente impedindo que ultrapasse a borda superior (`lin_min`) ou inferior (`lin_max - altura + 1`).
- `tela_desenhar_raquete(Tela *tela, const Raquete *raquete)`: insere os caracteres da raquete na matriz da tela.
- `tela_desenhar_placar(...)` e `tela_desenhar_placar_destaque(...)`: renderizam o placar nas duas primeiras linhas da matriz (`linha 0` e `linha 1`), com nomes dos jogadores, pontos, meta, velocidade percentual, *rally* e cores configuráveis para destaque ao pontuar.
- `tela_exibir_menu(...)`: constrói e controla um menu navegável centralizado vertical e horizontalmente com retorno do índice selecionado.

### 2. Programa Principal ([`main.c`](main.c))
- `arredondar`: converte posições `double` para o inteiro mais próximo em ANSI C.
- `calcular_quadra` / `inicializar_partida` / `lancar_bola`: preenchem a `struct Quadra` (7 campos) conforme a `Tela` e configuram o saque com compensação de proporção `1:2` (`ASPECTO_TERMINAL`).
- `ler_entradas_partida`: concentra a leitura de controle (`P`, `Q`, `ESC`) via `getch()` e a movimentação das raquetes (`GetAsyncKeyState` no Windows e *fallback* de 1 linha por evento via `tela_mover_raquete` no Linux).
- `mover_raquete_suave`: converte deslocamentos contínuos de passo fixo (`DT_FIXO = 0.016`) para posições inteiras validadas por `tela_mover_raquete`.
- `aplicar_rebote_raquete`: calcula o ponto de impacto relativo na raquete para definir o novo ângulo de saída e incrementa gradualmente a velocidade da bola.
- `atualizar_cpu`: controla a raquete direita com movimento contínuo no modo 1 Jogador em três níveis de dificuldade.
- `animar_ponto_lateral`: executa explosão de partículas no ponto de impacto e pisca a borda lateral atingida e o placar quando um ponto é marcado.
- `atualizar_bola`: atualiza `x` e `y` com passo fixo (~60 FPS), tratando colisões com bordas superior/inferior, verificação direta de cruzamento nas raquetes e pontuação lateral.
- `executar_partida`, `exibir_pausa`, `exibir_fim_de_partida` e `exibir_instrucoes`: gerenciam o loop linear da partida e telas auxiliares centralizadas usando `enum EstadoFluxo` (`FLUXO_CONTINUAR`, `FLUXO_REINICIAR`, `FLUXO_MENU`, `FLUXO_SAIR`).

---

## Compilação e Execução

Consulte também o passo a passo completo do ambiente em [`ROTEIRO_AMBIENTE.md`](ROTEIRO_AMBIENTE.md).

### Windows (MinGW + PDCurses)
```powershell
gcc -ansi -Wall -Wextra -pedantic -O2 main.c bibtela.c -o pong.exe -static -lpdcurses -lm
```
Ou execute diretamente:
```bat
compilar.bat
```
Para iniciar o jogo:
```powershell
.\pong.exe
```

### Linux (GCC + ncurses)
```bash
make
./pong
```
