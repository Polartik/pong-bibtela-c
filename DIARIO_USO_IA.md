# Diário de Registro de Uso de Inteligência Artificial

Este documento registra as etapas realizadas manualmente pela equipe e as interações com ferramentas de Inteligência Artificial durante o desenvolvimento do projeto **Pong Interativo em ANSI C com `bibtela`**, para a disciplina de **Programação Estruturada**, ministrada pelo professor **Jose Eleudson Gurgel Queiroz**.

O objetivo deste registro é documentar a utilização de IA como ferramenta de apoio ao desenvolvimento, identificando as solicitações realizadas, as funcionalidades implementadas e os procedimentos de validação executados pela equipe.

## Equipe

- **Samuel Moreira Alencar**
- **Luidi** (`Patomer27`)
- **Sávio** (`saviogmzzz`)

---

## 1. Trabalho Realizado Manualmente pela Equipe (Sem IA)

As seguintes atividades foram realizadas pela equipe durante o desenvolvimento e a validação do projeto:

- **Estudo do roteiro e definição da arquitetura modular (Samuel, Luidi e Sávio):** análise do modelo de matriz de tela apresentado no roteiro prático da disciplina e definição da separação entre a biblioteca de interface (`bibtela.h` / `bibtela.c`) e a lógica principal do jogo (`main.c`).

- **Definição das regras e mecânicas do Pong (Samuel, Luidi e Sávio):** estabelecimento da meta de 7 pontos, dos controles locais (`W/S` para o Jogador 1 e setas para o Jogador 2), dos três níveis de dificuldade da CPU, da aceleração progressiva da bola e da variação do ângulo de rebote conforme o ponto de impacto na raquete.

- **Testes em diferentes terminais e diagnóstico de problemas (Samuel, Luidi e Sávio):** execução e gravação de testes no Prompt de Comando e no Windows Terminal, em diferentes dimensões de janela. Foram identificados problemas de alinhamento da interface, oscilações na taxa de quadros e atrasos na repetição de teclas.

- **Avaliação da experiência de jogo (Samuel, Luidi e Sávio):** observação do comportamento das raquetes, da bola, das colisões e dos efeitos visuais durante as partidas, identificando pontos que precisavam de ajustes.

- **Revisão de código e compilação (Samuel, Luidi e Sávio):** inspeção das funções implementadas em ANSI C, utilizando os parâmetros `-ansi -Wall -Wextra -pedantic`, além da verificação da organização dos arquivos e da integração entre os módulos.

- **Revisão da documentação e organização do repositório (Samuel, Luidi e Sávio):** conferência dos arquivos de documentação, instruções de compilação e organização do projeto no GitHub.

---

## 2. Registro de Interações com Inteligência Artificial

### Interação #01 — Estruturação da `bibtela`, implementação base do Pong e compilação no Windows

- **Data:** 30/11/2026
- **Hora aproximada:** 14:01 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar

**Objetivo:** Configurar a integração com PDCurses no ambiente MinGW/Windows, expandir a biblioteca `bibtela` (`bibtela.h` e `bibtela.c`) em ANSI C e implementar a primeira versão funcional do jogo Pong.

#### Prompt utilizado:

```text
Desenvolva a estrutura base do projeto Pong Interativo em linguagem ANSI C para a disciplina de Programação Estruturada (equipe: Samuel Moreira Alencar, Luidi e Sávio):
1. Atualize a biblioteca bibtela (bibtela.h e bibtela.c) preservando a matriz de caracteres e adicionando funções modulares em português para leitura de teclado sem bloqueio (nodelay, keypad, noecho, curs_set), suporte a cores (start_color, init_pair), movimentação de raquetes dentro dos limites da matriz e desenho de placar e menu.
2. Implemente o jogo Pong em main.c com placar no topo, colisões da bola com bordas e raquetes (variando o ângulo de rebote conforme o ponto de impacto), aumento gradual de velocidade, modo 1 Jogador (CPU com dificuldade ajustável) e 2 Jogadores (W/S vs Setas), pausa e opção de nova partida.
3. Configure a compilação no Windows com MinGW/GCC e PDCurses em padrão ANSI C (-ansi -Wall -Wextra -pedantic) e crie o roteiro de configuração do ambiente.
```

#### Validação realizada pela equipe:

- Verificação da instalação do MinGW e da biblioteca PDCurses 3.4.
- Compilação estática do executável `pong.exe`.
- Testes manuais dos controles, movimentação das raquetes e colisões da bola.
- Conferência inicial da estrutura modular da biblioteca e do programa principal.

---

### Interação #02 — Centralização da interface, fluidez a aproximadamente 60 FPS e animação de pontuação

- **Data:** 30/11/2026
- **Hora aproximada:** 14:30 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar

**Objetivo:** Corrigir o posicionamento da interface no terminal, melhorar a continuidade da movimentação da bola e adicionar efeitos visuais durante a marcação de pontos.

