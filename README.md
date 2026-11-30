# Pong Interativo em ANSI C com `bibtela` e `ncurses` / `pdcurses`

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
   - **Aceleração gradual** da velocidade da bola a cada rebatida no *rally* (de `100%` até `185%`), com subpassos de integração para evitar atravessamento das raquetes.
   - **Rastro visual da bola** (`O`, `*`, `.`) e destaque temporário das bordas superior/inferior no momento do quique.
4. **Placar no Topo da Matriz e Fluxo Contínuo:** exibição em tempo real do placar, meta de pontos (`7`), velocidade atual e contador de *rally*, além de tela de fim de partida com opção de iniciar nova partida sem fechar o programa.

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

A `bibtela` mantém uma matriz lógica de caracteres `char matriz[24][80]` acompanhada de uma matriz paralela `int cores[24][80]` na `struct Tela`, além da `struct Raquete`. Toda a lógica de desenho escreve primeiro na matriz em memória e só depois sincroniza com o terminal.

#### Ciclo de vida e leitura de teclado
- `tela_inicializar(Tela *tela, int atraso_ms)`: inicia o modo `curses` (`initscr`), desabilita buffer de linha (`cbreak`), oculta o eco de teclas (`noecho`), ativa teclas especiais como setas (`keypad`), esconde o cursor (`curs_set(0)`), configura a paleta de cores (`start_color` + `init_pair`) e define o bloqueio inicial do teclado.
- `tela_encerrar(void)`: restaura o terminal ao estado normal (`nocbreak`, `echo`, `curs_set(1)`, `endwin`).
- `tela_configurar_bloqueio(int atraso_ms)`: alterna dinamicamente entre entrada não bloqueante (`nodelay(stdscr, TRUE)` quando `0`, usada durante a partida), espera limitada (`timeout(ms)` quando `> 0`, usada em menus para economizar CPU) e modo bloqueante (`< 0`).
- `tela_capturar_tecla(void)`: lê uma tecla via `getch()`, normalizando variações de `Enter` (`\r`, `\n`, `KEY_ENTER`) para `TECLA_ENTER` e retornando `TECLA_NENHUMA` (`ERR`) se nenhuma tecla foi pressionada.
- `tela_aguardar_ms(int ms)`: pausa a execução em milissegundos usando `napms(ms)` para estabilizar a taxa de quadros (~30 FPS).

#### Manipulação da matriz e renderização
- `tela_limpar_matriz(Tela *tela)`: preenche a matriz de caracteres com espaços `' '` e zera a matriz de cores.
- `tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor)`: grava um caractere e sua cor verificando os limites `[0..23]` e `[0..79]` (evitando invasão de memória).
- `tela_escrever_texto(...)` e `tela_escrever_centralizado(...)`: escrevem textos completos com segurança e alinhamento automático.
- `tela_desenhar_retangulo(...)` e `tela_desenhar_linha_vertical_pontilhada(...)`: constroem molduras, caixas de menu e a rede central da quadra.
- `tela_renderizar(const Tela *tela)`: percorre a matriz lógica e aplica `attron(COLOR_PAIR(...))` + `mvaddch()` no buffer do `curses`, finalizando com `refresh()`.

#### Elementos específicos do Pong
- `tela_inicializar_raquete(...)`: inicializa posição `(x, y)`, altura, cor e símbolo de uma `Raquete`.
- `tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max)`: desloca a raquete verticalmente impedindo que ultrapasse a borda superior (`lin_min`) ou inferior (`lin_max - altura + 1`).
- `tela_desenhar_raquete(Tela *tela, const Raquete *raquete)`: insere os caracteres da raquete na matriz da tela.
- `tela_desenhar_placar(...)`: renderiza o placar nas duas primeiras linhas da matriz (`linha 0` e `linha 1`), com nomes dos jogadores, pontos, meta, velocidade percentual e *rally*.
- `tela_exibir_menu(...)`: constrói e controla um menu navegável reutilizável com retorno do índice selecionado.

### 2. Programa Principal ([`main.c`](main.c))
- `inicializar_partida` / `lancar_bola`: configuram placar, raquetes e saque inicial com ângulo aleatório controlado.
- `aplicar_rebote_raquete`: calcula o ponto de impacto relativo na raquete para definir o novo ângulo de saída e incrementa gradualmente a velocidade da bola.
- `atualizar_cpu`: controla a raquete direita no modo 1 Jogador com três perfis distintos de reação e precisão.
- `atualizar_bola`: executa a física em 2 subpassos por quadro para garantir precisão nas colisões com bordas superior/inferior, raquetes e pontuação nas laterais.
- `exibir_pausa`, `exibir_fim_de_partida` e `exibir_instrucoes`: gerenciam telas auxiliares e permitem reiniciar ou trocar de modo sem fechar o executável.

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
