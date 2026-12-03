/*
 * main.c - Jogo Pong Grafico Neon em Win32 GDI (ANSI C) com Poderes Especiais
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

/* Dimensoes da quadra grafica */
#define BORDA_H_ALTURA 12
#define FAIXA_LATERAL_LARG 18
#define ARENA_TOP BORDA_H_ALTURA
#define ARENA_BOTTOM (JANELA_ALTURA - BORDA_H_ALTURA)
#define ARENA_LEFT FAIXA_LATERAL_LARG
#define ARENA_RIGHT (JANELA_LARGURA - FAIXA_LATERAL_LARG)

/* Parametros das raquetes, paredes e bola */
#define RAQUETE_LARG 12.0
#define RAQUETE_ALT 86.0
#define RAQUETE_VEL 7.2
#define RAQUETE_J1_X 42.0
#define RAQUETE_J2_X (JANELA_LARGURA - 42.0 - RAQUETE_LARG)

#define PAREDE_LARG 14.0
#define PAREDE_ALT 184.0
#define PAREDE_J1_X 106.0
#define PAREDE_J2_X (JANELA_LARGURA - 106.0 - PAREDE_LARG)

#define BOLA_TAM 12.0
#define BOLA_VEL_INICIAL 7.0
#define BOLA_VEL_INCREMENTO 0.55
#define BOLA_VEL_MAX 14.5
#define BOLA_VEL_SUPER 16.4
#define ANGULO_MAX_RAD 0.85

#define META_PONTOS 7
#define FRAME_ALVO_MS 16
#define MAX_ESTRELAS 75
#define MAX_PARTICULAS 180
#define RASTRO_MAX 12

/* Paleta de cores (visual arcade neon) */
#define COR_FUNDO_ESCURO CRIAR_COR(8, 8, 12)
#define COR_BORDA_BRANCA CRIAR_COR(245, 245, 240)
#define COR_FAIXA_ESQ CRIAR_COR(26, 108, 72)
#define COR_FAIXA_DIR CRIAR_COR(128, 22, 48)
#define COR_J1_NUCLEO CRIAR_COR(75, 255, 168)
#define COR_J1_BRILHO CRIAR_COR(22, 115, 72)
#define COR_J2_NUCLEO CRIAR_COR(255, 24, 82)
#define COR_J2_BRILHO CRIAR_COR(125, 18, 45)
#define COR_BOLA_NUCLEO CRIAR_COR(255, 238, 28)
#define COR_BOLA_BRILHO CRIAR_COR(120, 105, 12)
#define COR_SUPER_NUCLEO CRIAR_COR(255, 255, 255)
#define COR_SUPER_FOGO CRIAR_COR(255, 95, 20)
#define COR_SUPER_CIANO CRIAR_COR(40, 235, 255)
#define COR_PAREDE_TRINCADA CRIAR_COR(255, 165, 35)
#define COR_PART_AMARELA CRIAR_COR(255, 232, 55)
#define COR_PART_ROSA CRIAR_COR(255, 48, 118)
#define COR_PART_CIANO CRIAR_COR(55, 235, 255)
#define COR_TEXTO_SUAVE CRIAR_COR(150, 160, 175)
#define COR_DESTAQUE_MENU CRIAR_COR(75, 255, 168)
#define COR_CARTAO_FUNDO CRIAR_COR(15, 18, 26)

typedef enum {
    MODO_CPU_FACIL = 0,
    MODO_CPU_MEDIO = 1,
    MODO_CPU_DIFICIL = 2,
    MODO_2_JOGADORES = 3
} ModoJogo;

typedef enum {
    PODER_NENHUM = 0,
    PODER_SUPER_BOLA = 1,
    PODER_PAREDE = 2
} TipoPoder;

typedef enum {
    ACAO_MENU = 0,
    ACAO_REINICIAR = 1,
    ACAO_SAIR = 2
} AcaoPosPartida;

typedef struct {
    int x;
    int y;
    int tam;
    CorRGB cor;
} Estrela;

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    int vida;
    int vida_max;
    int tam;
    CorRGB cor;
} Particula;

typedef struct {
    int ativa;
    int vida;
    double x;
    double y;
    double largura;
    double altura;
    int flash;
} Parede;

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double velocidade;
    int super_ativa;
    int dono_super;
    double rastro_x[RASTRO_MAX];
    double rastro_y[RASTRO_MAX];
} Bola;

typedef struct {
    ModoJogo modo;
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    Raquete j1;
    Raquete j2;
    Parede parede_j1;
    Parede parede_j2;
    Bola bola;
    Estrela estrelas[MAX_ESTRELAS];
    Particula particulas[MAX_PARTICULAS];
    int pontos_j1;
    int pontos_j2;
    int sequencia_j1;
    int sequencia_j2;
    int rally_atual;
    int maior_rally;
    int maior_vel_pct;
    int flash_j1;
    int flash_j2;
    int banner_timer;
    CorRGB banner_cor;
    char banner_texto[64];
} EstadoPartida;

static const char *obter_nome_poder(TipoPoder poder) {
    if (poder == PODER_SUPER_BOLA) {
        return "SUPER BOLA";
    }
    if (poder == PODER_PAREDE) {
        return "PAREDE PROTETORA";
    }
    return "SEM PODER";
}

static const char *obter_nome_j2(ModoJogo modo) {
    if (modo == MODO_CPU_FACIL) {
        return "CPU (FACIL)";
    }
    if (modo == MODO_CPU_MEDIO) {
        return "CPU (MEDIO)";
    }
    if (modo == MODO_CPU_DIFICIL) {
        return "CPU (DIFICIL)";
    }
    return "JOGADOR 2";
}

/*
 * Gera micropontos de poeira estelar no fundo escuro.
 */
static void inicializar_estrelas(Estrela estrelas[]) {
    int i;
    int brilho;

    for (i = 0; i < MAX_ESTRELAS; i++) {
        estrelas[i].x = ARENA_LEFT + (rand() % (ARENA_RIGHT - ARENA_LEFT));
        estrelas[i].y = ARENA_TOP + (rand() % (ARENA_BOTTOM - ARENA_TOP));
        estrelas[i].tam = (rand() % 5 == 0) ? 3 : 2;
        brilho = 45 + (rand() % 65);
        estrelas[i].cor = CRIAR_COR(brilho, brilho, brilho + 8);
    }
}