#### Prompt utilizado:

```text
Aplique as seguintes melhorias no projeto Pong em ANSI C:
1. Centralize horizontalmente e verticalmente a interface TUI na janela do terminal utilizando getmaxyx(stdscr, ...), reorganizando o layout para aproveitar bem a altura útil da janela.
2. Ajuste a taxa de atualização do loop principal e compense a proporção ~1:2 dos caracteres do terminal usando coordenadas fracionárias (double) para deixar o movimento diagonal da bola e das raquetes mais contínuo.
3. Adicione uma animação curta ao marcar ponto nas laterais esquerda ou direita, exibindo partículas no ponto de impacto e piscando a borda lateral atingida e o placar antes do próximo saque.
```

#### Validação realizada pela equipe:

- Testes visuais em janelas redimensionadas do Windows Terminal.
- Verificação do alinhamento do placar, das bordas e da rede central.
- Observação dos efeitos de partículas e destaque das laterais após a pontuação.

---

### Interação #03 — Otimização da renderização e leitura contínua de teclado no Windows

- **Data:** 30/11/2026
- **Hora aproximada:** 16:17 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Hydrogen (High) / Gemini
- **Integrante responsável:** Samuel Moreira Alencar

**Objetivo:** Resolver os problemas de desempenho observados durante os testes, reduzindo operações desnecessárias de desenho e melhorando a resposta dos controles.

#### Prompt utilizado:

```text
Com base nos testes do jogo em execução no Windows Terminal, corrija o travamento de quadros e a resposta das raquetes:
1. Elimine o atraso de repetição de teclas do sistema operacional combinando GetAsyncKeyState no Windows (para movimentação simultânea das raquetes) com getch() para teclas de controle como pausar, confirmar e sair.
2. Evite redesenhar toda a matriz do terminal a cada frame, atualizando apenas as células modificadas desde o quadro anterior, e mantenha o movimento contínuo da bola nos dois eixos antes de arredondar para a matriz.
```

#### Validação realizada pela equipe:

- Verificação da implementação do buffer sombra na função `tela_renderizar()`.
- Testes de movimentação simultânea das raquetes no modo 2 Jogadores.
- Comparação visual da renderização antes e depois da otimização.
- Verificação da resposta dos controles durante a execução da partida.

---

### Interação #04 — Revisão de desempenho, estabilidade e requisitos da atividade

- **Data:** 09/12/2026
- **Hora aproximada:** 10:28 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar

**Objetivo:** Revisar o comportamento da bola e das raquetes após as otimizações, verificar a estabilidade da partida e conferir os requisitos estabelecidos para a atividade acadêmica.

#### Prompt utilizado:

```text
Revise o comportamento da bola e das raquetes após a otimização de renderização, verifique se todos os requisitos da especificação da disciplina foram atendidos (placar no topo, colisões, movimentação de ambas as raquetes, nova partida e documentação) e aponte possíveis melhorias de desempenho ou correções de bugs.
```

#### Validação realizada pela equipe:

- Recompilação do projeto utilizando o script `compilar.bat`.
- Verificação dos parâmetros de compilação ANSI C.
- Testes de estabilidade da bola e movimentação das raquetes.
- Execução de partidas até a pontuação final de 7 pontos.
- Conferência dos requisitos funcionais da atividade.

---

### Interação #05 — Refatoração estrutural, limpeza e compatibilidade com Linux (`ncurses`)

- **Data:** 12/12/2026
- **Hora aproximada:** 00:06 (UTC-3)
- **Ferramenta / Plataforma:** Antigravity
- **Modelo / Versão:** Gemini 4 Neon (Medium)
- **Integrante responsável:** Samuel Moreira Alencar

**Objetivo:** Melhorar a organização interna do código, simplificar o fluxo de execução, remover dependências desnecessárias e ampliar a compatibilidade do projeto para ambientes Linux com ncurses.

#### Prompt utilizado:

```text
Refatore o código do projeto Pong mantendo todas as funcionalidades visuais e de jogabilidade (cores, menu, modos 1P/2P, ângulo de rebote, aceleração gradual, rastro, animação de ponto e centralização), aplicando as seguintes melhorias:
1. Adicione tela_preencher_retangulo na bibtela para limpar o fundo interno da caixa de pausa e remova dependências não utilizadas.
2. Simplifique as estruturas e o fluxo principal do main.c (struct Quadra, enum EstadoFluxo, passo fixo de ~60 FPS e leitura de entradas separada), corrigindo também a temporização e o movimento das raquetes no fallback para Linux/ncurses.
3. Atualize o README.md com o resumo das funções e o link do repositório.
```

#### Validação realizada pela equipe:

- Testes de compilação com GCC utilizando `-ansi -Wall -Wextra -pedantic -O2`.
- Conferência da organização do `main.c` e da biblioteca `bibtela`.
- Verificação do `Makefile` para compilação no Linux.
- Testes do executável `pong.exe` no Windows.
- Verificação do funcionamento das telas auxiliares e da caixa de pausa.

