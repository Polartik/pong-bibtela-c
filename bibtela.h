/*
 * bibtela.h - Biblioteca TUI baseada em matriz de caracteres com curses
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

/* Codigos normalizados de teclas */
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
 * Guarda a matriz de caracteres (o que aparece), a matriz de cores
 * (a cor de cada celula) e o tamanho ativo adaptado ao terminal.
 */
typedef struct
{
    char matriz[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
    int cores[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
    int linhas;
    int colunas;
} Tela;

/*
 * Estrutura Raquete:
 * Guarda posicao (x, y), altura, cor e simbolo de uma raquete vertical.
 */
typedef struct
{
    int x;
    int y;
    int altura;
    int cor;
    char simbolo;
} Raquete;

/* --- Ciclo de vida, teclado e tempo --- */
void tela_inicializar(Tela *tela, int atraso_ms);
void tela_atualizar_dimensoes(Tela *tela);
void tela_encerrar(void);
void tela_configurar_bloqueio(int atraso_ms);
int tela_capturar_tecla(void);
int tela_suporta_leitura_continua(void);
int tela_tecla_pressionada(int codigo_tecla);
int tela_suporta_relogio_ms(void);
unsigned long tela_tempo_ms(void);
void tela_aguardar_ms(int ms);
void tela_invalidar_render(void);

/* --- Manipulacao da matriz e renderizacao --- */
void tela_limpar_matriz(Tela *tela);
void tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor);
void tela_escrever_texto(Tela *tela, int linha, int coluna, const char *texto, int cor);
void tela_escrever_centralizado(Tela *tela, int linha, const char *texto, int cor);
void tela_preencher_retangulo(Tela *tela,
                              int lin_ini,
                              int col_ini,
                              int lin_fim,
                              int col_fim,
                              char ch,
                              int cor);
void tela_desenhar_retangulo(Tela *tela,
                             int lin_ini,
                             int col_ini,
                             int lin_fim,
                             int col_fim,
                             char borda_h,
                             char borda_v,
                             char canto,
                             int cor);
void tela_desenhar_linha_vertical_pontilhada(Tela *tela,
                                             int lin_ini,
                                             int lin_fim,
                                             int coluna,
                                             char simbolo,
                                             int cor);
void tela_renderizar(const Tela *tela);

/* --- Funcoes especificas do Pong (raquetes, placar e menu) --- */
void tela_inicializar_raquete(Raquete *raquete,
                              int x,
                              int y,
                              int altura,
                              int cor,
                              char simbolo);
void tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max);
void tela_desenhar_raquete(Tela *tela, const Raquete *raquete);
void tela_desenhar_placar(Tela *tela,
                          int pontos_j1,
                          int pontos_j2,
                          const char *nome_j1,
                          const char *nome_j2,
                          int velocidade_pct,
                          int rally,
                          int meta_pontos);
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
int tela_exibir_menu(Tela *tela,
                     const char *titulo,
                     const char *subtitulo,
                     const char *opcoes[],
                     int num_opcoes);

#endif /* BIBTELA_H */