/*
 * Cria um anel expansivo de particulas coloridas no ponto de impacto.
 */
static void disparar_anel_particulas(Particula particulas[],
                                     double cx,
                                     double cy,
                                     int quantidade,
                                     double velocidade_anel,
                                     CorRGB cor_extra) {
    int i;
    int criadas;
    double angulo;
    double vel;

    criadas = 0;
    for (i = 0; i < MAX_PARTICULAS && criadas < quantidade; i++) {
        if (particulas[i].vida <= 0) {
            angulo = (2.0 * 3.14159265 * (double)criadas) / (double)quantidade;
            angulo += ((double)((rand() % 20) - 10)) * 0.015;
            vel = velocidade_anel * (0.82 + ((double)(rand() % 36)) / 100.0);

            particulas[i].x = cx;
            particulas[i].y = cy;
            particulas[i].vx = cos(angulo) * vel;
            particulas[i].vy = sin(angulo) * vel;
            particulas[i].vida_max = 22 + (rand() % 14);
            particulas[i].vida = particulas[i].vida_max;
            particulas[i].tam = (rand() % 3 == 0) ? 4 : 3;

            if (criadas % 3 == 0) {
                particulas[i].cor = COR_PART_ROSA;
            } else if (criadas % 3 == 1) {
                particulas[i].cor = COR_PART_AMARELA;
            } else {
                particulas[i].cor = cor_extra;
            }
            criadas++;
        }
    }
}

static void atualizar_particulas(Particula particulas[]) {
    int i;

    for (i = 0; i < MAX_PARTICULAS; i++) {
        if (particulas[i].vida > 0) {
            particulas[i].x += particulas[i].vx;
            particulas[i].y += particulas[i].vy;
            particulas[i].vx *= 0.96;
            particulas[i].vy *= 0.96;
            particulas[i].vida--;
        }
    }
}

static void desenhar_particulas(const Particula particulas[]) {
    int i;

    for (i = 0; i < MAX_PARTICULAS; i++) {
        if (particulas[i].vida > 0) {
            tela_desenhar_retangulo_px((int)(particulas[i].x + 0.5),
                                       (int)(particulas[i].y + 0.5),
                                       particulas[i].tam,
                                       particulas[i].tam,
                                       particulas[i].cor);
        }
    }
}

static void definir_banner(EstadoPartida *estado, const char *texto, CorRGB cor) {
    sprintf(estado->banner_texto, "%s", texto);
    estado->banner_cor = cor;
    estado->banner_timer = 115;
}

static void lancar_bola(Bola *bola, int direcao_x, int super_ativa, int dono_super) {
    double angulo;
    int sinal_y;
    int i;

    bola->x = (JANELA_LARGURA / 2.0) - (BOLA_TAM / 2.0);
    bola->y = (JANELA_ALTURA / 2.0) - (BOLA_TAM / 2.0);
    bola->super_ativa = super_ativa;
    bola->dono_super = dono_super;
    bola->velocidade = super_ativa ? BOLA_VEL_SUPER : BOLA_VEL_INICIAL;

    angulo = ((double)(12 + (rand() % 18))) * 3.14159265 / 180.0;
    sinal_y = (rand() % 2 == 0) ? 1 : -1;

    bola->vx = (double)direcao_x * bola->velocidade * cos(angulo);
    bola->vy = (double)sinal_y * bola->velocidade * sin(angulo);

    for (i = 0; i < RASTRO_MAX; i++) {
        bola->rastro_x[i] = bola->x;
        bola->rastro_y[i] = bola->y;
    }
}

static void ativar_parede_jogador(EstadoPartida *estado, int jogador) {
    Parede *p;
    double py;
    int i;
    CorRGB cor_efeito;

    if (jogador == 1) {
        p = &estado->parede_j1;
        p->x = PAREDE_J1_X;
        cor_efeito = COR_J1_NUCLEO;
    } else {
        p = &estado->parede_j2;
        p->x = PAREDE_J2_X;
        cor_efeito = COR_J2_NUCLEO;
    }

    p->y = (JANELA_ALTURA / 2.0) - (PAREDE_ALT / 2.0);
    p->largura = PAREDE_LARG;
    p->altura = PAREDE_ALT;
    p->ativa = 1;
    p->vida = 2;
    p->flash = 10;

    for (i = 0; i < 4; i++) {
        py = p->y + ((p->altura / 4.0) * (double)i) + 20.0;
        disparar_anel_particulas(estado->particulas,
                                 p->x + (p->largura / 2.0),
                                 py,
                                 16,
                                 3.6,
                                 cor_efeito);
    }
}

static void inicializar_partida(EstadoPartida *estado,
                                ModoJogo modo,
                                TipoPoder poder_j1,
                                TipoPoder poder_j2) {
    int i;
    double y_ini;

    estado->modo = modo;
    estado->poder_j1 = poder_j1;
    estado->poder_j2 = poder_j2;
    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->sequencia_j1 = 0;
    estado->sequencia_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->maior_vel_pct = 100;
    estado->flash_j1 = 0;
    estado->flash_j2 = 0;
    estado->banner_timer = 0;
    estado->banner_cor = COR_PART_AMARELA;
    estado->banner_texto[0] = '\0';

    y_ini = (JANELA_ALTURA / 2.0) - (RAQUETE_ALT / 2.0);
    tela_inicializar_raquete(&estado->j1,
                             RAQUETE_J1_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             COR_J1_NUCLEO,
                             COR_J1_BRILHO);
    tela_inicializar_raquete(&estado->j2,
                             RAQUETE_J2_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             COR_J2_NUCLEO,
                             COR_J2_BRILHO);

    estado->parede_j1.ativa = 0;
    estado->parede_j1.vida = 0;
    estado->parede_j1.flash = 0;
    estado->parede_j2.ativa = 0;
    estado->parede_j2.vida = 0;
    estado->parede_j2.flash = 0;

    inicializar_estrelas(estado->estrelas);
    for (i = 0; i < MAX_PARTICULAS; i++) {
        estado->particulas[i].vida = 0;
    }

    lancar_bola(&estado->bola, (rand() % 2 == 0) ? 1 : -1, 0, 0);
}

