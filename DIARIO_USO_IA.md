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

### Interação #02 — Centralização da TUI, fluidez a 60 FPS, compensação de proporção e animação de ponto
- **Data:** 30/11/2026
- **Hora aproximada:** 14:30 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity (IDE agêntica)
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Centralizar horizontal e verticalmente a interface no terminal com `getmaxyx`, aproveitar melhor a altura útil sem espaço vazio inferior, suavizar o movimento da bola (compensando a proporção ~1:2 dos caracteres do terminal a ~60 FPS) e das raquetes, e adicionar animação de explosão e piscar de borda/placar ao marcar ponto nas laterais.

#### Prompt utilizado na íntegra:
```text
Mantenha o registro da primeira versão no Git/GitHub e aplique as seguintes melhorias e correções no projeto em C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong:

1. Centralização da interface TUI na janela do terminal:
   - Ajuste o cálculo de centralização usando as dimensões reais da janela do terminal (`getmaxyx(stdscr, ...)` no PDCurses/ncurses) para centralizar tanto horizontalmente quanto verticalmente o quadro principal, menus, placar e arena do Pong, evitando que fique colado no topo/canto superior esquerdo.
   - Reorganize o layout vertical para que o placar, a arena e as instruções ocupem bem a área útil da janela sem sobrar um bloco grande vazio embaixo.

2. Fluidez, velocidade e movimento diagonal da bola e das raquetes:
   - Reduza o atraso/delay do loop principal e ajuste a taxa de atualização para deixar o jogo rápido e responsivo.
   - Corrija o movimento diagonal da bola: como caracteres de terminal são mais altos que largos (~1:2), compense a proporção de linhas vs. colunas (ex.: passo horizontal maior ou acumulador de posição fracionária `float`/`double` convertido para coordenadas da matriz) para que a diagonal pareça contínua e natural em vez de fazer "escada" travada.
   - Melhore a resposta das raquetes (P1, P2 e CPU) para que o movimento para cima e para baixo seja suave e sem travamentos ao segurar a tecla.

3. Animação de ponto nas laterais (P1, P2 ou CPU):
   - Quando a bola atingir a lateral esquerda ou direita e marcar ponto para quem acertou/venceu o rally, exiba uma animação curta e visualmente marcante na tela antes de iniciar a próxima bola: faça a bola "explodir/sumir" em partículas/caracteres no ponto de impacto e pisque/mude a cor da borda lateral correspondente e do placar por alguns frames.
   - Atualize também o `DIARIO_USO_IA.md` com este novo prompt e o registro da interação, recompile `pong.exe` sem avisos/erros em ANSI C, faça um novo commit descritivo e envie (`git push`) para a branch `main` em https://github.com/Polartik/pong-bibtela-c.git.
```

#### Resultados e validação realizados pela equipe:
- Adicionadas `tela_atualizar_dimensoes` e `tela_desenhar_placar_destaque` na `bibtela`, além da centralização por `getmaxyx(stdscr, ...)` em `tela_renderizar`.
- Ajustado o loop da partida para ~60 FPS (`FRAME_MS = 16`), adicionada compensação `ASPECTO_TERMINAL = 0.50`, suavização de entrada contínua (`ControleSuave`) para P1/P2, movimento contínuo da CPU e animação de explosão/piscar (`animar_ponto_lateral`).
- Recompilado com `gcc -ansi -Wall -Wextra -pedantic` sem avisos ou erros.

---

### Interação #03 — Análise de vídeo em execução, renderização diferencial e `GetAsyncKeyState`
- **Data:** 30/11/2026
- **Hora aproximada:** 16:17 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity (IDE agêntica)
- **Modelo / Versão:** Gemini 4 Hydrogen (High)
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Diagnosticar o lag observado em vídeo no Windows Terminal, eliminar redesenhos completos por quadro na `bibtela` e introduzir leitura direta contínua de teclas (`GetAsyncKeyState` + `getch`).