---

### Interação #06 — Revisão e aprimoramento da documentação do projeto (`README.md`)

- **Data:** 13/12/2026
- **Hora aproximada:** 03:19 (UTC-3)
- **Ferramenta / Plataforma:** ChatGPT
- **Modelo / Versão:** GPT-6
- **Integrante responsável:** Luidi (`Patomer27`)

**Objetivo:** Melhorar a apresentação e a organização da documentação principal do projeto no GitHub, tornando o README mais profissional, claro e completo, preservando as informações técnicas e utilizando exclusivamente Markdown, sem HTML.

#### Solicitação realizada:

```text
Melhore este README para se adequar a um padrão cientifico.
```

#### Atividades realizadas com auxílio da IA:

- Reorganização da hierarquia de títulos e seções.
- Aprimoramento da descrição inicial do projeto.
- Organização das funcionalidades em categorias.
- Reestruturação das tabelas de controles e funções.
- Melhor apresentação da arquitetura da biblioteca `bibtela` e do programa principal.
- Organização das instruções de compilação para Windows e Linux.
- Inclusão de uma seção sobre os objetivos acadêmicos e os conceitos de programação aplicados.
- Padronização da documentação utilizando recursos nativos do Markdown.
- Melhor organização da apresentação geral para publicação no GitHub.

#### Validação realizada pelo integrante:

- Revisão do conteúdo reorganizado.
- Conferência da preservação das informações técnicas originais.
- Verificação da utilização exclusiva de Markdown, sem HTML.
- Avaliação da estrutura final para publicação no GitHub.
- - Revisão do conteúdo antes do versionamento.
- Conferência da renderização do Markdown na aba "Preview".
- Verificação da branch de destino (`main`).

---

## 3. Resultado Consolidado das Atualizações

Ao longo das etapas de desenvolvimento, o projeto passou por melhorias estruturais, funcionais e visuais. As principais funcionalidades presentes na versão final estão organizadas a seguir.

| Área | Implementações |
|:---|:---|
| Interface | Centralização automática, menus interativos e adaptação às dimensões do terminal. |
| Biblioteca `bibtela` | Manipulação de matriz, cores, desenho de elementos e renderização diferencial. |
| Entrada de teclado | Leitura não bloqueante, suporte a teclas especiais e leitura contínua no Windows. |
| Jogabilidade | Modos para um e dois jogadores, pausa e reinício de partida. |
| Inteligência artificial | CPU com três níveis de dificuldade. |
| Física | Rebote variável, aceleração progressiva e detecção de colisões. |
| Efeitos visuais | Rastro da bola, partículas, destaque das bordas e animações de pontuação. |
| Desempenho | Passo fixo de atualização de aproximadamente 16 ms e renderização diferencial. |
| Compatibilidade | PDCurses no Windows e ncurses no Linux. |
| Documentação | README atualizado e roteiro de configuração do ambiente. |

### Principais resultados técnicos

- Expansão da biblioteca `bibtela` para aplicações interativas em terminal.
- Separação entre interface textual e lógica de execução do jogo.
- Implementação de movimentação com coordenadas fracionárias e compensação da proporção dos caracteres.
- Otimização da atualização visual por meio de comparação entre quadros.
- Implementação de controles com diferentes estratégias de leitura conforme o sistema operacional.
- Organização do fluxo da partida por meio de estados enumerados.
- Ampliação da portabilidade entre Windows e Linux.

---

## 4. Considerações sobre a Utilização de Inteligência Artificial

As ferramentas de Inteligência Artificial foram utilizadas como apoio ao desenvolvimento, principalmente para auxiliar na implementação de funcionalidades, identificação de problemas, otimização de desempenho, refatoração e documentação.

Durante o projeto, foram utilizadas diferentes ferramentas, incluindo o Antigravity, com modelos Gemini, e o ChatGPT, para atividades de revisão e aprimoramento da documentação.

A utilização dessas ferramentas não substituiu a necessidade de análise e validação do código. As funcionalidades foram verificadas por meio de compilação, execução e testes práticos realizados pela equipe.

As decisões sobre as regras do jogo, sua arquitetura, os controles, a experiência de utilização e os critérios de validação fizeram parte do processo de desenvolvimento da equipe.

Dessa forma, a Inteligência Artificial foi empregada como ferramenta auxiliar de programação e documentação, enquanto a equipe permaneceu responsável pelas decisões do projeto, pela avaliação dos resultados e pela entrega final.



---

## 5. Repositório Oficial

**GitHub:** [Polartik/pong-bibtela-c](https://github.com/Polartik/pong-bibtela-c)

**Projeto acadêmico — Programação Estruturada.**

**Desenvolvido por Samuel Moreira Alencar, Luidi e Sávio.**
