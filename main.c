/*
 * main.c - Jogo Pong Interativo em TUI usando a biblioteca bibtela (ANSI C)
 *
 * Disciplina: Programacao Estruturada (Prof. Jose Eleudson Gurgel Queiroz)
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90)
 */

#include "bibtela.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Configuracoes gerais (~60 FPS reais) */
#define PI 3.14159265
#define META_PONTOS 7
#define FRAME_MS 15
#define DT_FIXO 0.016
#define DT_MAX 0.050
#define FLASH_BORDA_SEG 0.14
#define RASTRO_MAX 3

/* Celulas de terminal sao ~2x mais altas que largos: compensa no eixo Y */
#define ASPECTO_TERMINAL 0.50

/* Velocidades em celulas por segundo e parametros de fisica */
#define VEL_BOLA 44.0
#define INC_VEL 0.07
#define FATOR_VEL_MAX 1.85
#define ANGULO_MAX 0.85

#define VEL_JOGADOR 26.0
#define VEL_CPU_FACIL 14.0
#define VEL_CPU_MEDIO 21.0
#define VEL_CPU_DIFICIL 30.0

typedef enum
{
    MODO_FACIL = 0,
    MODO_MEDIO,
    MODO_DIFICIL,
    MODO_2P
} ModoJogo;

typedef enum
{
    FLUXO_CONTINUAR = 0,
    FLUXO_PAUSAR,
    FLUXO_REINICIAR,
    FLUXO_MENU,
    FLUXO_SAIR
} EstadoFluxo;

/* Coordenadas das bordas e do centro da quadra */
typedef struct
{
    int topo;
    int base;
    int esq;
    int dir;
    int meio_x;
    int meio_y;
    int alt_raquete;
} Quadra;

/* Posicao continua (double) para fisica fluida + rastro inteiro */
typedef struct
{
    double x;
    double y;
    double vx;
    double vy;
    double fator_vel;
    int rastro_x[RASTRO_MAX];
    int rastro_y[RASTRO_MAX];
    int rastro_qtd;
} Bola;

/* Agrupa todo o estado de uma partida em andamento */
typedef struct
{
    ModoJogo modo;
    Quadra q;
    Raquete r1;
    Raquete r2;
    double y1_real;
    double y2_real;
    double tempo_ia;
    double flash_sup;
    double flash_inf;
    Bola bola;
    int pts_j1;
    int pts_j2;
    int rally;
    int maior_rally;
    int maior_vel_pct;
} EstadoPartida;

/* Arredonda um double para o inteiro mais proximo (C89 nao possui round()) */
static int arredondar(double v)
{
    return (v >= 0.0) ? (int)(v + 0.5) : (int)(v - 0.5);
}

static const char *nome_j2(ModoJogo modo)
{
    if (modo == MODO_FACIL)
    {
        return "CPU (FACIL)";
    }
    if (modo == MODO_MEDIO)
    {
        return "CPU (MEDIO)";
    }
    if (modo == MODO_DIFICIL)
    {
        return "CPU (DIFIC)";
    }
    return "JOGADOR 2";
}

/* Reposiciona a bola no centro e sorteia um angulo diagonal (20 a 40 graus) */
static void lancar_bola(Bola *b, const Quadra *q, int dir_x)
{
    double ang;
    int sinal_y;
    int i;

    ang = (double)(20 + (rand() % 21)) * PI / 180.0;
    sinal_y = (rand() % 2 == 0) ? 1 : -1;

    b->x = (double)q->meio_x;
    b->y = (double)q->meio_y;
    b->fator_vel = 1.0;
    b->vx = (double)dir_x * VEL_BOLA * cos(ang);
    b->vy = (double)sinal_y * VEL_BOLA * sin(ang) * ASPECTO_TERMINAL;
    b->rastro_qtd = 0;

    for (i = 0; i < RASTRO_MAX; i++)
    {
        b->rastro_x[i] = q->meio_x;
        b->rastro_y[i] = q->meio_y;
    }
}