static void desenhar_parede(const Parede *parede, CorRGB cor_nucleo, CorRGB cor_brilho) {
    int px;
    int py;
    int pw;
    int ph;
    int meio;
    CorRGB nucleo_atual;
    CorRGB brilho_atual;

    if (!parede->ativa || parede->vida <= 0) {
        return;
    }

    px = (int)(parede->x + 0.5);
    py = (int)(parede->y + 0.5);
    pw = (int)(parede->largura + 0.5);
    ph = (int)(parede->altura + 0.5);

    if (parede->flash > 0) {
        nucleo_atual = COR_BORDA_BRANCA;
        brilho_atual = cor_nucleo;
    } else if (parede->vida == 1) {
        nucleo_atual = COR_PAREDE_TRINCADA;
        brilho_atual = CRIAR_COR(120, 65, 10);
    } else {
        nucleo_atual = cor_nucleo;
        brilho_atual = cor_brilho;
    }

    if (parede->vida >= 2) {
        tela_desenhar_bloco_brilho(px, py, pw, ph, nucleo_atual, brilho_atual, 3);
    } else {
        /* Desenha em dois blocos quando trincada (1 carga restante) */
        meio = (ph / 2) - 6;
        tela_desenhar_bloco_brilho(px, py, pw, meio, nucleo_atual, brilho_atual, 2);
        tela_desenhar_bloco_brilho(px, py + meio + 12, pw, meio, nucleo_atual, brilho_atual, 2);
    }
}

/*
 * Renderiza o cenario grafico completo da arena, placar, paredes, particulas e bola.
 */
static void desenhar_cena_partida(const EstadoPartida *estado) {
    int i;
    int limite_rastro;
    int tam_rastro;
    int vel_pct;
    int centro_x;
    char hud_rodape[104];
    char status_j1[64];
    char status_j2[64];
    Raquete r1_temp;
    Raquete r2_temp;
    CorRGB cor_bola_n;
    CorRGB cor_bola_b;
    int raio_bola;

    tela_limpar(COR_FUNDO_ESCURO);

    /* Estrelas de fundo */
    for (i = 0; i < MAX_ESTRELAS; i++) {
        tela_desenhar_retangulo_px(estado->estrelas[i].x,
                                   estado->estrelas[i].y,
                                   estado->estrelas[i].tam,
                                   estado->estrelas[i].tam,
                                   estado->estrelas[i].cor);
    }

    /* Faixas laterais verde (esquerda) e vermelha (direita) */
    tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
    tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

    /* Bordas superior e inferior brancas solidas */
    tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
    tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);

    /* Linha central tracejada */
    tela_desenhar_linha_tracejada_v(JANELA_LARGURA / 2,
                                    ARENA_TOP + 8,
                                    ARENA_BOTTOM - 8,
                                    4,
                                    24,
                                    18,
                                    COR_BORDA_BRANCA);

    /* Placar gigante minimalista */
    tela_desenhar_placar_gigante(estado->pontos_j1, estado->pontos_j2);

    /* Status de poder e sequencia de 2 pontos abaixo do placar */
    centro_x = JANELA_LARGURA / 2;
    if (estado->poder_j1 == PODER_NENHUM) {
        sprintf(status_j1, "J1: CLASSICO");
    } else if (estado->parede_j1.ativa) {
        sprintf(status_j1, "J1: PAREDE (%d/2)", estado->parede_j1.vida);
    } else {
        sprintf(status_j1,
                "J1: %s [%c .]",
                obter_nome_poder(estado->poder_j1),
                (estado->sequencia_j1 >= 1) ? 'o' : '.');
    }

    if (estado->poder_j2 == PODER_NENHUM) {
        sprintf(status_j2, "J2: CLASSICO");
    } else if (estado->parede_j2.ativa) {
        sprintf(status_j2, "J2: PAREDE (%d/2)", estado->parede_j2.vida);
    } else {
        sprintf(status_j2,
                "J2: %s [%c .]",
                obter_nome_poder(estado->poder_j2),
                (estado->sequencia_j2 >= 1) ? 'o' : '.');
    }

    tela_desenhar_texto_px(centro_x - 270, 96, 220, 20, status_j1, 13, FW_BOLD, COR_J1_NUCLEO, 1);
    tela_desenhar_texto_px(centro_x + 50, 96, 220, 20, status_j2, 13, FW_BOLD, COR_J2_NUCLEO, -1);

    /* Banner de ativacao de poder especial */
    if (estado->banner_timer > 0) {
        tela_desenhar_bloco_brilho(centro_x - 220,
                                   124,
                                   440,
                                   34,
                                   CRIAR_COR(16, 20, 30),
                                   estado->banner_cor,
                                   2);
        tela_desenhar_texto_px(centro_x - 220,
                               124,
                               440,
                               34,
                               estado->banner_texto,
                               17,
                               FW_BOLD,
                               estado->banner_cor,
                               0);
    }

    /* Paredes protetoras ativas */
    desenhar_parede(&estado->parede_j1, COR_J1_NUCLEO, COR_J1_BRILHO);
    desenhar_parede(&estado->parede_j2, COR_J2_NUCLEO, COR_J2_BRILHO);

    /* Particulas de impacto */
    desenhar_particulas(estado->particulas);

    /* Rastro luminoso da bola */
    limite_rastro = estado->bola.super_ativa ? RASTRO_MAX : 8;
    for (i = limite_rastro - 1; i >= 1; i--) {
        tam_rastro = (int)BOLA_TAM - (i / 2);
        if (tam_rastro < 3) {
            tam_rastro = 3;
        }
        tela_desenhar_retangulo_px((int)(estado->bola.rastro_x[i] + (BOLA_TAM - tam_rastro) / 2.0),
                                   (int)(estado->bola.rastro_y[i] + (BOLA_TAM - tam_rastro) / 2.0),
                                   tam_rastro,
                                   tam_rastro,
                                   estado->bola.super_ativa ? COR_SUPER_FOGO : COR_BOLA_BRILHO);
    }

    /* Bola (normal amarela ou Super Bola incendiaria) */
    if (estado->bola.super_ativa) {
        cor_bola_n = COR_SUPER_NUCLEO;
        cor_bola_b = (estado->bola.dono_super == 1) ? COR_SUPER_CIANO : COR_SUPER_FOGO;
        raio_bola = 6;
    } else {
        cor_bola_n = COR_BOLA_NUCLEO;
        cor_bola_b = COR_BOLA_BRILHO;
        raio_bola = 3;
    }

    tela_desenhar_bloco_brilho((int)(estado->bola.x + 0.5),
                               (int)(estado->bola.y + 0.5),
                               (int)BOLA_TAM,
                               (int)BOLA_TAM,
                               cor_bola_n,
                               cor_bola_b,
                               raio_bola);

    /* Raquetes com clarao branco breve no momento da rebatida */
    r1_temp = estado->j1;
    if (estado->flash_j1 > 0) {
        r1_temp.cor_nucleo = COR_BORDA_BRANCA;
        r1_temp.cor_brilho = COR_J1_NUCLEO;
    }
    tela_desenhar_raquete(&r1_temp);

    r2_temp = estado->j2;
    if (estado->flash_j2 > 0) {
        r2_temp.cor_nucleo = COR_BORDA_BRANCA;
        r2_temp.cor_brilho = COR_J2_NUCLEO;
    }
    tela_desenhar_raquete(&r2_temp);

    /* HUD discreto no rodape */
    vel_pct = (int)((estado->bola.velocidade / BOLA_VEL_INICIAL) * 100.0 + 0.5);
    sprintf(hud_rodape,
            "META: %d PTS   |   RALLY: %02d   |   VEL: %d%%   |   [P] PAUSAR   [ESC] MENU",
            META_PONTOS,
            estado->rally_atual,
            vel_pct);
    tela_desenhar_texto_px(0,
                           ARENA_BOTTOM - 26,
                           JANELA_LARGURA,
                           22,
                           hud_rodape,
                           13,
                           FW_NORMAL,
                           COR_TEXTO_SUAVE,
                           0);
}

