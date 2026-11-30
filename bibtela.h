/*
 * bibtela.h - Biblioteca TUI baseada em matriz de caracteres com ncurses/pdcurses
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90) - Tema Visual Laser Neon
 */

#ifndef BIBTELA_H
#define BIBTELA_H

/* Selecao portavel entre PDCurses (Windows/MinGW) e ncurses (Linux/Unix) */
#if defined(_WIN32) || defined(__MINGW32__) || defined(__PDCURSES__)
#include <curses.h>
#else
#include <ncurses.h>
#endif

/* Dimensoes padrao da matriz da tela (compativel com terminal 80x24) */
#define TELA_LINHAS 24
#define TELA_COLUNAS 80

/* Identificadores de pares de cores para a interface TUI (Paleta Laser Neon) */
#define COR_PADRAO 0
#define COR_BORDA 1            /* Feixe laser verde neon */
#define COR_PLACAR 2           /* Ciano brilhante para placar e HUD */
#define COR_RAQUETE_1 3        /* Feixe laser azul eletrico (Jogador 1) */
#define COR_RAQUETE_2 4        /* Feixe laser vermelho neon (Jogador 2 / CPU) */
#define COR_BOLA 5             /* Nucleo branco intenso da bola */
#define COR_TITULO 6           /* Ciano neon para textos informativos */
#define COR_DESTAQUE 7         /* Selecao invertida em menus */
#define COR_ALERTA 8           /* Vermelho intenso para alertas/pausa */
#define COR_REDE 9             /* Feixe laser branco continuo central */
#define COR_RASTRO_1 10        /* Rastro proximo da bola (ciano brilhante) */
#define COR_RASTRO_2 11        /* Rastro distante da bola (azul eletrico) */
#define COR_FLASH_BORDA 12     /* Clarao verde ao quicar nas bordas */
#define COR_FLASH_RAQUETE_1 13 /* Clarao azul ao rebater no Jogador 1 */
#define COR_FLASH_RAQUETE_2 14 /* Clarao vermelho ao rebater no Jogador 2 */

/* Codigos normalizados de teclas retornados por tela_capturar_tecla() */
#define TECLA_NENHUMA ERR
#define TECLA_CIMA KEY_UP
#define TECLA_BAIXO KEY_DOWN
#define TECLA_ESQUERDA KEY_LEFT
#define TECLA_DIREITA KEY_RIGHT
#define TECLA_ENTER 10
#define TECLA_ESC 27
#define TECLA_ESPACO ' '

/*
 * Estrutura Tela:
 * Armazena a matriz de caracteres (buffer logico de exibicao) e a matriz
 * paralela de cores para renderizacao sincronizada no terminal.
 */
typedef struct {
    char matriz[TELA_LINHAS][TELA_COLUNAS];
    int cores[TELA_LINHAS][TELA_COLUNAS];
    int linhas;
    int colunas;
} Tela;

/*
 * Estrutura Raquete:
 * Representa uma raquete vertical posicionada dentro da matriz de tela.
 */
typedef struct {
    int x;        /* Coluna fixa da raquete */
    int y;        /* Linha do topo da raquete */
    int altura;   /* Quantidade de caracteres de altura */
    int cor;      /* Par de cores utilizado para desenhar a raquete */
    char simbolo; /* Caractere que compoe a raquete (ex.: '|' ou '#') */
} Raquete;

/* --- Funcoes de ciclo de vida e entrada interativa (ncurses/pdcurses) --- */

/*
 * Inicializa o modo curses, desativa eco de teclas, ativa captura de teclas
 * especiais (setas), oculta o cursor, configura cores e define o atraso de
 * leitura do teclado (0 = sem bloqueio via nodelay, >0 = timeout em ms).
 */
void tela_inicializar(Tela *tela, int atraso_ms);

/*
 * Encerra o modo curses com seguranca, restaurando o terminal padrao.
 */
void tela_encerrar(void);

/*
 * Reconfigura o comportamento de bloqueio de leitura do teclado:
 *   atraso_ms == 0 : modo nao bloqueante (nodelay = TRUE)
 *   atraso_ms > 0  : aguarda ate atraso_ms milissegundos (timeout)
 *   atraso_ms < 0  : modo bloqueante ate uma tecla ser pressionada
 */
void tela_configurar_bloqueio(int atraso_ms);