/* Inicializa limites da quadra, placar, raquetes e primeiro saque */
static void inicializar_partida(const Tela *tela, EstadoPartida *e, ModoJogo modo)
{
    int y_ini;

    e->q.topo = 2;
    e->q.base = tela->linhas - 2;
    e->q.esq = 1;
    e->q.dir = tela->colunas - 2;
    e->q.meio_x = (e->q.esq + e->q.dir) / 2;
    e->q.meio_y = (e->q.topo + e->q.base) / 2;
    e->q.alt_raquete = (tela->linhas >= 28) ? 5 : 4;

    e->modo = modo;
    e->pts_j1 = 0;
    e->pts_j2 = 0;
    e->rally = 0;
    e->maior_rally = 0;
    e->maior_vel_pct = 100;
    e->tempo_ia = 0.0;
    e->flash_sup = 0.0;
    e->flash_inf = 0.0;

    y_ini = e->q.meio_y - (e->q.alt_raquete / 2);
    tela_inicializar_raquete(&e->r1, e->q.esq + 2, y_ini, e->q.alt_raquete, COR_RAQUETE_1, '#');
    tela_inicializar_raquete(&e->r2, e->q.dir - 2, y_ini, e->q.alt_raquete, COR_RAQUETE_2, '#');
    e->y1_real = (double)y_ini;
    e->y2_real = (double)y_ini;

    lancar_bola(&e->bola, &e->q, (rand() % 2 == 0) ? 1 : -1);
}

/* Monta toda a cena da partida na matriz logica da bibtela */
static void desenhar_cena(Tela *tela,
                          const EstadoPartida *e,
                          int cor_placar,
                          int cor_info,
                          int mostrar_bola)
{
    int i;
    int c;
    int vel_pct;

    vel_pct = arredondar(e->bola.fator_vel * 100.0);

    tela_limpar_matriz(tela);
    tela_desenhar_placar_destaque(tela,
                                  e->pts_j1,
                                  e->pts_j2,
                                  "JOGADOR 1",
                                  nome_j2(e->modo),
                                  vel_pct,
                                  e->rally,
                                  META_PONTOS,
                                  cor_placar,
                                  cor_info);

    tela_desenhar_retangulo(tela,
                            e->q.topo,
                            e->q.esq,
                            e->q.base,
                            e->q.dir,
                            '-',
                            '|',
                            '+',
                            COR_BORDA);

    /* Destaque breve no teto/chao quando a bola quica */
    if (e->flash_sup > 0.0)
    {
        for (c = e->q.esq + 1; c < e->q.dir; c++)
        {
            tela_definir_caractere(tela, e->q.topo, c, '=', COR_PLACAR);
        }
    }
    if (e->flash_inf > 0.0)
    {
        for (c = e->q.esq + 1; c < e->q.dir; c++)
        {
            tela_definir_caractere(tela, e->q.base, c, '=', COR_PLACAR);
        }
    }

    tela_desenhar_linha_vertical_pontilhada(tela,
                                            e->q.topo + 1,
                                            e->q.base - 1,
                                            e->q.meio_x,
                                            ':',
                                            COR_REDE);

    tela_desenhar_raquete(tela, &e->r1);
    tela_desenhar_raquete(tela, &e->r2);

    if (mostrar_bola)
    {
        for (i = e->bola.rastro_qtd - 1; i >= 1; i--)
        {
            tela_definir_caractere(tela,
                                   e->bola.rastro_y[i],
                                   e->bola.rastro_x[i],
                                   (i == 1) ? '*' : '.',
                                   COR_REDE);
        }
        tela_definir_caractere(tela,
                               arredondar(e->bola.y),
                               arredondar(e->bola.x),
                               'O',
                               COR_BOLA);
    }

    tela_escrever_centralizado(
        tela,
        tela->linhas - 1,
        (e->modo == MODO_2P)
            ? "[W/S] J1   [Setas] J2   [P] Pausar   [ESC/Q] Menu"
            : "[W/S ou Setas] Mover Raquete   [P] Pausar   [ESC/Q] Menu",
        COR_TITULO);
}

/* Atualiza a posicao continua da raquete (double) e aplica o deslocamento via bibtela */
static void mover_raquete_suave(Raquete *r,
                                double *y_real,
                                int dir,
                                double vel,
                                double dt,
                                int lin_min,
                                int lin_max)
{
    int y_max;
    int delta;

    if (dir == 0)
    {
        return;
    }

    y_max = lin_max - r->altura + 1;
    *y_real += (double)dir * vel * dt;

    if (*y_real < (double)lin_min)
    {
        *y_real = (double)lin_min;
    }
    else if (*y_real > (double)y_max)
    {
        *y_real = (double)y_max;
    }

    delta = arredondar(*y_real) - r->y;
    if (delta != 0)
    {
        tela_mover_raquete(r, delta, lin_min, lin_max);
    }
}