static void aplicar_rebote_raquete(EstadoPartida *estado,
                                   const Raquete *raquete,
                                   int nova_dir_x) {
    double centro_raq;
    double centro_bola;
    double rel;
    double angulo;
    int vel_pct;
    int era_super;

    centro_raq = raquete->y + (raquete->altura / 2.0);
    centro_bola = estado->bola.y + (BOLA_TAM / 2.0);
    rel = (centro_bola - centro_raq) / (raquete->altura / 2.0);

    if (rel < -1.0) {
        rel = -1.0;
    } else if (rel > 1.0) {
        rel = 1.0;
    }

    era_super = estado->bola.super_ativa;
    if (era_super) {
        /* Quem defendeu a Super Bola neutraliza o disparo especial e mantem ritmo rapido */
        estado->bola.super_ativa = 0;
        estado->bola.velocidade = 11.4;
    } else if (estado->bola.velocidade < BOLA_VEL_MAX) {
        estado->bola.velocidade += BOLA_VEL_INCREMENTO;
        if (estado->bola.velocidade > BOLA_VEL_MAX) {
            estado->bola.velocidade = BOLA_VEL_MAX;
        }
    }

    angulo = rel * ANGULO_MAX_RAD;
    estado->bola.vx = (double)nova_dir_x * estado->bola.velocidade * cos(angulo);
    estado->bola.vy = estado->bola.velocidade * sin(angulo);

    estado->rally_atual++;
    if (estado->rally_atual > estado->maior_rally) {
        estado->maior_rally = estado->rally_atual;
    }

    vel_pct = (int)((estado->bola.velocidade / BOLA_VEL_INICIAL) * 100.0 + 0.5);
    if (vel_pct > estado->maior_vel_pct) {
        estado->maior_vel_pct = vel_pct;
    }

    disparar_anel_particulas(estado->particulas,
                             estado->bola.x + (BOLA_TAM / 2.0),
                             estado->bola.y + (BOLA_TAM / 2.0),
                             era_super ? 56 : 36,
                             era_super ? 5.8 : 4.8,
                             era_super ? COR_SUPER_CIANO : COR_PART_AMARELA);
}