#### Prompt utilizado na íntegra:
```text
Analise o vídeo/relato do jogo em execução e corrija o engasgo (lag/travamento) e o movimento diagonal da bola em C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong:

1. Elimine o travamento/lag das raquetes e do loop do jogo:
   - Substitua ou combine a leitura de entrada para que o movimento das raquetes (P1, P2 e CPU) seja imediato e contínuo sem depender da repetição lenta do teclado do Windows (ex.: usando `GetAsyncKeyState` no Windows em conjunto com `getch` para teclas de controle como pausar/sair/confirmar).
   - Evite redesenhos pesados desnecessários ou esperas bloqueantes no loop principal; mantenha o ritmo constante e fluido por tempo real (`delta time` ou temporização precisa).

2. Corrija o movimento diagonal da bola para ficar fluido e natural:
   - Em vez de alternar passos isolados apenas para o lado ou apenas para cima/baixo criando efeito de "escada" travada, atualize as posições contínuas (`x`, `y`) com velocidade proporcional nos dois eixos (compensando a proporção de caractere do terminal) e só arredonde/escreva na matriz da `bibtela` ao desenhar o quadro.
   - Garanta que colisões com bordas superior/inferior e raquetes invertam corretamente a componente correspondente sem perder fluidez.

3. Finalização, documentação e Git:
   - Recompile `pong.exe` via `compilar.bat` sem erros ou avisos em ANSI C (`-ansi -Wall -Wextra -pedantic -O2`).
   - Atualize o `DIARIO_USO_IA.md` registrando esta nova rodada de correção.
   - Faça commit das alterações preservando o histórico anterior e envie (`git push`) para `origin/main` em https://github.com/Polartik/pong-bibtela-c.git.
```

#### Resultados e validação realizados pela equipe:
- Substituído o redesenho completo com `erase()` a cada frame em `tela_renderizar` por **renderização diferencial** (buffer sombra `g_ultimo_char` / `g_ultima_cor`), atualizando no terminal apenas as células que mudaram.
- Adicionadas `tela_tecla_pressionada`, `tela_suporta_leitura_continua` e `tela_invalidar_render` na `bibtela`.

---

### Interação #04 — Conclusão da otimização no `main.c`, revisão de critérios e explicação para arguição
- **Data:** 09/12/2026
- **Hora aproximada:** 10:28 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity (IDE agêntica)
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Finalizar a atualização do `main.c` que havia sido interrompida por reinício do servidor, recompilar `pong.exe`, revisar todos os critérios da atividade e preparar explicação clara para a arguição oral da equipe.

#### Prompt utilizado na íntegra:
```text
Ainda ficou um pouco bugado e travado a bola. Isso é normal mesmo ou não?
Além disso analise se o projeto está tudo de acordo com o que o professor pediu para não perdermos pontos.
Após analisar o projeto, ver se tem alguma possível melhoria de desempenho e correção de bugs, gostaria que fizesse uma explicação de como funciona o projeto como um todo e partes especificas que sejam interessantes, de modo que seja fácil compreender, sem muita enrolação, para caso ele pergunte saibamos responder como aquilo foi implementado.
```

#### Resultados e validação realizados pela equipe:
- Atualizado `main.c` com leitura contínua de raquetes (`GetAsyncKeyState` + `getch`), recompilado `pong.exe` via `compilar.bat` sem avisos ou erros e validados os testes unitários da `bibtela`.
- Revisados todos os requisitos do enunciado e produzido material didático de estudo para os 3 integrantes.

---

### Interação #05 — Refatoração final para clareza, limpeza, suporte Linux e organização de commits
- **Data:** 12/12/2026
- **Hora aproximada:** 00:06 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity (IDE agêntica)
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar
- **Objetivo:** Refatorar a `bibtela` e o `main.c` em 4 commits lógicos para deixar o código mais enxuto e didático para a arguição oral, corrigir o fundo da caixa de pausa, simplificar a física com passo fixo (~60 FPS) e corrigir o fallback no Linux, finalizando a documentação para entrega.

#### Prompt utilizado na íntegra:
```text
Refatore o projeto Pong em C:\Users\Samuel\Desktop\ProgramacaoEstruturada\projeto-ping-pong para deixar o código mais limpo, compacto e fácil de explicar na arguição oral, mantendo TODAS as inovações e o visual atual (cores, menu interativo, 1P vs CPU com 3 dificuldades, 2P local, rebote com ângulo variável, aceleração gradual, rastro da bola, animação de explosão de partículas/piscar ao pontuar, pausa, tela de fim de partida e centralização com getmaxyx).

Execute as alterações organizadas em 4 commits separados e lógicos no Git (garantindo que o projeto compile sem avisos em ANSI C com `gcc -ansi -Wall -Wextra -pedantic -O2` após cada etapa):

### Commit 1 — Melhoria e limpeza na bibtela
- Remova `#include <mmsystem.h>` (não utilizado) em `bibtela.c`.
- Adicione a função `tela_preencher_retangulo(Tela *tela, int lin_ini, int col_ini, int lin_fim, int col_fim, char ch, int cor)` em `bibtela.h` e `bibtela.c`.
- Simplifique `tela_escrever_texto` para reutilizar `tela_definir_caractere` e limpe comentários redundantes mantendo tudo claro em português.
- Faça commit: `feat(bibtela): adiciona tela_preencher_retangulo e limpa dependencias`