/* Calcula novo angulo conforme ponto de impacto na raquete e acelera a bola */
static void aplicar_rebote(EstadoPartida *e, const Raquete *r, int nova_dir_x)
{
    double centro;
    double rel;
    double ang;
    int vel_pct;

    centro = (double)r->y + ((double)(r->altura - 1) / 2.0);
    rel = (e->bola.y - centro) / ((double)r->altura / 2.0);

    if (rel < -1.0)
    {
        rel = -1.0;
    }
    else if (rel > 1.0)
    {
        rel = 1.0;
    }

    /* Evita rebotes completamente horizontais */
    if (fabs(rel) < 0.08)
    {
        rel = (e->bola.vy >= 0.0) ? 0.14 : -0.14;
    }

    ang = rel * ANGULO_MAX;
    e->bola.vx = (double)nova_dir_x * VEL_BOLA * cos(ang);
    e->bola.vy = VEL_BOLA * sin(ang) * ASPECTO_TERMINAL;

    e->bola.fator_vel += INC_VEL;
    if (e->bola.fator_vel > FATOR_VEL_MAX)
    {
        e->bola.fator_vel = FATOR_VEL_MAX;
    }

    e->rally++;
    if (e->rally > e->maior_rally)
    {
        e->maior_rally = e->rally;
    }

    vel_pct = arredondar(e->bola.fator_vel * 100.0);
    if (vel_pct > e->maior_vel_pct)
    {
        e->maior_vel_pct = vel_pct;
    }
}

/* Inteligencia artificial da CPU com 3 niveis de dificuldade */
static void atualizar_cpu(EstadoPartida *e, double dt)
{
    double vel;
    double centro;
    double alvo;
    int col_ativa;
    int dir;

    if (e->modo == MODO_FACIL)
    {
        vel = VEL_CPU_FACIL;
        col_ativa = e->q.meio_x + 4;
    }
    else if (e->modo == MODO_MEDIO)
    {
        vel = VEL_CPU_MEDIO;
        col_ativa = e->q.meio_x - 12;
    }
    else
    {
        vel = VEL_CPU_DIFICIL;
        col_ativa = e->q.esq + 1;
    }

    centro = e->y2_real + ((double)(e->r2.altura - 1) / 2.0);
    alvo = (double)e->q.meio_y;
    e->tempo_ia += dt;

    if (e->bola.vx > 0.0 && e->bola.x >= (double)col_ativa)
    {
        alvo = e->bola.y;
        if (e->modo == MODO_DIFICIL)
        {
            alvo += e->bola.vy * 0.08;
        }
        else if (e->modo == MODO_FACIL)
        {
            alvo += sin(e->tempo_ia * 3.0) * 1.2;
        }
    }

    dir = 0;
    if (alvo < centro - 0.35)
    {
        dir = -1;
    }
    else if (alvo > centro + 0.35)
    {
        dir = 1;
    }

    mover_raquete_suave(&e->r2, &e->y2_real, dir, vel, dt, e->q.topo + 1, e->q.base - 1);
}

/* Explosao de particulas em 8 direcoes e piscar de borda/placar ao marcar ponto */
static void animar_ponto(Tela *tela,
                         const EstadoPartida *e,
                         int imp_x,
                         int imp_y,
                         int direita,
                         int cor_v,
                         const char *msg)
{
    static const int dx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
    static const int dy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
    int f;
    int i;
    int l;
    int raio;
    int px;
    int py;
    int piscar;
    int borda_col;
    char ch_p;

    borda_col = direita ? e->q.dir : e->q.esq;

    for (f = 0; f < 14; f++)
    {
        piscar = ((f / 2) % 2 == 0);
        desenhar_cena(tela,
                      e,
                      piscar ? cor_v : COR_PLACAR,
                      piscar ? COR_PLACAR : COR_TITULO,
                      0);

        for (l = e->q.topo + 1; l < e->q.base; l++)
        {
            tela_definir_caractere(tela,
                                   l,
                                   borda_col,
                                   piscar ? '!' : '#',
                                   piscar ? COR_ALERTA : cor_v);
        }

        raio = (f / 4) + 1;
        ch_p = (f < 7) ? '*' : ((f < 11) ? '+' : '.');
        if (f < 7)
        {
            tela_definir_caractere(tela,
                                   imp_y,
                                   imp_x,
                                   (f < 3) ? 'X' : '+',
                                   (f < 3) ? COR_PLACAR : COR_ALERTA);
        }

        for (i = 0; i < 8; i++)
        {
            px = imp_x + dx[i] * raio;
            py = imp_y + dy[i] * ((raio + 1) / 2);
            if (px > e->q.esq && px < e->q.dir && py > e->q.topo && py < e->q.base)
            {
                tela_definir_caractere(tela,
                                       py,
                                       px,
                                       ch_p,
                                       (i % 2 == 0) ? COR_PLACAR : cor_v);
            }
        }

        if (f >= 2)
        {
            tela_escrever_centralizado(tela,
                                       e->q.meio_y - 1,
                                       msg,
                                       piscar ? cor_v : COR_PLACAR);
        }

        tela_renderizar(tela);
        tela_aguardar_ms(38);
    }

    /* Descarta teclas acumuladas durante a animacao */
    while (tela_capturar_tecla() != TECLA_NENHUMA)
    {
    }
}