static void atualizar_cpu(EstadoPartida *estado) {
    double centro_cpu;
    double alvo_y;
    double vel_cpu;
    double ativar_x;

    if (estado->modo == MODO_CPU_FACIL) {
        vel_cpu = 4.2;
        ativar_x = JANELA_LARGURA * 0.52;
    } else if (estado->modo == MODO_CPU_MEDIO) {
        vel_cpu = 5.6;
        ativar_x = JANELA_LARGURA * 0.35;
    } else {
        vel_cpu = 7.0;
        ativar_x = 0.0;
    }

    centro_cpu = estado->j2.y + (estado->j2.altura / 2.0);

    if (estado->bola.vx > 0.0 && estado->bola.x >= ativar_x) {
        alvo_y = estado->bola.y + (BOLA_TAM / 2.0);
        if (estado->modo == MODO_CPU_DIFICIL) {
            alvo_y += estado->bola.vy * 4.0;
        }
    } else {
        alvo_y = JANELA_ALTURA / 2.0;
    }

    if (alvo_y < centro_cpu - 6.0) {
        tela_mover_raquete(&estado->j2, -vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    } else if (alvo_y > centro_cpu + 6.0) {
        tela_mover_raquete(&estado->j2, vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    }
}

static void processar_colisao_parede(EstadoPartida *estado, Parede *parede, int nova_dir_x) {
    double centro_p;
    double centro_b;
    double rel;

    centro_p = parede->y + (parede->altura / 2.0);
    centro_b = estado->bola.y + (BOLA_TAM / 2.0);
    rel = (centro_b - centro_p) / (parede->altura / 2.0);
    if (rel < -0.85) {
        rel = -0.85;
    } else if (rel > 0.85) {
        rel = 0.85;
    }

    if (nova_dir_x > 0) {
        estado->bola.x = parede->x + parede->largura;
    } else {
        estado->bola.x = parede->x - BOLA_TAM;
    }

    estado->bola.vx = (double)nova_dir_x * fabs(estado->bola.vx);
    estado->bola.vy += rel * 1.8;
    parede->flash = 8;

    if (estado->bola.super_ativa) {
        /* A Super Bola rompe a parede inteira de uma vez */
        parede->vida = 0;
        estado->bola.super_ativa = 0;
        estado->bola.velocidade = 11.0;
        estado->bola.vx = (double)nova_dir_x * 10.2;
    } else {
        parede->vida--;
    }

    disparar_anel_particulas(estado->particulas,
                             estado->bola.x + (BOLA_TAM / 2.0),
                             estado->bola.y + (BOLA_TAM / 2.0),
                             46,
                             5.2,
                             COR_PART_CIANO);

    if (parede->vida <= 0) {
        parede->ativa = 0;
        disparar_anel_particulas(estado->particulas,
                                 parede->x + (parede->largura / 2.0),
                                 parede->y + (parede->altura / 2.0),
                                 54,
                                 6.0,
                                 COR_PAREDE_TRINCADA);
    }
}

static void atualizar_bola(EstadoPartida *estado) {
    int i;
    int colidiu_j1;
    int colidiu_j2;
    int colidiu_parede1;
    int colidiu_parede2;

    if (estado->flash_j1 > 0) {
        estado->flash_j1--;
    }
    if (estado->flash_j2 > 0) {
        estado->flash_j2--;
    }
    if (estado->parede_j1.flash > 0) {
        estado->parede_j1.flash--;
    }
    if (estado->parede_j2.flash > 0) {
        estado->parede_j2.flash--;
    }
    if (estado->banner_timer > 0) {
        estado->banner_timer--;
    }

    for (i = RASTRO_MAX - 1; i > 0; i--) {
        estado->bola.rastro_x[i] = estado->bola.rastro_x[i - 1];
        estado->bola.rastro_y[i] = estado->bola.rastro_y[i - 1];
    }
    estado->bola.rastro_x[0] = estado->bola.x;
    estado->bola.rastro_y[0] = estado->bola.y;

    /* Faiscas continuas enquanto a Super Bola estiver voando */
    if (estado->bola.super_ativa && (rand() % 2 == 0)) {
        disparar_anel_particulas(estado->particulas,
                                 estado->bola.x + (BOLA_TAM / 2.0),
                                 estado->bola.y + (BOLA_TAM / 2.0),
                                 2,
                                 2.2,
                                 COR_SUPER_FOGO);
    }

    estado->bola.x += estado->bola.vx;
    estado->bola.y += estado->bola.vy;

    /* Quique nas bordas superior e inferior */
    if (estado->bola.y <= (double)ARENA_TOP) {
        estado->bola.y = (double)ARENA_TOP;
        estado->bola.vy = fabs(estado->bola.vy);
        disparar_anel_particulas(estado->particulas,
                                 estado->bola.x + (BOLA_TAM / 2.0),
                                 (double)ARENA_TOP + 4.0,
                                 20,
                                 3.5,
                                 COR_PART_AMARELA);
    } else if (estado->bola.y + BOLA_TAM >= (double)ARENA_BOTTOM) {
        estado->bola.y = (double)ARENA_BOTTOM - BOLA_TAM;
        estado->bola.vy = -fabs(estado->bola.vy);
        disparar_anel_particulas(estado->particulas,
                                 estado->bola.x + (BOLA_TAM / 2.0),
                                 (double)ARENA_BOTTOM - 4.0,
                                 20,
                                 3.5,
                                 COR_PART_AMARELA);
    }

    /* Colisao com Parede Protetora do J1 */
    colidiu_parede1 = (estado->parede_j1.ativa &&
                       estado->bola.vx < 0.0 &&
                       estado->bola.x <= estado->parede_j1.x + estado->parede_j1.largura &&
                       estado->bola.x + BOLA_TAM >= estado->parede_j1.x &&
                       estado->bola.y + BOLA_TAM >= estado->parede_j1.y &&
                       estado->bola.y <= estado->parede_j1.y + estado->parede_j1.altura);
    if (colidiu_parede1) {
        processar_colisao_parede(estado, &estado->parede_j1, 1);
        return;
    }

    /* Colisao com Parede Protetora do J2 */
    colidiu_parede2 = (estado->parede_j2.ativa &&
                       estado->bola.vx > 0.0 &&
                       estado->bola.x + BOLA_TAM >= estado->parede_j2.x &&
                       estado->bola.x <= estado->parede_j2.x + estado->parede_j2.largura &&
                       estado->bola.y + BOLA_TAM >= estado->parede_j2.y &&
                       estado->bola.y <= estado->parede_j2.y + estado->parede_j2.altura);
    if (colidiu_parede2) {
        processar_colisao_parede(estado, &estado->parede_j2, -1);
        return;
    }

    /* Colisao AABB com Raquete 1 (esquerda) */
    colidiu_j1 = (estado->bola.vx < 0.0 &&
                  estado->bola.x <= estado->j1.x + estado->j1.largura &&
                  estado->bola.x + BOLA_TAM >= estado->j1.x &&
                  estado->bola.y + BOLA_TAM >= estado->j1.y &&
                  estado->bola.y <= estado->j1.y + estado->j1.altura);
    if (colidiu_j1) {
        estado->bola.x = estado->j1.x + estado->j1.largura;
        estado->flash_j1 = 5;
        aplicar_rebote_raquete(estado, &estado->j1, 1);
        return;
    }

    /* Colisao AABB com Raquete 2 (direita) */
    colidiu_j2 = (estado->bola.vx > 0.0 &&
                  estado->bola.x + BOLA_TAM >= estado->j2.x &&
                  estado->bola.x <= estado->j2.x + estado->j2.largura &&
                  estado->bola.y + BOLA_TAM >= estado->j2.y &&
                  estado->bola.y <= estado->j2.y + estado->j2.altura);
    if (colidiu_j2) {
        estado->bola.x = estado->j2.x - BOLA_TAM;
        estado->flash_j2 = 5;
        aplicar_rebote_raquete(estado, &estado->j2, -1);
        return;
    }

    /* Gol na esquerda (Ponto J2) */
    if (estado->bola.x <= (double)ARENA_LEFT) {
        estado->pontos_j2++;
        estado->sequencia_j2++;
        estado->sequencia_j1 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_LEFT + 12.0,
                                 estado->bola.y + (BOLA_TAM / 2.0),
                                 64,
                                 6.2,
                                 COR_J2_NUCLEO);

        if (estado->pontos_j2 < META_PONTOS) {
            if (estado->sequencia_j2 >= 2 && estado->poder_j2 != PODER_NENHUM) {
                estado->sequencia_j2 = 0;
                if (estado->poder_j2 == PODER_SUPER_BOLA) {
                    definir_banner(estado, "SUPER BOLA DO JOGADOR 2!", COR_SUPER_FOGO);
                    disparar_anel_particulas(estado->particulas,
                                             JANELA_LARGURA / 2.0,
                                             JANELA_ALTURA / 2.0,
                                             70,
                                             6.5,
                                             COR_SUPER_FOGO);
                    lancar_bola(&estado->bola, -1, 1, 2);
                } else {
                    definir_banner(estado, "PAREDE PROTETORA DO JOGADOR 2!", COR_J2_NUCLEO);
                    ativar_parede_jogador(estado, 2);
                    lancar_bola(&estado->bola, -1, 0, 0);
                }
            } else {
                lancar_bola(&estado->bola, -1, 0, 0);
            }
        }
        return;
    }

    /* Gol na direita (Ponto J1) */
    if (estado->bola.x + BOLA_TAM >= (double)ARENA_RIGHT) {
        estado->pontos_j1++;
        estado->sequencia_j1++;
        estado->sequencia_j2 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_RIGHT - 12.0,
                                 estado->bola.y + (BOLA_TAM / 2.0),
                                 64,
                                 6.2,
                                 COR_J1_NUCLEO);

        if (estado->pontos_j1 < META_PONTOS) {
            if (estado->sequencia_j1 >= 2 && estado->poder_j1 != PODER_NENHUM) {
                estado->sequencia_j1 = 0;
                if (estado->poder_j1 == PODER_SUPER_BOLA) {
                    definir_banner(estado, "SUPER BOLA DO JOGADOR 1!", COR_SUPER_CIANO);
                    disparar_anel_particulas(estado->particulas,
                                             JANELA_LARGURA / 2.0,
                                             JANELA_ALTURA / 2.0,
                                             70,
                                             6.5,
                                             COR_SUPER_CIANO);
                    lancar_bola(&estado->bola, 1, 1, 1);
                } else {
                    definir_banner(estado, "PAREDE PROTETORA DO JOGADOR 1!", COR_J1_NUCLEO);
                    ativar_parede_jogador(estado, 1);
                    lancar_bola(&estado->bola, 1, 0, 0);
                }
            } else {
                lancar_bola(&estado->bola, 1, 0, 0);
            }
        }
    }
}

