/*
 * bibtela.h - Motor Grafico 2D Win32 GDI para o projeto Pong
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90) - Renderizacao Grafica em Pixels
 */

#ifndef BIBTELA_H
#define BIBTELA_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

/* Resolucao grafica da janela (proporcao widescreen 16:9) */
#define JANELA_LARGURA 960
#define JANELA_ALTURA 540

/* Codigos de teclas normalizados */
#define TECLA_NENHUMA 0
#define TECLA_CIMA VK_UP
#define TECLA_BAIXO VK_DOWN
#define TECLA_ENTER VK_RETURN
#define TECLA_ESC VK_ESCAPE
#define TECLA_ESPACO VK_SPACE

/* Tipo de cor RGB de 24 bits */
typedef unsigned long CorRGB;

#define CRIAR_COR(r, g, b) ((CorRGB)RGB((r), (g), (b)))

/* Estrutura de controle da janela grafica */
typedef struct {
    int largura;
    int altura;
    int aberta;
} Tela;

/* Estrutura de raquete em coordenadas de pixels */
typedef struct {
    double x;
    double y;
    double largura;
    double altura;
    CorRGB cor_nucleo;
    CorRGB cor_brilho;
} Raquete;

/* --- Ciclo de vida da janela e temporizacao --- */
int tela_inicializar(Tela *tela, const char *titulo);
void tela_encerrar(void);
int tela_processar_eventos(Tela *tela);
void tela_aguardar_ms(int ms);
unsigned long tela_tempo_ms(void);

/* --- Entrada de teclado (simultanea para gameplay e pulso unico para menus) --- */
int tela_tecla_pressionada(int vk_codigo);
int tela_capturar_tecla(void);

/* --- Primitivas graficas em pixels (Double Buffering GDI) --- */
void tela_limpar(CorRGB cor_fundo);
void tela_desenhar_retangulo_px(int x, int y, int largura, int altura, CorRGB cor);
void tela_desenhar_bloco_brilho(int x,
                                int y,
                                int largura,
                                int altura,
                                CorRGB cor_nucleo,
                                CorRGB cor_brilho,
                                int raio_brilho);
void tela_desenhar_linha_tracejada_v(int x,
                                     int y_ini,
                                     int y_fim,
                                     int largura,
                                     int traco,
                                     int espaco,
                                     CorRGB cor);
void tela_desenhar_texto_px(int x,
                            int y,
                            int largura,
                            int altura,
                            const char *texto,
                            int tamanho_fonte,
                            int peso_fonte,
                            CorRGB cor,
                            int alinhamento);
void tela_renderizar(void);

/* --- Funcoes especificas do Pong --- */
void tela_inicializar_raquete(Raquete *raquete,
                              double x,
                              double y,
                              double largura,
                              double altura,
                              CorRGB cor_nucleo,
                              CorRGB cor_brilho);
void tela_mover_raquete(Raquete *raquete, double delta_y, double y_min, double y_max);
void tela_desenhar_raquete(const Raquete *raquete);
void tela_desenhar_placar_gigante(int pontos_j1, int pontos_j2);

#endif /* BIBTELA_H */