/* Contabiliza ponto, dispara animacao e prepara o proximo saque */
static void marcar_ponto(Tela *tela, EstadoPartida *e, int ponto_j1)
{
    int imp_y;
    int imp_x;
    const char *msg;

    imp_y = arredondar(e->bola.y);
    if (imp_y < e->q.topo + 1)
    {
        imp_y = e->q.topo + 1;
    }
    else if (imp_y > e->q.base - 1)
    {
        imp_y = e->q.base - 1;
    }

    imp_x = ponto_j1 ? (e->q.dir - 1) : (e->q.esq + 1);
    if (ponto_j1)
    {
        e->pts_j1++;
        msg = "+1 PONTO PARA JOGADOR 1!";
    }
    else
    {
        e->pts_j2++;
        msg = (e->modo == MODO_2P) ? "+1 PONTO PARA JOGADOR 2!" : "+1 PONTO PARA A CPU!";
    }

    e->rally = 0;
    e->flash_sup = 0.0;
    e->flash_inf = 0.0;

    animar_ponto(tela, e, imp_x, imp_y, ponto_j1, ponto_j1 ? COR_RAQUETE_1 : COR_RAQUETE_2, msg);

    if (e->pts_j1 < META_PONTOS && e->pts_j2 < META_PONTOS)
    {
        lancar_bola(&e->bola, &e->q, ponto_j1 ? 1 : -1);
    }
}

/* Atualiza posicao da bola, colisoes e rastro; retorna 1 se houve ponto */
static int atualizar_bola(Tela *tela, EstadoPartida *e, double dt)
{
    double x_ant;
    int bx;
    int by;
    int i;

    if (e->flash_sup > 0.0)
    {
        e->flash_sup -= dt;
        if (e->flash_sup < 0.0)
        {
            e->flash_sup = 0.0;
        }
    }
    if (e->flash_inf > 0.0)
    {
        e->flash_inf -= dt;
        if (e->flash_inf < 0.0)
        {
            e->flash_inf = 0.0;
        }
    }

    x_ant = e->bola.x;
    e->bola.x += e->bola.vx * e->bola.fator_vel * dt;
    e->bola.y += e->bola.vy * e->bola.fator_vel * dt;

    /* Quique nas bordas superior e inferior */
    if (e->bola.y < (double)(e->q.topo + 1))
    {
        e->bola.y = (double)(e->q.topo + 1);
        e->bola.vy = fabs(e->bola.vy);
        e->flash_sup = FLASH_BORDA_SEG;
    }
    else if (e->bola.y > (double)(e->q.base - 1))
    {
        e->bola.y = (double)(e->q.base - 1);
        e->bola.vy = -fabs(e->bola.vy);
        e->flash_inf = FLASH_BORDA_SEG;
    }

    /* Colisao com raquete esquerda (J1) e direita (J2/CPU) */
    if (e->bola.vx < 0.0 &&
        x_ant >= (double)e->r1.x &&
        e->bola.x <= (double)e->r1.x + 1.0 &&
        e->bola.y >= (double)e->r1.y - 0.6 &&
        e->bola.y <= (double)(e->r1.y + e->r1.altura - 1) + 0.6)
    {
        e->bola.x = (double)e->r1.x + 1.0;
        aplicar_rebote(e, &e->r1, 1);
    }
    else if (e->bola.vx > 0.0 &&
             x_ant <= (double)e->r2.x &&
             e->bola.x >= (double)e->r2.x - 1.0 &&
             e->bola.y >= (double)e->r2.y - 0.6 &&
             e->bola.y <= (double)(e->r2.y + e->r2.altura - 1) + 0.6)
    {
        e->bola.x = (double)e->r2.x - 1.0;
        aplicar_rebote(e, &e->r2, -1);
    }

    /* Verificacao de ponto nas laterais */
    if (e->bola.x <= (double)(e->q.esq + 1))
    {
        marcar_ponto(tela, e, 0);
        return 1;
    }
    if (e->bola.x >= (double)(e->q.dir - 1))
    {
        marcar_ponto(tela, e, 1);
        return 1;
    }

    /* Atualiza o rastro quando a bola muda de celula */
    bx = arredondar(e->bola.x);
    by = arredondar(e->bola.y);
    if (e->bola.rastro_qtd == 0 || e->bola.rastro_x[0] != bx || e->bola.rastro_y[0] != by)
    {
        for (i = RASTRO_MAX - 1; i > 0; i--)
        {
            e->bola.rastro_x[i] = e->bola.rastro_x[i - 1];
            e->bola.rastro_y[i] = e->bola.rastro_y[i - 1];
        }
        e->bola.rastro_x[0] = bx;
        e->bola.rastro_y[0] = by;
        if (e->bola.rastro_qtd < RASTRO_MAX)
        {
            e->bola.rastro_qtd++;
        }
    }

    return 0;
}