static int exibir_pausa(Tela *tela, const EstadoPartida *estado) {
    int tecla;

    while (tela_processar_eventos(tela)) {
        desenhar_cena_partida(estado);
        tela_desenhar_bloco_brilho(280, 185, 400, 170, CRIAR_COR(16, 18, 26), COR_BORDA_BRANCA, 2);
        tela_desenhar_texto_px(280, 202, 400, 36, "JOGO PAUSADO", 28, FW_BOLD, COR_PART_AMARELA, 0);
        tela_desenhar_texto_px(280, 250, 400, 28, "[P / Espaco] Continuar", 18, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(280, 285, 400, 28, "[R] Reiniciar   |   [ESC / Q] Menu", 16, FW_NORMAL, COR_TEXTO_SUAVE, 0);
        tela_renderizar();

        tecla = tela_capturar_tecla();
        if (tecla == 'P' || tecla == TECLA_ESPACO) {
            return 0;
        }
        if (tecla == 'R') {
            return 1;
        }
        if (tecla == 'Q' || tecla == TECLA_ESC) {
            return 2;
        }

        tela_aguardar_ms(16);
    }

    return 2;
}

static AcaoPosPartida exibir_fim_partida(Tela *tela, const EstadoPartida *estado) {
    int selecionado;
    int tecla;
    int i;
    const char *opcoes[3] = {
        "Jogar Novamente",
        "Voltar ao Menu Principal",
        "Sair do Jogo"
    };
    char titulo[64];
    char resumo[96];
    char linha[64];
    CorRGB cor_item;

    if (estado->pontos_j1 >= META_PONTOS) {
        sprintf(titulo, "VITORIA DO JOGADOR 1!");
    } else {
        sprintf(titulo, "VITORIA DE %s!", obter_nome_j2(estado->modo));
    }

    sprintf(resumo,
            "Placar: %d x %d   |   Maior Rally: %d   |   Vel. Max: %d%%",
            estado->pontos_j1,
            estado->pontos_j2,
            estado->maior_rally,
            estado->maior_vel_pct);

    selecionado = 0;

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 75, JANELA_LARGURA, 50, titulo, 38, FW_BOLD, COR_DESTAQUE_MENU, 0);
        tela_desenhar_texto_px(0, 140, JANELA_LARGURA, 32, resumo, 19, FW_NORMAL, COR_BORDA_BRANCA, 0);

        for (i = 0; i < 3; i++) {
            if (i == selecionado) {
                sprintf(linha, ">>  %s  <<", opcoes[i]);
                cor_item = COR_PART_AMARELA;
            } else {
                sprintf(linha, "%s", opcoes[i]);
                cor_item = COR_TEXTO_SUAVE;
            }
            tela_desenhar_texto_px(0, 230 + (i * 48), JANELA_LARGURA, 36, linha, 24, FW_BOLD, cor_item, 0);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 40,
                               JANELA_LARGURA,
                               24,
                               "[Setas / W / S] Selecionar    [Enter] Confirmar    [ESC] Sair",
                               15,
                               FW_NORMAL,
                               COR_TEXTO_SUAVE,
                               0);

        tela_renderizar();

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_CIMA || tecla == 'W') {
            selecionado = (selecionado + 2) % 3;
        } else if (tecla == TECLA_BAIXO || tecla == 'S') {
            selecionado = (selecionado + 1) % 3;
        } else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO) {
            if (selecionado == 0) {
                return ACAO_REINICIAR;
            }
            if (selecionado == 1) {
                return ACAO_MENU;
            }
            return ACAO_SAIR;
        } else if (tecla == TECLA_ESC || tecla == 'Q') {
            return ACAO_SAIR;
        }

        tela_aguardar_ms(16);
    }

    return ACAO_SAIR;
}

