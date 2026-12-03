/*
 * bibtela.h - Biblioteca Grafica 2D Neon em Win32 GDI (ANSI C)
 */

#ifndef BIBTELA_H
#define BIBTELA_H

#include <windows.h>

#define JANELA_LARGURA 960
#define JANELA_ALTURA 540

typedef COLORREF CorRGB;
#define CRIAR_COR(r, g, b) RGB((r), (g), (b))

#define TECLA_ESPACO VK_SPACE
#define TECLA_ESC VK_ESCAPE
#define TECLA_CIMA VK_UP
#define TECLA_BAIXO VK_DOWN
#define TECLA_ESQUERDA VK_LEFT
#define TECLA_DIREITA VK_RIGHT
#define TECLA_ENTER VK_RETURN

typedef struct {
    double x;
    double y;
    double largura;
    double altura;
    CorRGB cor_nucleo;
    CorRGB cor_brilho;
} Raquete;

typedef struct {
    int aberta;
    HWND hwnd;
} Tela;

int tela_inicializar(Tela *tela, const char *titulo);
void tela_encerrar(void);
int tela_processar_eventos(Tela *tela);
void tela_limpar(CorRGB cor);
void tela_renderizar(void);
void tela_aguardar_ms(int ms);
unsigned long tela_tempo_ms(void);
int tela_tecla_pressionada(int vk);

void tela_alternar_tela_cheia(void);
int tela_esta_tela_cheia(void);
int tela_mouse_x(void);
int tela_mouse_y(void);
int tela_mouse_pressionado(void);
int tela_mouse_clicou(void);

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
                                     int tam_traco,
                                     int espaco,
                                     CorRGB cor);
void tela_desenhar_texto_px(int x,
                            int y,
                            int largura,
                            int altura,
                            const char *texto,
                            int tamanho_fonte,
                            int peso,
                            CorRGB cor,
                            int alinhamento);
void tela_desenhar_placar_gigante(int pontos_j1, int pontos_j2);

void tela_inicializar_raquete(Raquete *raquete,
                              double x,
                              double y,
                              double largura,
                              double altura,
                              CorRGB cor_nucleo,
                              CorRGB cor_brilho);
void tela_mover_raquete(Raquete *raquete, double dy, double limite_sup, double limite_inf);
void tela_desenhar_raquete(const Raquete *raquete);

#endif  