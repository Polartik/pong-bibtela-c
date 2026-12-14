# 🏓 Pong Interativo em ANSI C

**Um jogo de Pong desenvolvido em C, utilizando a biblioteca `bibtela` com suporte a PDCurses (Windows) e ncurses (Linux).**

**Repositório:** [Polartik/pong-bibtela-c](https://github.com/Polartik/pong-bibtela-c)

Projeto desenvolvido para a disciplina de **Programação Estruturada**, ministrada pelo professor **Jose Eleudson Gurgel Queiroz**.

O projeto consiste na expansão da biblioteca de interface textual `bibtela`, originalmente baseada em uma matriz de caracteres, com novos recursos de renderização, controle de teclado, cores e animações. A biblioteca foi utilizada na implementação de um jogo de Pong interativo, com diferentes modos de jogo, inteligência artificial e efeitos visuais.

---

## 👥 Equipe

| Integrante | GitHub |
|:---|:---|
| Samuel Moreira Alencar | — |
| Luidi | [@Patomer27](https://github.com/Patomer27) |
| Sávio | [@saviogmzzz](https://github.com/saviogmzzz) |

---

## 🎮 Funcionalidades

O jogo conta com diferentes recursos de interação, jogabilidade e personalização visual.

### Modos de jogo

- **1 Jogador vs. CPU:** partida contra uma inteligência artificial com três níveis de dificuldade:
  - Fácil
  - Médio
  - Difícil
- **2 Jogadores:** partidas locais para dois jogadores utilizando o mesmo teclado.
- **Instruções:** menu dedicado à apresentação das regras e dos controles.

### Sistema visual

- Interface inteiramente baseada em caracteres ANSI C.
- Suporte a cores por meio de pares de cores do Curses.
- Placar dinâmico com identificação dos jogadores.
- Menus e caixas de diálogo centralizados.
- Rede central pontilhada.
- Raquetes e bola com cores distintas.
- Rastro visual da bola utilizando os caracteres `O`, `*` e `.`.
- Efeitos de destaque nas bordas durante as colisões.
- Animação de partículas e efeitos visuais ao marcar pontos.

### Física e jogabilidade

- Rebote nas raquetes com variação de ângulo conforme o ponto de impacto.
- Aceleração progressiva da bola durante o rally.
- Velocidade ajustável de 100% até 185%.
- Detecção de colisões com as bordas superior e inferior.
- Verificação de cruzamento da coluna das raquetes para detectar colisões.
- Movimentação suave das raquetes.
- Inteligência artificial com três níveis de dificuldade.

### Responsividade e desempenho

- Centralização automática da interface no terminal.
- Adaptação às dimensões disponíveis da janela.
- Área lógica ajustável entre `24x80` e `34x108`.
- Compensação da proporção visual do terminal (`1:2`).
- Atualização de quadros com intervalo de aproximadamente 16 ms (~60 FPS).
- Renderização diferencial para atualizar somente os caracteres modificados, reduzindo operações desnecessárias no terminal.

---

## 🎹 Controles

| Ação | Teclas |
|:---|:---|
| Navegar pelos menus | `↑` / `↓` ou `W` / `S` |
| Confirmar opção | `Enter` ou `Espaço` |
| Jogador 1 — subir | `W` |
| Jogador 1 — descer | `S` |
| Jogador 2 — subir | `↑` |
| Jogador 2 — descer | `↓` |
| Pausar / Retomar | `P` |
| Voltar ao menu | `ESC` |
| Sair do jogo | `Q` |

**Observação:** no modo de um jogador, as setas também podem ser utilizadas para movimentar a raquete, conforme a implementação de entrada do jogo.

---

## 🧩 Arquitetura do Projeto

O projeto está dividido em dois componentes principais:

- `bibtela.h` e `bibtela.c`: biblioteca responsável pelo gerenciamento da interface, matriz de caracteres, cores, teclado e renderização.
- `main.c`: implementação da lógica do jogo, física, movimentação, inteligência artificial e gerenciamento dos estados da partida.

### 1. Biblioteca `bibtela`

A biblioteca `bibtela` é responsável por abstrair a manipulação do terminal, permitindo que os elementos visuais sejam desenhados inicialmente em uma matriz lógica e posteriormente renderizados na janela.

#### Estruturas de dados

A estrutura `Tela` mantém duas matrizes paralelas:

- `char matriz[34][108]`: armazena os caracteres exibidos na interface.
- `int cores[34][108]`: armazena os identificadores de cores correspondentes a cada posição.

Também utiliza a estrutura `Raquete`, responsável por armazenar as informações de posicionamento, altura, cor e representação visual das raquetes.

#### Inicialização e gerenciamento do terminal

| Função | Responsabilidade |
|:---|:---|
| `tela_inicializar()` | Inicializa o Curses, configura o terminal, ativa cores e define as dimensões iniciais. |
| `tela_atualizar_dimensoes()` | Obtém as dimensões reais do terminal e adapta a matriz lógica. |
| `tela_encerrar()` | Restaura as configurações originais do terminal. |
| `tela_configurar_bloqueio()` | Configura os modos de leitura bloqueante e não bloqueante do teclado. |
| `tela_capturar_tecla()` | Captura e normaliza os códigos das teclas pressionadas. |
| `tela_tecla_pressionada()` | Verifica o estado de uma tecla no Windows. |
| `tela_suporta_leitura_continua()` | Verifica a disponibilidade da leitura contínua de teclado. |
| `tela_aguardar_ms()` | Controla intervalos de espera entre atualizações. |

#### Manipulação e desenho da matriz

| Função | Responsabilidade |
|:---|:---|
| `tela_limpar_matriz()` | Limpa os caracteres e as cores armazenados. |
| `tela_definir_caractere()` | Define um caractere e sua cor em uma posição da matriz. |
| `tela_escrever_texto()` | Escreve textos em posições específicas. |
| `tela_escrever_centralizado()` | Centraliza textos horizontalmente. |
| `tela_preencher_retangulo()` | Preenche regiões retangulares da matriz. |
| `tela_desenhar_retangulo()` | Desenha molduras e caixas. |
| `tela_desenhar_linha_vertical_pontilhada()` | Desenha a rede central da quadra. |
| `tela_renderizar()` | Renderiza a matriz no terminal utilizando atualização diferencial. |
| `tela_invalidar_render()` | Invalida o buffer de renderização para forçar uma atualização. |

#### Elementos do jogo

| Função | Responsabilidade |
|:---|:---|
| `tela_inicializar_raquete()` | Inicializa os atributos de uma raquete. |
| `tela_mover_raquete()` | Movimenta a raquete respeitando os limites da quadra. |
| `tela_desenhar_raquete()` | Desenha a raquete na matriz. |
| `tela_desenhar_placar()` | Renderiza o placar da partida. |
| `tela_desenhar_placar_destaque()` | Renderiza o placar com efeitos de destaque. |
| `tela_exibir_menu()` | Exibe e controla menus interativos. |

### 2. Programa Principal (`main.c`)

O arquivo `main.c` concentra a lógica de funcionamento do Pong, incluindo a física da bola, os controles dos jogadores, a inteligência artificial e o fluxo das partidas.

#### Inicialização e configuração

| Função | Responsabilidade |
|:---|:---|
| `arredondar()` | Converte valores reais (`double`) para números inteiros. |
| `calcular_quadra()` | Calcula os limites e as dimensões da quadra. |
| `inicializar_partida()` | Configura os elementos iniciais da partida. |
| `lancar_bola()` | Define o posicionamento e a direção inicial da bola. |

#### Movimentação e física

| Função | Responsabilidade |
|:---|:---|
| `ler_entradas_partida()` | Gerencia os comandos dos jogadores e os controles da partida. |
| `mover_raquete_suave()` | Implementa a movimentação contínua das raquetes. |
| `aplicar_rebote_raquete()` | Calcula o ângulo de saída e a aceleração da bola após o contato com uma raquete. |
| `atualizar_cpu()` | Controla a movimentação da inteligência artificial. |
| `atualizar_bola()` | Atualiza a posição da bola e verifica colisões e pontuações. |
| `animar_ponto_lateral()` | Executa os efeitos visuais quando um jogador marca ponto. |

#### Controle de fluxo

A execução do jogo é organizada por meio de diferentes funções e estados, representados pelo `enum EstadoFluxo`.

| Estado / Função | Responsabilidade |
|:---|:---|
| `FLUXO_CONTINUAR` | Mantém a execução da partida. |
| `FLUXO_REINICIAR` | Reinicia a partida. |
| `FLUXO_MENU` | Retorna ao menu principal. |
| `FLUXO_SAIR` | Encerra o jogo. |
| `executar_partida()` | Gerencia o ciclo principal da partida. |
| `exibir_pausa()` | Apresenta a interface de pausa. |
| `exibir_fim_de_partida()` | Apresenta o resultado da partida. |
| `exibir_instrucoes()` | Exibe as instruções e os controles. |

---

## ⚙️ Tecnologias e Bibliotecas

| Tecnologia | Utilização |
|:---|:---|
| ANSI C | Linguagem principal do projeto. |
| GCC / MinGW | Compilação do código-fonte. |
| PDCurses | Interface textual e gerenciamento do terminal no Windows. |
| ncurses | Interface textual e gerenciamento do terminal no Linux. |
| Windows API | Leitura contínua do estado das teclas por `GetAsyncKeyState`. |
| `math.h` | Operações matemáticas utilizadas na física da bola. |

---

## 🚀 Compilação e Execução

Antes de executar o projeto, é necessário possuir um compilador GCC e a biblioteca Curses correspondente ao sistema operacional.

### Windows

**Requisitos:**
- MinGW GCC.
- PDCurses.
- Terminal compatível com cores e caracteres de controle.

**Compilação manual:**

```powershell
gcc -ansi -Wall -Wextra -pedantic -O2 main.c bibtela.c -o pong.exe -static -lpdcurses -lm
```

**Ou utilize o script de compilação:**

```bat
compilar.bat
```

**Execução:**

```powershell
.\pong.exe
```

### Linux

**Requisitos:**
- GCC.
- ncurses.
- Make.

**Compilação:**

```bash
make
```

**Execução:**

```bash
./pong
```

Para obter informações adicionais sobre a instalação das dependências e configuração do ambiente, consulte [`ROTEIRO_AMBIENTE.md`](ROTEIRO_AMBIENTE.md).

---

## 📂 Organização dos Arquivos

```text
pong-bibtela-c/
│
├── main.c                  # Lógica principal do jogo
├── bibtela.c               # Implementação da biblioteca bibtela
├── bibtela.h               # Declarações e estruturas da biblioteca
├── compilar.bat            # Script de compilação para Windows
├── Makefile                # Configuração de compilação para Linux
├── ROTEIRO_AMBIENTE.md     # Guia de configuração do ambiente
└── README.md               # Documentação do projeto
```

---

## 🎯 Objetivos Acadêmicos

O desenvolvimento do projeto permitiu aplicar conceitos fundamentais de Programação Estruturada em C, incluindo:

- Organização e modularização do código.
- Criação e utilização de bibliotecas próprias.
- Manipulação de matrizes e estruturas (`struct`).
- Utilização de ponteiros.
- Implementação de funções e procedimentos.
- Controle de fluxo com estruturas condicionais e de repetição.
- Manipulação de entrada e saída.
- Integração com bibliotecas externas.
- Controle de tempo e atualização de estados.
- Implementação de lógica matemática para movimentação e colisões.

Além da implementação do jogo, o projeto teve como objetivo ampliar as funcionalidades da biblioteca `bibtela`, tornando-a mais completa e reutilizável para aplicações interativas em terminal.

---

**Desenvolvido por Samuel Moreira Alencar, Luidi e Sávio.**

*Projeto acadêmico — Programação Estruturada.*