static AcaoPosPartida executar_partida(Tela *tela,
                                       ModoJogo modo,
                                       TipoPoder poder_j1,
                                       TipoPoder poder_j2) {
    EstadoPartida estado;
    int tecla;
    int acao_pausa;
    unsigned long inicio_frame;
    unsigned long duracao;

    inicializar_partida(&estado, modo, poder_j1, poder_j2);

    while (tela_processar_eventos(tela)) {
        inicio_frame = tela_tempo_ms();

        while ((tecla = tela_capturar_tecla()) != TECLA_NENHUMA) {
            if (tecla == 'P') {
                acao_pausa = exibir_pausa(tela, &estado);
                if (acao_pausa == 1) {
                    inicializar_partida(&estado, modo, poder_j1, poder_j2);
                } else if (acao_pausa == 2) {
                    return ACAO_MENU;
                }
            } else if (tecla == TECLA_ESC || tecla == 'Q') {
                return ACAO_MENU;
            }
        }

        /* Movimentacao continua simultanea */
        if (tela_tecla_pressionada('W')) {
            tela_mover_raquete(&estado.j1, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
        }
        if (tela_tecla_pressionada('S')) {
            tela_mover_raquete(&estado.j1, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
        }

        if (estado.modo == MODO_2_JOGADORES) {
            if (tela_tecla_pressionada(TECLA_CIMA)) {
                tela_mover_raquete(&estado.j2, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada(TECLA_BAIXO)) {
                tela_mover_raquete(&estado.j2, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
        } else {
            if (tela_tecla_pressionada(TECLA_CIMA)) {
                tela_mover_raquete(&estado.j1, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada(TECLA_BAIXO)) {
                tela_mover_raquete(&estado.j1, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            atualizar_cpu(&estado);
        }

        atualizar_bola(&estado);
        atualizar_particulas(estado.particulas);

        if (estado.pontos_j1 >= META_PONTOS || estado.pontos_j2 >= META_PONTOS) {
            return exibir_fim_partida(tela, &estado);
        }

        desenhar_cena_partida(&estado);
        tela_renderizar();

        duracao = tela_tempo_ms() - inicio_frame;
        if (duracao < FRAME_ALVO_MS) {
            tela_aguardar_ms((int)(FRAME_ALVO_MS - duracao));
        }
    }

    return ACAO_SAIR;
}

/*
 * Tela pre-partida para escolher o poder especial de cada jogador (1P e 2P).
 * Retorna 1 se confirmou a partida, ou 0 se pressionou ESC para voltar ao menu.
 */
static int exibir_selecao_poderes(Tela *tela,
                                  ModoJogo modo,
                                  TipoPoder *poder_j1,
                                  TipoPoder *poder_j2) {
    int tecla;
    int p1;
    int p2;
    char titulo_j2[40];
    char selecao_j1[48];
    char selecao_j2[48];
    const char *desc_l1_p1;
    const char *desc_l2_p1;
    const char *desc_l1_p2;
    const char *desc_l2_p2;

    p1 = (int)(*poder_j1);
    p2 = (int)(*poder_j2);

    if (modo == MODO_2_JOGADORES) {
        sprintf(titulo_j2, "JOGADOR 2");
    } else {
        sprintf(titulo_j2, "%s", obter_nome_j2(modo));
    }

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 36, JANELA_LARGURA, 44, "SELECAO DE PODERES ESPECIAIS", 32, FW_BOLD, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(0,
                               82,
                               JANELA_LARGURA,
                               24,
                               "Ativa automaticamente ao fazer 2 pontos seguidos na partida",
                               16,
                               FW_NORMAL,
                               COR_PART_AMARELA,
                               0);

        /* Cartao Esquerdo - Jogador 1 */
        tela_desenhar_bloco_brilho(76, 130, 380, 295, COR_CARTAO_FUNDO, COR_J1_BRILHO, 3);
        tela_desenhar_texto_px(76, 146, 380, 34, "JOGADOR 1", 24, FW_BOLD, COR_J1_NUCLEO, 0);

        sprintf(selecao_j1, "<  %s  >", obter_nome_poder((TipoPoder)p1));
        tela_desenhar_texto_px(76, 206, 380, 38, selecao_j1, 22, FW_BOLD, COR_PART_AMARELA, 0);

        if (p1 == PODER_SUPER_BOLA) {
            desc_l1_p1 = "Dispara uma bola incendiaria ultra";
            desc_l2_p1 = "veloz capaz de romper paredes!";
        } else if (p1 == PODER_PAREDE) {
            desc_l1_p1 = "Cria uma barreira de energia que";
            desc_l2_p1 = "protege o gol contra ate 2 chutes!";
        } else {
            desc_l1_p1 = "Partida tradicional equilibrada";
            desc_l2_p1 = "sem habilidades especiais.";
        }
        tela_desenhar_texto_px(76, 272, 380, 26, desc_l1_p1, 16, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(76, 298, 380, 26, desc_l2_p1, 16, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(76, 376, 380, 26, "Teclas [W] ou [S] para trocar", 15, FW_BOLD, COR_J1_NUCLEO, 0);

        /* Cartao Direito - Jogador 2 / CPU */
        tela_desenhar_bloco_brilho(504, 130, 380, 295, COR_CARTAO_FUNDO, COR_J2_BRILHO, 3);
        tela_desenhar_texto_px(504, 146, 380, 34, titulo_j2, 24, FW_BOLD, COR_J2_NUCLEO, 0);

        sprintf(selecao_j2, "<  %s  >", obter_nome_poder((TipoPoder)p2));
        tela_desenhar_texto_px(504, 206, 380, 38, selecao_j2, 22, FW_BOLD, COR_PART_AMARELA, 0);

        if (p2 == PODER_SUPER_BOLA) {
            desc_l1_p2 = "Dispara uma bola incendiaria ultra";
            desc_l2_p2 = "veloz capaz de romper paredes!";
        } else if (p2 == PODER_PAREDE) {
            desc_l1_p2 = "Cria uma barreira de energia que";
            desc_l2_p2 = "protege o gol contra ate 2 chutes!";
        } else {
            desc_l1_p2 = "Partida tradicional equilibrada";
            desc_l2_p2 = "sem habilidades especiais.";
        }
        tela_desenhar_texto_px(504, 272, 380, 26, desc_l1_p2, 16, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(504, 298, 380, 26, desc_l2_p2, 16, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(504, 376, 380, 26, "Setas [Cima] ou [Baixo] para trocar", 15, FW_BOLD, COR_J2_NUCLEO, 0);

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 42,
                               JANELA_LARGURA,
                               26,
                               "[ENTER] Iniciar Partida      |      [ESC] Voltar ao Menu",
                               17,
                               FW_BOLD,
                               COR_DESTAQUE_MENU,
                               0);

        tela_renderizar();

        tecla = tela_capturar_tecla();
        if (tecla == 'W') {
            p1 = (p1 + 2) % 3;
        } else if (tecla == 'S') {
            p1 = (p1 + 1) % 3;
        } else if (tecla == TECLA_CIMA) {
            p2 = (p2 + 2) % 3;
        } else if (tecla == TECLA_BAIXO) {
            p2 = (p2 + 1) % 3;
        } else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO) {
            *poder_j1 = (TipoPoder)p1;
            *poder_j2 = (TipoPoder)p2;
            return 1;
        } else if (tecla == TECLA_ESC || tecla == 'Q') {
            return 0;
        }

        tela_aguardar_ms(16);
    }

    return 0;
}

static void exibir_instrucoes(Tela *tela) {
    int tecla;

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 44, JANELA_LARGURA, 44, "CONTROLES E PODERES", 34, FW_BOLD, COR_DESTAQUE_MENU, 0);

        tela_desenhar_texto_px(130, 120, 720, 28, "Jogador 1 (Esquerda): Teclas W e S (ou Setas no modo 1P)", 18, FW_NORMAL, COR_J1_NUCLEO, -1);
        tela_desenhar_texto_px(130, 154, 720, 28, "Jogador 2 (Direita): Setas Cima e Baixo (no modo 2P)", 18, FW_NORMAL, COR_J2_NUCLEO, -1);
        tela_desenhar_texto_px(130, 188, 720, 28, "Pausar Partida: Tecla P   |   Voltar ao Menu: ESC ou Q", 18, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(130, 238, 720, 28, "- Vence quem atingir 7 pontos primeiro.", 17, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(130, 270, 720, 28, "- Super Bola (2 pts seguidos): disparo ultra veloz que rompe paredes.", 17, FW_NORMAL, COR_PART_AMARELA, -1);
        tela_desenhar_texto_px(130, 302, 720, 28, "- Parede Protetora (2 pts seguidos): escudo que bloqueia ate 2 chutes.", 17, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(130, 334, 720, 28, "- Motor grafico Win32 GDI a 60 FPS com sistema de particulas.", 17, FW_NORMAL, COR_TEXTO_SUAVE, -1);

        tela_desenhar_texto_px(0, 405, JANELA_LARGURA, 28, "Equipe: Samuel Moreira Alencar, Luidi e Savio", 17, FW_BOLD, COR_PART_AMARELA, 0);
        tela_desenhar_texto_px(0, 465, JANELA_LARGURA, 28, "Pressione ENTER ou ESC para voltar", 16, FW_NORMAL, COR_BORDA_BRANCA, 0);

        tela_renderizar();

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO || tecla == TECLA_ESC || tecla == 'Q') {
            return;
        }

        tela_aguardar_ms(16);
    }
}

int main(void) {
    Tela tela;
    int selecionado;
    int tecla;
    int i;
    AcaoPosPartida acao;
    ModoJogo modo;
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    Estrela estrelas_menu[MAX_ESTRELAS];
    char linha[64];
    CorRGB cor_item;
    const char *opcoes[6] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "Instrucoes e Controles",
        "Sair"
    };

    srand((unsigned int)time(NULL));
    if (!tela_inicializar(&tela, "PONG NEON - Engine Grafica 2D (ANSI C)")) {
        return 1;
    }

    inicializar_estrelas(estrelas_menu);
    selecionado = 0;
    poder_j1 = PODER_SUPER_BOLA;
    poder_j2 = PODER_PAREDE;

    while (tela_processar_eventos(&tela)) {
        tela_limpar(COR_FUNDO_ESCURO);

        for (i = 0; i < MAX_ESTRELAS; i++) {
            tela_desenhar_retangulo_px(estrelas_menu[i].x,
                                       estrelas_menu[i].y,
                                       estrelas_menu[i].tam,
                                       estrelas_menu[i].tam,
                                       estrelas_menu[i].cor);
        }

        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 46, JANELA_LARGURA, 58, "P O N G", 52, FW_BOLD, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(0, 108, JANELA_LARGURA, 28, "ARCADE NEON EDITION  |  ANSI C + WIN32 GDI", 15, FW_NORMAL, COR_DESTAQUE_MENU, 0);

        for (i = 0; i < 6; i++) {
            if (i == selecionado) {
                sprintf(linha, ">>  %s  <<", opcoes[i]);
                cor_item = COR_PART_AMARELA;
            } else {
                sprintf(linha, "%s", opcoes[i]);
                cor_item = COR_TEXTO_SUAVE;
            }
            tela_desenhar_texto_px(0, 172 + (i * 44), JANELA_LARGURA, 34, linha, 21, FW_BOLD, cor_item, 0);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 38,
                               JANELA_LARGURA,
                               24,
                               "[Setas / W / S] Navegar    [Enter] Confirmar    [ESC] Sair",
                               15,
                               FW_NORMAL,
                               COR_TEXTO_SUAVE,
                               0);

        tela_renderizar();

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_CIMA || tecla == 'W') {
            selecionado = (selecionado + 5) % 6;
        } else if (tecla == TECLA_BAIXO || tecla == 'S') {
            selecionado = (selecionado + 1) % 6;
        } else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO) {
            if (selecionado == 5) {
                break;
            }
            if (selecionado == 4) {
                exibir_instrucoes(&tela);
                continue;
            }

            if (selecionado == 0) {
                modo = MODO_CPU_FACIL;
            } else if (selecionado == 1) {
                modo = MODO_CPU_MEDIO;
            } else if (selecionado == 2) {
                modo = MODO_CPU_DIFICIL;
            } else {
                modo = MODO_2_JOGADORES;
            }

            if (!exibir_selecao_poderes(&tela, modo, &poder_j1, &poder_j2)) {
                continue;
            }

            do {
                acao = executar_partida(&tela, modo, poder_j1, poder_j2);
            } while (acao == ACAO_REINICIAR);

            if (acao == ACAO_SAIR) {
                break;
            }
        } else if (tecla == TECLA_ESC || tecla == 'Q') {
            break;
        }

        tela_aguardar_ms(16);
    }

    tela_encerrar();
    return 0;
}