### Commit 2 — Correção visual na caixa de pausa
- Em `main.c`, atualize `exibir_pausa()` para chamar `tela_preencher_retangulo()` com espaço `' '` antes de desenhar a moldura da pausa, evitando que a rede (`:`) ou a bola apareçam atrás do texto.
- Faça commit: `fix(ui): limpa fundo interno da janela de pausa`

### Commit 3 — Simplificação da estrutura, física e compatibilidade Linux
- Remova `tela_tempo_segundos()` de `bibtela.h` e `bibtela.c` (o uso de `clock()` quebrava o jogo no Linux e o cálculo com `QueryPerformanceCounter` era desnecessariamente complexo para a arguição).
- Em `main.c`:
  - Troque `LimitesQuadra` (13 campos) por uma struct `Quadra` enxuta (7 campos: `topo`, `base`, `esq`, `dir`, `meio_x`, `meio_y`, `altura_raquete`).
  - Substitua os retornos numéricos (`0`, `1`, `2`) de pausa e pós-partida por um único `enum EstadoFluxo` (`FLUXO_CONTINUAR`, `FLUXO_REINICIAR`, `FLUXO_MENU`, `FLUXO_SAIR`).
  - Crie a função auxiliar `arredondar(double)` em ANSI C para evitar repetir `(int)(x + 0.5)`.
  - Adote passo fixo de ~60 FPS (`FRAME_MS = 16` e `DT_FIXO = 0.016`) com `tela_aguardar_ms(FRAME_MS)`, mantendo a renderização diferencial na `bibtela` para continuar fluido sem lag.
  - Simplifique a colisão com as raquetes em `atualizar_bola()` removendo a interpolação paramétrica `t` e usando verificação direta de cruzamento da coluna + faixa vertical da raquete.
  - Extraia a leitura de teclas da partida para `ler_entradas_partida()`, mantendo `GetAsyncKeyState` no Windows e corrigindo o fallback no Linux (movendo 1 linha via `tela_mover_raquete` por evento de `getch()`).
  - Deixe `executar_partida()` curto e linear (~25 linhas).
- Recompile `pong.exe` executando `compilar.bat` e confirme 0 erros e 0 avisos.
- Faça commit: `refactor: simplifica loop principal, fisica com passo fixo e corrige suporte Linux`

### Commit 4 — Atualização da documentação e Diário de Uso de IA
- Em `README.md`:
  - Adicione o link do repositório `https://github.com/Polartik/pong-bibtela-c` no topo.
  - Atualize o resumo das funções da `bibtela` e do `main.c` refletindo a nova estrutura (removendo menções a "subpassos de integração" e `tela_tempo_segundos`, e incluindo `tela_preencher_retangulo` e `ler_entradas_partida`).
- Em `DIARIO_USO_IA.md`:
  - Separe a atual Interação #03 em duas seções distintas: Interação #03 (30/11/2026 às 16:17) e Interação #04 (09/12/2026 às 10:28), cada uma com seu respectivo prompt e modelo.
  - Adicione a Interação #05 com a data e hora atuais, modelo utilizado, responsável (Samuel Moreira Alencar) e este prompt na íntegra.
  - Remova a seção final "Modelo para Novas Interações (Copiar e Preencher)" para o documento ficar pronto para entrega.
- Certifique-se de que `GUIA_ESTUDO_ARGUICAO.pdf` NÃO esteja versionado nem incluído nos commits.
- Faça commit: `docs: atualiza README e organiza historico final no DIARIO_USO_IA`

Ao terminar os 4 commits, execute `git push origin main` e mostre o `git log --oneline` e `git status`.
```

#### Resultados e validação realizados pela equipe:
- Executados os 4 commits separados no Git, verificando compilação ANSI C limpa (`0` erros e `0` avisos) em cada etapa.
- Adicionada `tela_preencher_retangulo`, corrigido o fundo da janela de pausa, simplificados `Quadra`, `EstadoFluxo`, `arredondar`, `ler_entradas_partida` e física com passo fixo (~60 FPS), e finalizado o `README.md` e o `DIARIO_USO_IA.md` para entrega.