/* Janela de pausa centralizada com fundo limpo */
static EstadoFluxo exibir_pausa(Tela *tela, const EstadoPartida *e)
{
    int tecla;
    int l0;
    int c0;
    int c1;

    l0 = e->q.meio_y - 4;
    c0 = e->q.meio_x - 22;
    c1 = e->q.meio_x + 22;

    tela_configurar_bloqueio(35);
    while (1)
    {
        desenhar_cena(tela, e, COR_PLACAR, COR_TITULO, 1);
        tela_preencher_retangulo(tela, l0 + 1, c0 + 1, l0 + 6, c1 - 1, ' ', COR_PADRAO);
        tela_desenhar_retangulo(tela, l0, c0, l0 + 7, c1, '=', '|', '+', COR_ALERTA);
        tela_escrever_centralizado(tela, l0 + 2, "JOGO PAUSADO", COR_ALERTA);
        tela_escrever_centralizado(tela, l0 + 4, "[P / Espaco] Continuar", COR_PLACAR);
        tela_escrever_centralizado(tela, l0 + 5, "[R] Reiniciar   [Q / ESC] Menu", COR_PADRAO);
        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == 'p' || tecla == 'P' || tecla == TECLA_ESPACO)
        {
            tela_configurar_bloqueio(0);
            return FLUXO_CONTINUAR;
        }
        if (tecla == 'r' || tecla == 'R')
        {
            tela_configurar_bloqueio(0);
            return FLUXO_REINICIAR;
        }
        if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC)
        {
            tela_configurar_bloqueio(0);
            return FLUXO_MENU;
        }
    }
}