/*
 * Captura uma tecla pressionada pelo usuario sem bloquear (conforme modo
 * configurado). Normaliza teclas Enter (\r, \n, KEY_ENTER) para TECLA_ENTER.
 * Retorna TECLA_NENHUMA caso nenhuma tecla esteja disponivel.
 */
int tela_capturar_tecla(void);

/*
 * Suspende a execucao pelo tempo informado em milissegundos (controle de FPS).
 */
void tela_aguardar_ms(int ms);

/* --- Funcoes de manipulacao e renderizacao da matriz de tela --- */

/*
 * Preenche toda a matriz de caracteres com espacos e reseta a matriz de cores.
 */
void tela_limpar_matriz(Tela *tela);

/*
 * Escreve um caractere e sua cor na posicao (linha, coluna) da matriz,
 * validando os limites para evitar acessos invalidos de memoria.
 */
void tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor);

/*
 * Escreve uma string na matriz a partir de (linha, coluna) com a cor informada.
 */
void tela_escrever_texto(Tela *tela, int linha, int coluna, const char *texto, int cor);

/*
 * Escreve uma string centralizada horizontalmente na linha especificada.
 */
void tela_escrever_centralizado(Tela *tela, int linha, const char *texto, int cor);

/*
 * Desenha um retangulo de bordas na matriz usando os caracteres informados.
 */
void tela_desenhar_retangulo(Tela *tela,
                             int lin_ini,
                             int col_ini,
                             int lin_fim,
                             int col_fim,
                             char borda_h,
                             char borda_v,
                             char canto,
                             int cor);

/*
 * Desenha um feixe horizontal continuo (ideal para bordas laser superior/inferior).
 */
void tela_desenhar_feixe_horizontal(Tela *tela,
                                    int linha,
                                    int col_ini,
                                    int col_fim,
                                    char simbolo,
                                    int cor);

/*
 * Desenha um feixe vertical continuo (ideal para a divisoria central laser).
 */
void tela_desenhar_feixe_vertical(Tela *tela,
                                  int lin_ini,
                                  int lin_fim,
                                  int coluna,
                                  char simbolo,
                                  int cor);

/*
 * Desenha uma linha vertical pontilhada (mantida para compatibilidade).
 */
void tela_desenhar_linha_vertical_pontilhada(Tela *tela,
                                             int lin_ini,
                                             int lin_fim,
                                             int coluna,
                                             char simbolo,
                                             int cor);

/*
 * Transfere o conteudo da matriz logica (caracteres e cores) para a tela do
 * terminal utilizando as rotinas de renderizacao do curses e chama refresh().
 */
void tela_renderizar(const Tela *tela);

/* --- Funcoes especificas para o jogo Pong (raquetes, placar e menus) --- */

/*
 * Inicializa os campos de uma estrutura Raquete.
 */
void tela_inicializar_raquete(Raquete *raquete,
                              int x,
                              int y,
                              int altura,
                              int cor,
                              char simbolo);

/*
 * Move uma raquete verticalmente em delta_y linhas, garantindo que todo o
 * corpo da raquete permaneca dentro do intervalo [lin_min, lin_max].
 */
void tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max);

/*
 * Desenha a raquete na matriz da tela usando sua cor padrao.
 */
void tela_desenhar_raquete(Tela *tela, const Raquete *raquete);

/*
 * Desenha a raquete utilizando uma cor temporaria (ex.: clarao de impacto).
 */
void tela_desenhar_raquete_efeito(Tela *tela, const Raquete *raquete, int cor_efeito);

/*
 * Desenha o placar completo no topo da matriz (linhas 0 e 1), exibindo
 * nomes dos jogadores, pontuacao atual, fator de velocidade e rally.
 */
void tela_desenhar_placar(Tela *tela,
                          int pontos_j1,
                          int pontos_j2,
                          const char *nome_j1,
                          const char *nome_j2,
                          int velocidade_pct,
                          int rally,
                          int meta_pontos);

/*
 * Exibe um menu interativo centralizado na matriz e permite navegar com
 * setas/W/S e confirmar com Enter/Espaco. Retorna o indice da opcao escolhida
 * (0 a num_opcoes - 1) ou -1 caso o usuario pressione ESC ou 'q'.
 */
int tela_exibir_menu(Tela *tela,
                     const char *titulo,
                     const char *subtitulo,
                     const char *opcoes[],
                     int num_opcoes);

#endif /* BIBTELA_H */