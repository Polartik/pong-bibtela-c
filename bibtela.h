/*
 * bibtela.h - Biblioteca TUI baseada em matriz de caracteres com ncurses/pdcurses
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90)
 */

#ifndef BIBTELA_H
#define BIBTELA_H

/* Selecao portavel entre PDCurses (Windows/MinGW) e ncurses (Linux/Unix) */
#if defined(_WIN32) || defined(__MINGW32__) || defined(__PDCURSES__)
#include <curses.h>
#else
#include <ncurses.h>
#endif

/* Dimensoes base e limites maximos da matriz da tela */
#define TELA_LINHAS 24
#define TELA_COLUNAS 80
#define TELA_MAX_LINHAS 34
#define TELA_MAX_COLUNAS 108

/* Identificadores de pares de cores para a interface TUI */
#define COR_PADRAO 0
#define COR_BORDA 1
#define COR_PLACAR 2
#define COR_RAQUETE_1 3
#define COR_RAQUETE_2 4
#define COR_BOLA 5
#define COR_TITULO 6
#define COR_DESTAQUE 7
#define COR_ALERTA 8
#define COR_REDE 9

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
 * paralela de cores, alem das dimensoes ativas adaptadas ao terminal.
 */
typedef struct {
    char matriz[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
    int cores[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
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
    char simbolo; /* Caractere que compoe a raquete (ex.: '#' ou '|') */
} Raquete;

/* --- Funcoes de ciclo de vida, tempo real e entrada interativa --- */

/*
 * Inicializa o modo curses, desativa eco de teclas, ativa captura de teclas
 * especiais (setas), oculta o cursor, configura cores, ajusta as dimensoes
 * da matriz ao terminal atual e define o atraso de leitura do teclado.
 */
void tela_inicializar(Tela *tela, int atraso_ms);

/*
 * Atualiza tela->linhas e tela->colunas conforme o tamanho real da janela
 * obtido por getmaxyx(stdscr, ...), mantendo entre o minimo (24x80) e o maximo.
 */
void tela_atualizar_dimensoes(Tela *tela);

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
 * Verifica em tempo real se uma tecla esta pressionada no momento (sem
 * depender da taxa de repeticao do teclado no Windows via GetAsyncKeyState).
 * Retorna 1 se pressionada, 0 caso contrario.
 */
int tela_tecla_pressionada(int codigo_tecla);

/*
 * Informa se a leitura direta continua de teclas em tempo real esta disponivel
 * na plataforma atual (1 no Windows com Win32, 0 caso contrario).
 */
int tela_suporta_leitura_continua(void);

/*
 * Retorna o tempo atual em segundos com alta precisao para calculo de delta time.
 */
double tela_tempo_segundos(void);

/*
 * Suspende a execucao pelo tempo informado em milissegundos (controle de FPS).
 */
void tela_aguardar_ms(int ms);

/*
 * Forca redesenho completo na proxima chamada de tela_renderizar().
 */
void tela_invalidar_render(void);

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

/* Escreve uma string na matriz a partir de (linha, coluna) com a cor informada. */
void tela_escrever_texto(Tela *tela, int linha, int coluna, const char *texto, int cor);

/* Escreve uma string centralizada horizontalmente na linha especificada. */
void tela_escrever_centralizado(Tela *tela, int linha, const char *texto, int cor);

/* Preenche uma regiao retangular da matriz com um caractere e uma cor. */
void tela_preencher_retangulo(Tela *tela,
                              int lin_ini,
                              int col_ini,
                              int lin_fim,
                              int col_fim,
                              char ch,
                              int cor);

/* Desenha um retangulo de bordas na matriz usando os caracteres informados. */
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
 * Desenha uma linha vertical pontilhada (ideal para a rede central do Pong).
 */
void tela_desenhar_linha_vertical_pontilhada(Tela *tela,
                                             int lin_ini,
                                             int lin_fim,
                                             int coluna,
                                             char simbolo,
                                             int cor);

/*
 * Renderiza apenas as celulas modificadas desde o quadro anterior no centro da
 * janela real do terminal usando getmaxyx(stdscr, ...), evitando redesenhos
 * completos desnecessarios a cada frame.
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
 * Desenha a raquete na matriz da tela.
 */
void tela_desenhar_raquete(Tela *tela, const Raquete *raquete);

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
 * Versao estendida do placar permitindo destacar cores (ex.: piscar ao pontuar).
 */
void tela_desenhar_placar_destaque(Tela *tela,
                                   int pontos_j1,
                                   int pontos_j2,
                                   const char *nome_j1,
                                   const char *nome_j2,
                                   int velocidade_pct,
                                   int rally,
                                   int meta_pontos,
                                   int cor_placar,
                                   int cor_info);

/*
 * Exibe um menu interativo centralizado vertical e horizontalmente na matriz e
 * permite navegar com setas/W/S e confirmar com Enter/Espaco. Retorna o indice
 * da opcao escolhida (0 a num_opcoes - 1) ou -1 caso pressione ESC ou 'q'.
 */
int tela_exibir_menu(Tela *tela,
                     const char *titulo,
                     const char *subtitulo,
                     const char *opcoes[],
                     int num_opcoes);

#endif /* BIBTELA_H */