/* Le pausa/menu via getch() e movimenta raquetes (Windows continuo / Linux por evento) */
static EstadoFluxo ler_entradas(EstadoPartida *e, double dt)
{
    int tecla;
    int lidos;
    int d1;
    int d2;
    int lmin;
    int lmax;
    int continuo;

    lidos = 0;
    d1 = 0;
    d2 = 0;
    lmin = e->q.topo + 1;
    lmax = e->q.base - 1;
    continuo = tela_suporta_leitura_continua();

    while (lidos < 16 && (tecla = tela_capturar_tecla()) != TECLA_NENHUMA)
    {
        lidos++;
        if (tecla == 'p' || tecla == 'P')
        {
            return FLUXO_PAUSAR;
        }
        if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC)
        {
            return FLUXO_MENU;
        }

        if (!continuo)
        {
            if (tecla == 'w' || tecla == 'W')
            {
                d1 = -1;
            }
            else if (tecla == 's' || tecla == 'S')
            {
                d1 = 1;
            }
            else if (tecla == TECLA_CIMA)
            {
                if (e->modo == MODO_2P)
                {
                    d2 = -1;
                }
                else
                {
                    d1 = -1;
                }
            }
            else if (tecla == TECLA_BAIXO)
            {
                if (e->modo == MODO_2P)
                {
                    d2 = 1;
                }
                else
                {
                    d1 = 1;
                }
            }
        }
    }

    if (continuo)
    {
        if (tela_tecla_pressionada('W'))
        {
            d1--;
        }
        if (tela_tecla_pressionada('S'))
        {
            d1++;
        }

        if (e->modo == MODO_2P)
        {
            if (tela_tecla_pressionada(TECLA_CIMA))
            {
                d2--;
            }
            if (tela_tecla_pressionada(TECLA_BAIXO))
            {
                d2++;
            }
        }
        else
        {
            if (tela_tecla_pressionada(TECLA_CIMA))
            {
                d1--;
            }
            if (tela_tecla_pressionada(TECLA_BAIXO))
            {
                d1++;
            }
            if (d1 < -1)
            {
                d1 = -1;
            }
            else if (d1 > 1)
            {
                d1 = 1;
            }
        }

        mover_raquete_suave(&e->r1, &e->y1_real, d1, VEL_JOGADOR, dt, lmin, lmax);
        if (e->modo == MODO_2P)
        {
            mover_raquete_suave(&e->r2, &e->y2_real, d2, VEL_JOGADOR, dt, lmin, lmax);
        }
    }
    else
    {
        if (d1 != 0)
        {
            tela_mover_raquete(&e->r1, d1, lmin, lmax);
            e->y1_real = (double)e->r1.y;
        }
        if (d2 != 0)
        {
            tela_mover_raquete(&e->r2, d2, lmin, lmax);
            e->y2_real = (double)e->r2.y;
        }
    }

    return FLUXO_CONTINUAR;
}

/* Reaproveita tela_exibir_menu() para exibir o vencedor, resumo e opcoes pos-partida */
static EstadoFluxo exibir_fim_de_partida(Tela *tela, const EstadoPartida *e)
{
    static const char *opcoes[3] = {
        "Jogar Novamente (Mesmo Modo)",
        "Voltar ao Menu Principal",
        "Sair do Jogo"
    };
    char titulo[64];
    char subtitulo[128];
    int esc;

    if (e->pts_j1 >= META_PONTOS)
    {
        sprintf(titulo, "VITORIA DO JOGADOR 1!");
    }
    else
    {
        sprintf(titulo, "VITORIA DE %s!", nome_j2(e->modo));
    }

    sprintf(subtitulo,
            "Placar: %02d x %02d | Maior Rally: %d | Vel. Max: %d%%",
            e->pts_j1,
            e->pts_j2,
            e->maior_rally,
            e->maior_vel_pct);

    esc = tela_exibir_menu(tela, titulo, subtitulo, opcoes, 3);
    if (esc == 0)
    {
        return FLUXO_REINICIAR;
    }
    if (esc == 1)
    {
        return FLUXO_MENU;
    }
    return FLUXO_SAIR;
}

/* Laco principal da partida (~60 FPS reais, dormindo apenas o tempo restante) */
static EstadoFluxo executar_partida(Tela *tela, ModoJogo modo)
{
    EstadoPartida e;
    EstadoFluxo fluxo;
    int usa_relogio;
    unsigned long tempo_anterior;
    unsigned long inicio_quadro;
    unsigned long gasto_ms;
    double dt;

    tela_atualizar_dimensoes(tela);
    inicializar_partida(tela, &e, modo);
    tela_configurar_bloqueio(0);

    usa_relogio = tela_suporta_relogio_ms();
    tempo_anterior = tela_tempo_ms();

    while (1)
    {
        inicio_quadro = tela_tempo_ms();
        if (usa_relogio)
        {
            dt = (double)(inicio_quadro - tempo_anterior) / 1000.0;
            tempo_anterior = inicio_quadro;
            if (dt <= 0.0)
            {
                dt = DT_FIXO;
            }
            else if (dt > DT_MAX)
            {
                dt = DT_MAX;
            }
        }
        else
        {
            dt = DT_FIXO;
        }

        fluxo = ler_entradas(&e, dt);
        if (fluxo == FLUXO_PAUSAR)
        {
            fluxo = exibir_pausa(tela, &e);
            tempo_anterior = tela_tempo_ms();
        }
        if (fluxo == FLUXO_MENU)
        {
            return FLUXO_MENU;
        }
        if (fluxo == FLUXO_REINICIAR)
        {
            inicializar_partida(tela, &e, modo);
            tempo_anterior = tela_tempo_ms();
            continue;
        }

        if (e.modo != MODO_2P)
        {
            atualizar_cpu(&e, dt);
        }

        if (atualizar_bola(tela, &e, dt))
        {
            if (e.pts_j1 >= META_PONTOS || e.pts_j2 >= META_PONTOS)
            {
                return exibir_fim_de_partida(tela, &e);
            }
            tempo_anterior = tela_tempo_ms();
            continue;
        }

        desenhar_cena(tela, &e, COR_PLACAR, COR_TITULO, 1);
        tela_renderizar(tela);

        if (usa_relogio)
        {
            gasto_ms = tela_tempo_ms() - inicio_quadro;
            if (gasto_ms < (unsigned long)FRAME_MS)
            {
                tela_aguardar_ms((int)((unsigned long)FRAME_MS - gasto_ms));
            }
        }
        else
        {
            tela_aguardar_ms(FRAME_MS);
        }
    }
}

static void exibir_instrucoes(Tela *tela)
{
    static const char *texto[9] = {
        "CONTROLES:",
        "  - Jogador 1 (Esquerda) : W (sobe) e S (desce)",
        "  - Jogador 2 (Direita)  : Setas Cima e Baixo (modo 2P)",
        "  - Modo 1 Jogador       : W/S ou Setas movem sua raquete",
        "  - Pausar / Sair        : P pausa | ESC ou Q sai",
        "REGRAS E INOVACOES:",
        "  - Vence quem atingir 7 pontos primeiro.",
        "  - Ponto de impacto na raquete altera o angulo e acelera a bola.",
        "  - Rastro da bola, explosao de particulas e piscar de borda ao pontuar."
    };
    int tecla;
    int i;
    int cor;
    int base_y;
    int col_ini;

    tela_configurar_bloqueio(35);
    while (1)
    {
        tela_atualizar_dimensoes(tela);
        tela_limpar_matriz(tela);
        tela_desenhar_retangulo(tela, 0, 0, tela->linhas - 1, tela->colunas - 1, '=', '|', '+', COR_BORDA);

        base_y = (tela->linhas - 15) / 2;
        if (base_y < 2)
        {
            base_y = 2;
        }
        col_ini = (tela->colunas - 72) / 2;
        if (col_ini < 3)
        {
            col_ini = 3;
        }

        tela_escrever_centralizado(tela, base_y, "INSTRUCOES E CONTROLES", COR_PLACAR);
        for (i = 0; i < 9; i++)
        {
            if (i == 0 || i == 5)
            {
                cor = COR_TITULO;
            }
            else if (i == 1)
            {
                cor = COR_RAQUETE_1;
            }
            else if (i == 2)
            {
                cor = COR_RAQUETE_2;
            }
            else
            {
                cor = COR_PADRAO;
            }
            tela_escrever_texto(tela, base_y + 2 + i, col_ini, texto[i], cor);
        }

        tela_escrever_centralizado(tela, base_y + 13, "Equipe: Samuel Moreira Alencar, Luidi e Savio", COR_PLACAR);
        tela_escrever_centralizado(tela, tela->linhas - 2, "Pressione ENTER ou ESC para voltar", COR_DESTAQUE);
        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO ||
            tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q')
        {
            return;
        }
    }
}

int main(void)
{
    static const char *opcoes[6] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "Instrucoes e Controles",
        "Sair"
    };
    Tela tela;
    int escolha;
    EstadoFluxo fluxo;

    srand((unsigned int)time(NULL));
    tela_inicializar(&tela, 0);

    while (1)
    {
        escolha = tela_exibir_menu(&tela, "PONG INTERATIVO", "Selecione o modo de jogo:", opcoes, 6);
        if (escolha == -1 || escolha == 5)
        {
            break;
        }
        if (escolha == 4)
        {
            exibir_instrucoes(&tela);
            continue;
        }

        do
        {
            fluxo = executar_partida(&tela, (ModoJogo)escolha);
        } while (fluxo == FLUXO_REINICIAR);

        if (fluxo == FLUXO_SAIR)
        {
            break;
        }
    }

    tela_encerrar();
    return 0;
}
