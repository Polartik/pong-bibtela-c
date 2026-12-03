/*
 * main.c - Jogo Pong Grafico Neon em Win32 GDI (ANSI C)
 *          Com selecao de cores, ativacao manual e 11 poderes especiais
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

/* Parametros das raquetes, paredes e bolas */
#define RAQUETE_LARG 12.0
#define RAQUETE_ALT 86.0
#define RAQUETE_ALT_ENCOLHIDA 44.0
#define RAQUETE_VEL 7.2
#define RAQUETE_J1_X 42.0
#define RAQUETE_J2_X (JANELA_LARGURA - 42.0 - RAQUETE_LARG)

#define PAREDE_LARG 14.0
#define PAREDE_ALT 184.0
#define PAREDE_J1_X 106.0
#define PAREDE_J2_X (JANELA_LARGURA - 106.0 - PAREDE_LARG)

#define ESCUDO_LARG 6.0
#define ESCUDO_J1_X (ARENA_LEFT + 4.0)
#define ESCUDO_J2_X (ARENA_RIGHT - 4.0 - ESCUDO_LARG)

#define PORTAL_LARG 14.0
#define PORTAL_ALT 68.0

#define BOLA_TAM 12.0
#define BOLA_VEL_INICIAL 7.0
#define BOLA_VEL_INCREMENTO 0.55
#define BOLA_VEL_MAX 14.5
#define BOLA_VEL_SUPER 16.4
#define ANGULO_MAX_RAD 0.85

#define META_PONTOS 7
#define FRAME_ALVO_MS 16
#define MAX_ESTRELAS 75
#define MAX_PARTICULAS 240
#define MAX_BOLAS 2
#define RASTRO_MAX 12
#define NUM_CORES_CUSTOM 6
#define NUM_PODERES 12

/* Paleta base do cenario */
#define COR_FUNDO_ESCURO CRIAR_COR(8, 8, 12)
#define COR_BORDA_BRANCA CRIAR_COR(245, 245, 240)
#define COR_FAIXA_ESQ CRIAR_COR(26, 108, 72)
#define COR_FAIXA_DIR CRIAR_COR(128, 22, 48)
#define COR_SUPER_NUCLEO CRIAR_COR(255, 255, 255)
#define COR_SUPER_FOGO CRIAR_COR(255, 95, 20)
#define COR_SUPER_CIANO CRIAR_COR(40, 235, 255)
#define COR_PAREDE_TRINCADA CRIAR_COR(255, 165, 35)
#define COR_PORTAL_A_NUCLEO CRIAR_COR(70, 240, 255)
#define COR_PORTAL_A_BRILHO CRIAR_COR(18, 95, 130)
#define COR_PORTAL_B_NUCLEO CRIAR_COR(215, 95, 255)
#define COR_PORTAL_B_BRILHO CRIAR_COR(95, 25, 135)
#define COR_PART_AMARELA CRIAR_COR(255, 232, 55)
#define COR_PART_ROSA CRIAR_COR(255, 48, 118)
#define COR_PART_CIANO CRIAR_COR(55, 235, 255)
#define COR_PART_ROXA CRIAR_COR(200, 90, 255)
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
    PODER_PAREDE = 2,
    PODER_BOLA_DUPLA = 3,
    PODER_RAIO = 4,
    PODER_ESCUDO = 5,
    PODER_TEMPO_LENTO = 6,
    PODER_PORTAL = 7,
    PODER_ENCOLHER = 8,
    PODER_IMA = 9,
    PODER_BOLA_FLAMEJANTE = 10,
    PODER_INVISIBILIDADE = 11
} TipoPoder;

typedef enum {
    ACAO_MENU = 0,
    ACAO_REINICIAR = 1,
    ACAO_SAIR = 2
} AcaoPosPartida;

typedef struct {
    const char *nome;
    CorRGB nucleo;
    CorRGB brilho;
} OpcaoCor;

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
    int ativa;
    double x;
    double y;
    double vx;
    double vy;
    double velocidade;
    int super_ativa;
    int dono_super;
    int flamejante_dono;
    int timer_invisivel;
    int cooldown_portal;
    double rastro_x[RASTRO_MAX];
    double rastro_y[RASTRO_MAX];
} Bola;

typedef struct {
    int timer;
    double x1;
    double y1;
    double x2;
    double y2;
    CorRGB cor_brilho;
} RaioVisual;

typedef struct {
    ModoJogo modo;
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    int idx_cor_j1;
    int idx_cor_j2;
    int idx_cor_bola;
    Raquete j1;
    Raquete j2;
    Parede parede_j1;
    Parede parede_j2;
    int escudo_ativo_j1;
    int escudo_ativo_j2;
    int escudo_usado_j1;
    int escudo_usado_j2;
    int timer_tempo_lento;
    int portal_timer;
    double portal_a_x;
    double portal_a_y;
    double portal_b_x;
    double portal_b_y;
    int timer_encolher_j1;
    int timer_encolher_j2;
    int timer_ima_j1;
    int timer_ima_j2;
    Bola bolas[MAX_BOLAS];
    RaioVisual raio_fx;
    Estrela estrelas[MAX_ESTRELAS];
    Particula particulas[MAX_PARTICULAS];
    int pontos_j1;
    int pontos_j2;
    int sequencia_j1;
    int sequencia_j2;
    int poder_pronto_j1;
    int poder_pronto_j2;
    int rally_atual;
    int maior_rally;
    int maior_vel_pct;
    int flash_j1;
    int flash_j2;
    int banner_timer;
    CorRGB banner_cor;
    char banner_texto[64];
} EstadoPartida;

static const OpcaoCor PALETA_CORES[NUM_CORES_CUSTOM] = {
    { "VERDE NEON",   CRIAR_COR(75, 255, 168),  CRIAR_COR(22, 115, 72) },
    { "ROSA NEON",    CRIAR_COR(255, 24, 82),   CRIAR_COR(125, 18, 45) },
    { "AMARELO",      CRIAR_COR(255, 238, 28),  CRIAR_COR(120, 105, 12) },
    { "CIANO",        CRIAR_COR(40, 235, 255),  CRIAR_COR(18, 95, 120) },
    { "ROXO PLASMA",  CRIAR_COR(195, 85, 255),  CRIAR_COR(85, 28, 125) },
    { "BRANCO PURO",  CRIAR_COR(245, 245, 240), CRIAR_COR(95, 100, 110) }
};

static unsigned char g_pulso_anterior[256];

static int capturar_pulso_vk(int vk) {
    int atual;

    if (vk < 0 || vk >= 256) {
        return 0;
    }

    atual = tela_tecla_pressionada(vk);
    if (atual && !g_pulso_anterior[vk]) {
        g_pulso_anterior[vk] = 1;
        return 1;
    }
    g_pulso_anterior[vk] = (unsigned char)atual;
    return 0;
}

static void limpar_pulsos_teclado(void) {
    int i;
    for (i = 0; i < 256; i++) {
        g_pulso_anterior[i] = (unsigned char)tela_tecla_pressionada(i);
    }
}

static const char *obter_nome_poder(TipoPoder poder) {
    if (poder == PODER_SUPER_BOLA) {
        return "SUPER BOLA";
    }
    if (poder == PODER_PAREDE) {
        return "PAREDE PROTETORA";
    }
    if (poder == PODER_BOLA_DUPLA) {
        return "BOLA DUPLA";
    }
    if (poder == PODER_RAIO) {
        return "RAIO DESVIADOR";
    }
    if (poder == PODER_ESCUDO) {
        return "ESCUDO DE GOL";
    }
    if (poder == PODER_TEMPO_LENTO) {
        return "TEMPO LENTO";
    }
    if (poder == PODER_PORTAL) {
        return "PORTAL ESPACIAL";
    }
    if (poder == PODER_ENCOLHER) {
        return "ENCOLHER RIVAL";
    }
    if (poder == PODER_IMA) {
        return "IMA MAGNETICO";
    }
    if (poder == PODER_BOLA_FLAMEJANTE) {
        return "BOLA FLAMEJANTE";
    }
    if (poder == PODER_INVISIBILIDADE) {
        return "INVISIBILIDADE";
    }
    return "SEM PODER";
}

static void obter_descricao_poder(TipoPoder poder, const char **l1, const char **l2) {
    if (poder == PODER_SUPER_BOLA) {
        *l1 = "Dispara uma bola ultra veloz capaz";
        *l2 = "de romper paredes em um impacto.";
    } else if (poder == PODER_PAREDE) {
        *l1 = "Cria uma barreira de energia que";
        *l2 = "bloqueia ate 2 chutes no seu campo.";
    } else if (poder == PODER_BOLA_DUPLA) {
        *l1 = "Lanca uma segunda bola simultanea";
        *l2 = "em direcao ao gol adversario.";
    } else if (poder == PODER_RAIO) {
        *l1 = "Dispara um raio que desvia a bola";
        *l2 = "para longe da raquete inimiga.";
    } else if (poder == PODER_ESCUDO) {
        *l1 = "Protege a linha do gol contra 1 gol.";
        *l2 = "Uso unico por partida (1x).";
    } else if (poder == PODER_TEMPO_LENTO) {
        *l1 = "Diminui temporariamente a velocidade";
        *l2 = "da bola por 4,5 segundos.";
    } else if (poder == PODER_PORTAL) {
        *l1 = "Abre 2 portais na arena: a bola entra";
        *l2 = "em um e sai pelo outro ponto.";
    } else if (poder == PODER_ENCOLHER) {
        *l1 = "Reduz pela metade o tamanho da";
        *l2 = "raquete adversaria por 6 segundos.";
    } else if (poder == PODER_IMA) {
        *l1 = "Atrai levemente a bola na direcao";
        *l2 = "da sua raquete por 5,5 segundos.";
    } else if (poder == PODER_BOLA_FLAMEJANTE) {
        *l1 = "A bola atravessa a raquete inimiga";
        *l2 = "uma vez, sem permitir defesa.";
    } else if (poder == PODER_INVISIBILIDADE) {
        *l1 = "A bola desaparece por um instante";
        *l2 = "e reaparece logo em seguida.";
    } else {
        *l1 = "Partida tradicional equilibrada";
        *l2 = "sem habilidades especiais.";
    }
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

static void desenhar_raio_visual(const RaioVisual *raio) {
    int seg;
    int passo;
    int num_seg;
    int passos_seg;
    double ax;
    double ay;
    double bx;
    double by;
    double t1;
    double t2;
    double px;
    double py;
    double perp_x;
    double perp_y;
    double dx;
    double dy;
    double dist;
    double jitter_a;
    double jitter_b;
    double f;

    if (raio->timer <= 0) {
        return;
    }

    dx = raio->x2 - raio->x1;
    dy = raio->y2 - raio->y1;
    dist = sqrt((dx * dx) + (dy * dy));
    if (dist < 1.0) {
        dist = 1.0;
    }

    perp_x = -dy / dist;
    perp_y = dx / dist;

    num_seg = 10;
    passos_seg = 12;
    jitter_a = 0.0;

    for (seg = 0; seg < num_seg; seg++) {
        t1 = (double)seg / (double)num_seg;
        t2 = (double)(seg + 1) / (double)num_seg;

        if (seg == num_seg - 1) {
            jitter_b = 0.0;
        } else {
            jitter_b = (double)((rand() % 32) - 16);
        }

        ax = raio->x1 + (dx * t1) + (perp_x * jitter_a);
        ay = raio->y1 + (dy * t1) + (perp_y * jitter_a);
        bx = raio->x1 + (dx * t2) + (perp_x * jitter_b);
        by = raio->y1 + (dy * t2) + (perp_y * jitter_b);

        for (passo = 0; passo < passos_seg; passo++) {
            f = (double)passo / (double)passos_seg;
            px = ax + ((bx - ax) * f);
            py = ay + ((by - ay) * f);

            tela_desenhar_retangulo_px((int)(px - 3.0), (int)(py - 3.0), 7, 7, raio->cor_brilho);
            tela_desenhar_retangulo_px((int)(px - 1.0), (int)(py - 1.0), 3, 3, COR_BORDA_BRANCA);
        }

        jitter_a = jitter_b;
    }
}

static void definir_banner(EstadoPartida *estado, const char *texto, CorRGB cor) {
    sprintf(estado->banner_texto, "%s", texto);
    estado->banner_cor = cor;
    estado->banner_timer = 115;
}

static void lancar_bola_no_slot(Bola *bola, int direcao_x) {
    double angulo;
    int sinal_y;
    int i;

    bola->ativa = 1;
    bola->x = (JANELA_LARGURA / 2.0) - (BOLA_TAM / 2.0);
    bola->y = (JANELA_ALTURA / 2.0) - (BOLA_TAM / 2.0);
    bola->super_ativa = 0;
    bola->dono_super = 0;
    bola->flamejante_dono = 0;
    bola->timer_invisivel = 0;
    bola->cooldown_portal = 0;
    bola->velocidade = BOLA_VEL_INICIAL;

    angulo = ((double)(12 + (rand() % 18))) * 3.14159265 / 180.0;
    sinal_y = (rand() % 2 == 0) ? 1 : -1;

    bola->vx = (double)direcao_x * bola->velocidade * cos(angulo);
    bola->vy = (double)sinal_y * bola->velocidade * sin(angulo);

    for (i = 0; i < RASTRO_MAX; i++) {
        bola->rastro_x[i] = bola->x;
        bola->rastro_y[i] = bola->y;
    }
}

static int contar_bolas_ativas(const EstadoPartida *estado) {
    int i;
    int total;

    total = 0;
    for (i = 0; i < MAX_BOLAS; i++) {
        if (estado->bolas[i].ativa) {
            total++;
        }
    }
    return total;
}

static int obter_indice_bola_ativa(const EstadoPartida *estado) {
    int i;
    for (i = 0; i < MAX_BOLAS; i++) {
        if (estado->bolas[i].ativa) {
            return i;
        }
    }
    return -1;
}

static void ativar_parede_jogador(EstadoPartida *estado, int jogador) {
    Parede *p;
    double py;
    int i;
    CorRGB cor_efeito;

    if (jogador == 1) {
        p = &estado->parede_j1;
        p->x = PAREDE_J1_X;
        cor_efeito = estado->j1.cor_nucleo;
    } else {
        p = &estado->parede_j2;
        p->x = PAREDE_J2_X;
        cor_efeito = estado->j2.cor_nucleo;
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

/*
 * Executa o poder especial carregado pelo jogador 1 ou 2 ao apertar sua tecla.
 */
static void acionar_poder_jogador(EstadoPartida *estado, int jogador) {
    TipoPoder poder;
    int idx_bola;
    int dir_inimigo;
    Bola *b;
    Bola *b_extra;
    double angulo;
    double alvo_y;
    double dy;
    int i;
    CorRGB cor_jogador;

    if (jogador == 1) {
        if (!estado->poder_pronto_j1 || estado->poder_j1 == PODER_NENHUM) {
            return;
        }
        poder = estado->poder_j1;
        dir_inimigo = 1;
        cor_jogador = estado->j1.cor_nucleo;
    } else {
        if (!estado->poder_pronto_j2 || estado->poder_j2 == PODER_NENHUM) {
            return;
        }
        poder = estado->poder_j2;
        dir_inimigo = -1;
        cor_jogador = estado->j2.cor_nucleo;
    }

    if (poder == PODER_PAREDE) {
        ativar_parede_jogador(estado, jogador);
        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "PAREDE PROTETORA DO JOGADOR 1!", cor_jogador);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "PAREDE PROTETORA DO JOGADOR 2!", cor_jogador);
        }
        return;
    }

    if (poder == PODER_ESCUDO) {
        if (jogador == 1) {
            if (estado->escudo_usado_j1) {
                estado->poder_pronto_j1 = 0;
                return;
            }
            estado->escudo_ativo_j1 = 1;
            estado->escudo_usado_j1 = 1;
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            for (i = 0; i < 6; i++) {
                disparar_anel_particulas(estado->particulas,
                                         ESCUDO_J1_X + 3.0,
                                         ARENA_TOP + 45.0 + (i * 80.0),
                                         14,
                                         3.5,
                                         cor_jogador);
            }
            definir_banner(estado, "ESCUDO DE GOL ATIVADO (JOGADOR 1)!", cor_jogador);
        } else {
            if (estado->escudo_usado_j2) {
                estado->poder_pronto_j2 = 0;
                return;
            }
            estado->escudo_ativo_j2 = 1;
            estado->escudo_usado_j2 = 1;
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            for (i = 0; i < 6; i++) {
                disparar_anel_particulas(estado->particulas,
                                         ESCUDO_J2_X + 3.0,
                                         ARENA_TOP + 45.0 + (i * 80.0),
                                         14,
                                         3.5,
                                         cor_jogador);
            }
            definir_banner(estado, "ESCUDO DE GOL ATIVADO (JOGADOR 2)!", cor_jogador);
        }
        return;
    }

    if (poder == PODER_TEMPO_LENTO) {
        estado->timer_tempo_lento = 270;
        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "TEMPO LENTO ATIVADO POR J1!", COR_PART_CIANO);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "TEMPO LENTO ATIVADO POR J2!", COR_PART_CIANO);
        }
        return;
    }

    if (poder == PODER_PORTAL) {
        estado->portal_timer = 420;
        estado->portal_a_x = (JANELA_LARGURA / 2.0) - 95.0 - (PORTAL_LARG / 2.0);
        estado->portal_a_y = ARENA_TOP + 54.0 + (double)(rand() % 65);
        estado->portal_b_x = (JANELA_LARGURA / 2.0) + 95.0 - (PORTAL_LARG / 2.0);
        estado->portal_b_y = ARENA_BOTTOM - 54.0 - PORTAL_ALT - (double)(rand() % 65);

        disparar_anel_particulas(estado->particulas,
                                 estado->portal_a_x + (PORTAL_LARG / 2.0),
                                 estado->portal_a_y + (PORTAL_ALT / 2.0),
                                 38,
                                 4.6,
                                 COR_PORTAL_A_NUCLEO);
        disparar_anel_particulas(estado->particulas,
                                 estado->portal_b_x + (PORTAL_LARG / 2.0),
                                 estado->portal_b_y + (PORTAL_ALT / 2.0),
                                 38,
                                 4.6,
                                 COR_PORTAL_B_NUCLEO);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "PORTAL ESPACIAL ABERTO POR J1!", COR_PORTAL_A_NUCLEO);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "PORTAL ESPACIAL ABERTO POR J2!", COR_PORTAL_B_NUCLEO);
        }
        return;
    }

    if (poder == PODER_ENCOLHER) {
        if (jogador == 1) {
            estado->timer_encolher_j2 = 360;
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            disparar_anel_particulas(estado->particulas,
                                     estado->j2.x + (estado->j2.largura / 2.0),
                                     estado->j2.y + (estado->j2.altura / 2.0),
                                     44,
                                     5.0,
                                     COR_PART_ROSA);
            definir_banner(estado, "RAQUETE DO JOGADOR 2 ENCOLHIDA!", cor_jogador);
        } else {
            estado->timer_encolher_j1 = 360;
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            disparar_anel_particulas(estado->particulas,
                                     estado->j1.x + (estado->j1.largura / 2.0),
                                     estado->j1.y + (estado->j1.altura / 2.0),
                                     44,
                                     5.0,
                                     COR_PART_ROSA);
            definir_banner(estado, "RAQUETE DO JOGADOR 1 ENCOLHIDA!", cor_jogador);
        }
        return;
    }

    if (poder == PODER_IMA) {
        if (jogador == 1) {
            estado->timer_ima_j1 = 330;
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "IMA MAGNETICO ATIVO (JOGADOR 1)!", cor_jogador);
        } else {
            estado->timer_ima_j2 = 330;
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "IMA MAGNETICO ATIVO (JOGADOR 2)!", cor_jogador);
        }
        return;
    }

    idx_bola = obter_indice_bola_ativa(estado);
    if (idx_bola < 0) {
        return;
    }
    b = &estado->bolas[idx_bola];

    if (poder == PODER_SUPER_BOLA) {
        angulo = ((double)((rand() % 30) - 15)) * 3.14159265 / 180.0;
        b->super_ativa = 1;
        b->dono_super = jogador;
        b->velocidade = BOLA_VEL_SUPER;
        b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
        b->vy = b->velocidade * sin(angulo);

        disparar_anel_particulas(estado->particulas,
                                 b->x + (BOLA_TAM / 2.0),
                                 b->y + (BOLA_TAM / 2.0),
                                 64,
                                 6.4,
                                 COR_SUPER_FOGO);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "SUPER BOLA DO JOGADOR 1!", COR_SUPER_CIANO);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "SUPER BOLA DO JOGADOR 2!", COR_SUPER_FOGO);
        }
        return;
    }

    if (poder == PODER_BOLA_DUPLA) {
        if (contar_bolas_ativas(estado) >= MAX_BOLAS) {
            return;
        }

        b_extra = NULL;
        for (i = 0; i < MAX_BOLAS; i++) {
            if (!estado->bolas[i].ativa) {
                b_extra = &estado->bolas[i];
                break;
            }
        }
        if (b_extra == NULL) {
            return;
        }

        b_extra->ativa = 1;
        b_extra->x = b->x;
        b_extra->y = b->y;
        b_extra->super_ativa = 0;
        b_extra->dono_super = 0;
        b_extra->flamejante_dono = 0;
        b_extra->timer_invisivel = 0;
        b_extra->cooldown_portal = 0;
        b_extra->velocidade = (b->velocidade > 8.5) ? b->velocidade : 8.5;

        angulo = ((double)(18 + (rand() % 18))) * 3.14159265 / 180.0;
        b_extra->vx = (double)dir_inimigo * b_extra->velocidade * cos(angulo);
        b_extra->vy = (b->vy >= 0.0 ? -1.0 : 1.0) * b_extra->velocidade * sin(angulo);

        for (i = 0; i < RASTRO_MAX; i++) {
            b_extra->rastro_x[i] = b_extra->x;
            b_extra->rastro_y[i] = b_extra->y;
        }

        disparar_anel_particulas(estado->particulas,
                                 b->x + (BOLA_TAM / 2.0),
                                 b->y + (BOLA_TAM / 2.0),
                                 58,
                                 5.8,
                                 cor_jogador);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "BOLA DUPLA DO JOGADOR 1!", cor_jogador);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "BOLA DUPLA DO JOGADOR 2!", cor_jogador);
        }
        return;
    }

    if (poder == PODER_RAIO) {
        if (jogador == 1) {
            alvo_y = (estado->j2.y + (estado->j2.altura / 2.0) < JANELA_ALTURA / 2.0)
                         ? (ARENA_BOTTOM - 58.0)
                         : (ARENA_TOP + 58.0);
            estado->raio_fx.x1 = estado->j1.x + estado->j1.largura;
            estado->raio_fx.y1 = estado->j1.y + (estado->j1.altura / 2.0);
            estado->flash_j1 = 10;
        } else {
            alvo_y = (estado->j1.y + (estado->j1.altura / 2.0) < JANELA_ALTURA / 2.0)
                         ? (ARENA_BOTTOM - 58.0)
                         : (ARENA_TOP + 58.0);
            estado->raio_fx.x1 = estado->j2.x;
            estado->raio_fx.y1 = estado->j2.y + (estado->j2.altura / 2.0);
            estado->flash_j2 = 10;
        }

        estado->raio_fx.x2 = b->x + (BOLA_TAM / 2.0);
        estado->raio_fx.y2 = b->y + (BOLA_TAM / 2.0);
        estado->raio_fx.cor_brilho = COR_PART_CIANO;
        estado->raio_fx.timer = 18;

        dy = alvo_y - (b->y + (BOLA_TAM / 2.0));
        angulo = atan2(dy, (double)dir_inimigo * 420.0);
        if (angulo > ANGULO_MAX_RAD) {
            angulo = ANGULO_MAX_RAD;
        } else if (angulo < -ANGULO_MAX_RAD) {
            angulo = -ANGULO_MAX_RAD;
        }

        b->velocidade += 2.6;
        if (b->velocidade > 15.2) {
            b->velocidade = 15.2;
        }
        b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
        b->vy = b->velocidade * sin(angulo);

        disparar_anel_particulas(estado->particulas,
                                 estado->raio_fx.x2,
                                 estado->raio_fx.y2,
                                 64,
                                 6.4,
                                 COR_PART_CIANO);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "RAIO DESVIADOR DO JOGADOR 1!", COR_PART_CIANO);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "RAIO DESVIADOR DO JOGADOR 2!", COR_PART_CIANO);
        }
        return;
    }

    if (poder == PODER_BOLA_FLAMEJANTE) {
        b->flamejante_dono = jogador;
        if ((jogador == 1 && b->vx < 0.0) || (jogador == 2 && b->vx > 0.0)) {
            b->vx = -b->vx;
        }
        if (b->velocidade < 10.5) {
            b->velocidade = 10.5;
            angulo = atan2(b->vy, fabs(b->vx));
            b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
            b->vy = b->velocidade * sin(angulo);
        }

        disparar_anel_particulas(estado->particulas,
                                 b->x + (BOLA_TAM / 2.0),
                                 b->y + (BOLA_TAM / 2.0),
                                 54,
                                 5.6,
                                 COR_SUPER_FOGO);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "BOLA FLAMEJANTE DO JOGADOR 1!", COR_SUPER_FOGO);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "BOLA FLAMEJANTE DO JOGADOR 2!", COR_SUPER_FOGO);
        }
        return;
    }

    if (poder == PODER_INVISIBILIDADE) {
        b->timer_invisivel = 56;
        disparar_anel_particulas(estado->particulas,
                                 b->x + (BOLA_TAM / 2.0),
                                 b->y + (BOLA_TAM / 2.0),
                                 48,
                                 4.8,
                                 COR_PART_ROXA);

        if (jogador == 1) {
            estado->poder_pronto_j1 = 0;
            estado->sequencia_j1 = 0;
            definir_banner(estado, "BOLA INVISIVEL (JOGADOR 1)!", COR_PART_ROXA);
        } else {
            estado->poder_pronto_j2 = 0;
            estado->sequencia_j2 = 0;
            definir_banner(estado, "BOLA INVISIVEL (JOGADOR 2)!", COR_PART_ROXA);
        }
    }
}

static void inicializar_partida(EstadoPartida *estado,
                                ModoJogo modo,
                                TipoPoder poder_j1,
                                TipoPoder poder_j2,
                                int idx_cor_j1,
                                int idx_cor_j2,
                                int idx_cor_bola) {
    int i;
    double y_ini;

    estado->modo = modo;
    estado->poder_j1 = poder_j1;
    estado->poder_j2 = poder_j2;
    estado->idx_cor_j1 = idx_cor_j1;
    estado->idx_cor_j2 = idx_cor_j2;
    estado->idx_cor_bola = idx_cor_bola;
    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->sequencia_j1 = 0;
    estado->sequencia_j2 = 0;
    estado->poder_pronto_j1 = 0;
    estado->poder_pronto_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->maior_vel_pct = 100;
    estado->flash_j1 = 0;
    estado->flash_j2 = 0;
    estado->escudo_ativo_j1 = 0;
    estado->escudo_ativo_j2 = 0;
    estado->escudo_usado_j1 = 0;
    estado->escudo_usado_j2 = 0;
    estado->timer_tempo_lento = 0;
    estado->portal_timer = 0;
    estado->portal_a_x = 0.0;
    estado->portal_a_y = 0.0;
    estado->portal_b_x = 0.0;
    estado->portal_b_y = 0.0;
    estado->timer_encolher_j1 = 0;
    estado->timer_encolher_j2 = 0;
    estado->timer_ima_j1 = 0;
    estado->timer_ima_j2 = 0;
    estado->raio_fx.timer = 0;
    estado->banner_timer = 0;
    estado->banner_cor = COR_PART_AMARELA;
    estado->banner_texto[0] = '\0';

    y_ini = (JANELA_ALTURA / 2.0) - (RAQUETE_ALT / 2.0);
    tela_inicializar_raquete(&estado->j1,
                             RAQUETE_J1_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             PALETA_CORES[idx_cor_j1].nucleo,
                             PALETA_CORES[idx_cor_j1].brilho);
    tela_inicializar_raquete(&estado->j2,
                             RAQUETE_J2_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             PALETA_CORES[idx_cor_j2].nucleo,
                             PALETA_CORES[idx_cor_j2].brilho);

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

    for (i = 0; i < MAX_BOLAS; i++) {
        estado->bolas[i].ativa = 0;
    }
    lancar_bola_no_slot(&estado->bolas[0], (rand() % 2 == 0) ? 1 : -1);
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
        meio = (ph / 2) - 6;
        tela_desenhar_bloco_brilho(px, py, pw, meio, nucleo_atual, brilho_atual, 2);
        tela_desenhar_bloco_brilho(px, py + meio + 12, pw, meio, nucleo_atual, brilho_atual, 2);
    }
}

static void desenhar_portais(const EstadoPartida *estado) {
    int pulso;

    if (estado->portal_timer <= 0) {
        return;
    }

    pulso = ((estado->portal_timer / 6) % 2 == 0) ? 4 : 2;

    tela_desenhar_bloco_brilho((int)(estado->portal_a_x + 0.5),
                               (int)(estado->portal_a_y + 0.5),
                               (int)PORTAL_LARG,
                               (int)PORTAL_ALT,
                               COR_PORTAL_A_NUCLEO,
                               COR_PORTAL_A_BRILHO,
                               pulso);
    tela_desenhar_retangulo_px((int)(estado->portal_a_x + 4.0),
                               (int)(estado->portal_a_y + 8.0),
                               (int)PORTAL_LARG - 8,
                               (int)PORTAL_ALT - 16,
                               COR_FUNDO_ESCURO);

    tela_desenhar_bloco_brilho((int)(estado->portal_b_x + 0.5),
                               (int)(estado->portal_b_y + 0.5),
                               (int)PORTAL_LARG,
                               (int)PORTAL_ALT,
                               COR_PORTAL_B_NUCLEO,
                               COR_PORTAL_B_BRILHO,
                               pulso);
    tela_desenhar_retangulo_px((int)(estado->portal_b_x + 4.0),
                               (int)(estado->portal_b_y + 8.0),
                               (int)PORTAL_LARG - 8,
                               (int)PORTAL_ALT - 16,
                               COR_FUNDO_ESCURO);
}

static void desenhar_cena_partida(const EstadoPartida *estado) {
    int i;
    int b_idx;
    int limite_rastro;
    int tam_rastro;
    int vel_pct;
    int centro_x;
    double max_vel;
    char hud_rodape[120];
    char status_j1[76];
    char status_j2[76];
    Raquete r1_temp;
    Raquete r2_temp;
    CorRGB cor_bola_n;
    CorRGB cor_bola_b;
    CorRGB cor_rastro;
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

    /* Faixas laterais verde e vermelha */
    tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
    tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

    /* Bordas superior e inferior brancas */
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

    /* Indicador de poder e tecla de ativacao abaixo do placar */
    centro_x = JANELA_LARGURA / 2;
    if (estado->poder_j1 == PODER_NENHUM) {
        sprintf(status_j1, "J1: CLASSICO");
    } else if (estado->poder_j1 == PODER_ESCUDO && estado->escudo_usado_j1 && !estado->escudo_ativo_j1) {
        sprintf(status_j1, "J1: ESCUDO (USADO)");
    } else if (estado->poder_pronto_j1) {
        sprintf(status_j1, "J1: %s PRONTO! [E / D]", obter_nome_poder(estado->poder_j1));
    } else {
        sprintf(status_j1,
                "J1: %s [%c .]",
                obter_nome_poder(estado->poder_j1),
                (estado->sequencia_j1 >= 1) ? 'o' : '.');
    }

    if (estado->poder_j2 == PODER_NENHUM) {
        sprintf(status_j2, "J2: CLASSICO");
    } else if (estado->poder_j2 == PODER_ESCUDO && estado->escudo_usado_j2 && !estado->escudo_ativo_j2) {
        sprintf(status_j2, "J2: ESCUDO (USADO)");
    } else if (estado->poder_pronto_j2) {
        if (estado->modo == MODO_2_JOGADORES) {
            sprintf(status_j2, "J2: %s PRONTO! [SETA ESQ]", obter_nome_poder(estado->poder_j2));
        } else {
            sprintf(status_j2, "CPU: %s PRONTO!", obter_nome_poder(estado->poder_j2));
        }
    } else {
        sprintf(status_j2,
                "J2: %s [%c .]",
                obter_nome_poder(estado->poder_j2),
                (estado->sequencia_j2 >= 1) ? 'o' : '.');
    }

    tela_desenhar_texto_px(centro_x - 360,
                           96,
                           310,
                           20,
                           status_j1,
                           13,
                           FW_BOLD,
                           estado->poder_pronto_j1 ? COR_PART_AMARELA : estado->j1.cor_nucleo,
                           1);
    tela_desenhar_texto_px(centro_x + 50,
                           96,
                           310,
                           20,
                           status_j2,
                           13,
                           FW_BOLD,
                           estado->poder_pronto_j2 ? COR_PART_AMARELA : estado->j2.cor_nucleo,
                           -1);

    /* Banner de ativacao de poder */
    if (estado->banner_timer > 0) {
        tela_desenhar_bloco_brilho(centro_x - 240,
                                   124,
                                   480,
                                   34,
                                   CRIAR_COR(16, 20, 30),
                                   estado->banner_cor,
                                   2);
        tela_desenhar_texto_px(centro_x - 240,
                               124,
                               480,
                               34,
                               estado->banner_texto,
                               17,
                               FW_BOLD,
                               estado->banner_cor,
                               0);
    }

    /* Escudos de gol ativos */
    if (estado->escudo_ativo_j1) {
        tela_desenhar_bloco_brilho((int)ESCUDO_J1_X,
                                   ARENA_TOP + 2,
                                   (int)ESCUDO_LARG,
                                   (ARENA_BOTTOM - ARENA_TOP) - 4,
                                   COR_BORDA_BRANCA,
                                   estado->j1.cor_nucleo,
                                   3);
    }
    if (estado->escudo_ativo_j2) {
        tela_desenhar_bloco_brilho((int)ESCUDO_J2_X,
                                   ARENA_TOP + 2,
                                   (int)ESCUDO_LARG,
                                   (ARENA_BOTTOM - ARENA_TOP) - 4,
                                   COR_BORDA_BRANCA,
                                   estado->j2.cor_nucleo,
                                   3);
    }

    /* Portais espaciais ativos */
    desenhar_portais(estado);

    /* Paredes protetoras */
    desenhar_parede(&estado->parede_j1, estado->j1.cor_nucleo, estado->j1.cor_brilho);
    desenhar_parede(&estado->parede_j2, estado->j2.cor_nucleo, estado->j2.cor_brilho);

    /* Raio eletrico visual */
    desenhar_raio_visual(&estado->raio_fx);

    /* Particulas de impacto */
    desenhar_particulas(estado->particulas);

    /* Bolas ativas */
    max_vel = BOLA_VEL_INICIAL;
    for (b_idx = 0; b_idx < MAX_BOLAS; b_idx++) {
        const Bola *b;
        b = &estado->bolas[b_idx];
        if (!b->ativa) {
            continue;
        }

        if (b->velocidade > max_vel) {
            max_vel = b->velocidade;
        }

        /* Oculta completamente a bola enquanto a invisibilidade estiver ativa */
        if (b->timer_invisivel > 0) {
            continue;
        }

        limite_rastro = (b->super_ativa || b->flamejante_dono != 0) ? RASTRO_MAX : 8;
        if (b->super_ativa || b->flamejante_dono != 0) {
            cor_rastro = COR_SUPER_FOGO;
        } else if (estado->timer_tempo_lento > 0) {
            cor_rastro = COR_PORTAL_A_BRILHO;
        } else {
            cor_rastro = PALETA_CORES[estado->idx_cor_bola].brilho;
        }

        for (i = limite_rastro - 1; i >= 1; i--) {
            tam_rastro = (int)BOLA_TAM - (i / 2);
            if (tam_rastro < 3) {
                tam_rastro = 3;
            }
            tela_desenhar_retangulo_px((int)(b->rastro_x[i] + (BOLA_TAM - tam_rastro) / 2.0),
                                       (int)(b->rastro_y[i] + (BOLA_TAM - tam_rastro) / 2.0),
                                       tam_rastro,
                                       tam_rastro,
                                       cor_rastro);
        }

        if (b->flamejante_dono != 0) {
            cor_bola_n = COR_PART_AMARELA;
            cor_bola_b = COR_SUPER_FOGO;
            raio_bola = 6;
        } else if (b->super_ativa) {
            cor_bola_n = COR_SUPER_NUCLEO;
            cor_bola_b = (b->dono_super == 1) ? COR_SUPER_CIANO : COR_SUPER_FOGO;
            raio_bola = 6;
        } else if (estado->timer_tempo_lento > 0) {
            cor_bola_n = PALETA_CORES[estado->idx_cor_bola].nucleo;
            cor_bola_b = COR_PART_CIANO;
            raio_bola = 5;
        } else {
            cor_bola_n = PALETA_CORES[estado->idx_cor_bola].nucleo;
            cor_bola_b = PALETA_CORES[estado->idx_cor_bola].brilho;
            raio_bola = 3;
        }

        tela_desenhar_bloco_brilho((int)(b->x + 0.5),
                                   (int)(b->y + 0.5),
                                   (int)BOLA_TAM,
                                   (int)BOLA_TAM,
                                   cor_bola_n,
                                   cor_bola_b,
                                   raio_bola);
    }

    /* Raquetes com clarao branco no momento da rebatida */
    r1_temp = estado->j1;
    if (estado->flash_j1 > 0) {
        r1_temp.cor_nucleo = COR_BORDA_BRANCA;
        r1_temp.cor_brilho = estado->j1.cor_nucleo;
    }
    tela_desenhar_raquete(&r1_temp);

    r2_temp = estado->j2;
    if (estado->flash_j2 > 0) {
        r2_temp.cor_nucleo = COR_BORDA_BRANCA;
        r2_temp.cor_brilho = estado->j2.cor_nucleo;
    }
    tela_desenhar_raquete(&r2_temp);

    /* HUD discreto no rodape */
    if (estado->timer_tempo_lento > 0) {
        max_vel *= 0.52;
    }
    vel_pct = (int)((max_vel / BOLA_VEL_INICIAL) * 100.0 + 0.5);
    sprintf(hud_rodape,
            "META: %d PTS   |   RALLY: %02d   |   VEL: %d%%%s   |   [P] PAUSAR   [ESC] MENU",
            META_PONTOS,
            estado->rally_atual,
            vel_pct,
            (estado->timer_tempo_lento > 0) ? " (LENTO)" : "");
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
                                   Bola *b,
                                   const Raquete *raquete,
                                   int nova_dir_x) {
    double centro_raq;
    double centro_bola;
    double rel;
    double angulo;
    int vel_pct;
    int era_super;

    centro_raq = raquete->y + (raquete->altura / 2.0);
    centro_bola = b->y + (BOLA_TAM / 2.0);
    rel = (centro_bola - centro_raq) / (raquete->altura / 2.0);

    if (rel < -1.0) {
        rel = -1.0;
    } else if (rel > 1.0) {
        rel = 1.0;
    }

    era_super = b->super_ativa;
    if (era_super) {
        b->super_ativa = 0;
        b->velocidade = 11.4;
    } else if (b->velocidade < BOLA_VEL_MAX) {
        b->velocidade += BOLA_VEL_INCREMENTO;
        if (b->velocidade > BOLA_VEL_MAX) {
            b->velocidade = BOLA_VEL_MAX;
        }
    }

    angulo = rel * ANGULO_MAX_RAD;
    b->vx = (double)nova_dir_x * b->velocidade * cos(angulo);
    b->vy = b->velocidade * sin(angulo);

    estado->rally_atual++;
    if (estado->rally_atual > estado->maior_rally) {
        estado->maior_rally = estado->rally_atual;
    }

    vel_pct = (int)((b->velocidade / BOLA_VEL_INICIAL) * 100.0 + 0.5);
    if (vel_pct > estado->maior_vel_pct) {
        estado->maior_vel_pct = vel_pct;
    }

    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
                             era_super ? 56 : 36,
                             era_super ? 5.8 : 4.8,
                             era_super ? COR_SUPER_CIANO : PALETA_CORES[estado->idx_cor_bola].nucleo);
}

static void atualizar_cpu(EstadoPartida *estado) {
    double centro_cpu;
    double alvo_y;
    double vel_cpu;
    double ativar_x;
    double maior_x;
    const Bola *alvo_bola;
    int i;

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

    alvo_bola = NULL;
    maior_x = -1000.0;
    for (i = 0; i < MAX_BOLAS; i++) {
        if (estado->bolas[i].ativa && estado->bolas[i].timer_invisivel <= 0) {
            if (alvo_bola == NULL || estado->bolas[i].x > maior_x) {
                alvo_bola = &estado->bolas[i];
                maior_x = estado->bolas[i].x;
            }
        }
    }

    centro_cpu = estado->j2.y + (estado->j2.altura / 2.0);

    if (alvo_bola != NULL && alvo_bola->vx > 0.0 && alvo_bola->x >= ativar_x) {
        alvo_y = alvo_bola->y + (BOLA_TAM / 2.0);
        if (estado->modo == MODO_CPU_DIFICIL) {
            alvo_y += alvo_bola->vy * 4.0;
        }
    } else {
        alvo_y = JANELA_ALTURA / 2.0;
    }

    if (alvo_y < centro_cpu - 6.0) {
        tela_mover_raquete(&estado->j2, -vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    } else if (alvo_y > centro_cpu + 6.0) {
        tela_mover_raquete(&estado->j2, vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    }

    /* CPU aciona o poder carregado no momento tatico */
    if (estado->poder_pronto_j2) {
        if (estado->poder_j2 == PODER_PAREDE ||
            estado->poder_j2 == PODER_ESCUDO ||
            estado->poder_j2 == PODER_ENCOLHER ||
            estado->poder_j2 == PODER_PORTAL) {
            acionar_poder_jogador(estado, 2);
        } else if (alvo_bola != NULL &&
                   alvo_bola->x > JANELA_LARGURA * 0.30 &&
                   alvo_bola->x < JANELA_LARGURA * 0.78) {
            acionar_poder_jogador(estado, 2);
        }
    }
}

static void processar_colisao_parede(EstadoPartida *estado,
                                     Bola *b,
                                     Parede *parede,
                                     int nova_dir_x) {
    double centro_p;
    double centro_b;
    double rel;

    centro_p = parede->y + (parede->altura / 2.0);
    centro_b = b->y + (BOLA_TAM / 2.0);
    rel = (centro_b - centro_p) / (parede->altura / 2.0);
    if (rel < -0.85) {
        rel = -0.85;
    } else if (rel > 0.85) {
        rel = 0.85;
    }

    if (nova_dir_x > 0) {
        b->x = parede->x + parede->largura;
    } else {
        b->x = parede->x - BOLA_TAM;
    }

    b->vx = (double)nova_dir_x * fabs(b->vx);
    b->vy += rel * 1.8;
    parede->flash = 8;

    if (b->super_ativa) {
        parede->vida = 0;
        b->super_ativa = 0;
        b->velocidade = 11.0;
        b->vx = (double)nova_dir_x * 10.2;
    } else {
        parede->vida--;
    }

    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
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

static void registrar_ponto(EstadoPartida *estado, int pontuador, double y_gol) {
    if (pontuador == 2) {
        estado->pontos_j2++;
        estado->sequencia_j2++;
        estado->sequencia_j1 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_LEFT + 12.0,
                                 y_gol,
                                 64,
                                 6.2,
                                 estado->j2.cor_nucleo);

        if (estado->sequencia_j2 >= 2 &&
            estado->poder_j2 != PODER_NENHUM &&
            !estado->poder_pronto_j2 &&
            !(estado->poder_j2 == PODER_ESCUDO && estado->escudo_usado_j2)) {
            estado->poder_pronto_j2 = 1;
            if (estado->modo == MODO_2_JOGADORES) {
                definir_banner(estado, "PODER J2 PRONTO! APERTE [SETA ESQ]", COR_PART_AMARELA);
            } else {
                definir_banner(estado, "PODER DA CPU CARREGADO!", COR_PART_AMARELA);
            }
        }
    } else {
        estado->pontos_j1++;
        estado->sequencia_j1++;
        estado->sequencia_j2 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_RIGHT - 12.0,
                                 y_gol,
                                 64,
                                 6.2,
                                 estado->j1.cor_nucleo);

        if (estado->sequencia_j1 >= 2 &&
            estado->poder_j1 != PODER_NENHUM &&
            !estado->poder_pronto_j1 &&
            !(estado->poder_j1 == PODER_ESCUDO && estado->escudo_usado_j1)) {
            estado->poder_pronto_j1 = 1;
            definir_banner(estado, "PODER J1 PRONTO! APERTE [E] OU [D]", COR_PART_AMARELA);
        }
    }
}

static void atualizar_altura_raquete_encolhida(Raquete *raquete, int timer_encolher) {
    double alt_alvo;

    alt_alvo = (timer_encolher > 0) ? RAQUETE_ALT_ENCOLHIDA : RAQUETE_ALT;
    if (fabs(raquete->altura - alt_alvo) > 0.1) {
        raquete->y += (raquete->altura - alt_alvo) / 2.0;
        raquete->altura = alt_alvo;
        if (raquete->y < ARENA_TOP) {
            raquete->y = ARENA_TOP;
        } else if (raquete->y + raquete->altura > ARENA_BOTTOM) {
            raquete->y = ARENA_BOTTOM - raquete->altura;
        }
    }
}

static void atualizar_bolas(EstadoPartida *estado) {
    int i;
    int b_idx;
    int colidiu_j1;
    int colidiu_j2;
    int colidiu_parede1;
    int colidiu_parede2;
    int colidiu_portal_a;
    int colidiu_portal_b;
    int ultimo_pontuador;
    double fator_vel;
    double centro_raq;
    double centro_bola;
    double puxao;
    double mag;
    Bola *b;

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
    if (estado->raio_fx.timer > 0) {
        estado->raio_fx.timer--;
    }
    if (estado->banner_timer > 0) {
        estado->banner_timer--;
    }
    if (estado->timer_tempo_lento > 0) {
        estado->timer_tempo_lento--;
    }
    if (estado->portal_timer > 0) {
        estado->portal_timer--;
    }
    if (estado->timer_encolher_j1 > 0) {
        estado->timer_encolher_j1--;
    }
    if (estado->timer_encolher_j2 > 0) {
        estado->timer_encolher_j2--;
    }
    if (estado->timer_ima_j1 > 0) {
        estado->timer_ima_j1--;
    }
    if (estado->timer_ima_j2 > 0) {
        estado->timer_ima_j2--;
    }

    atualizar_altura_raquete_encolhida(&estado->j1, estado->timer_encolher_j1);
    atualizar_altura_raquete_encolhida(&estado->j2, estado->timer_encolher_j2);

    fator_vel = (estado->timer_tempo_lento > 0) ? 0.52 : 1.0;
    ultimo_pontuador = 0;

    for (b_idx = 0; b_idx < MAX_BOLAS; b_idx++) {
        b = &estado->bolas[b_idx];
        if (!b->ativa) {
            continue;
        }

        if (b->cooldown_portal > 0) {
            b->cooldown_portal--;
        }

        if (b->timer_invisivel > 0) {
            b->timer_invisivel--;
            if (b->timer_invisivel == 0) {
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         32,
                                         4.0,
                                         COR_PART_ROXA);
            }
        }

        /* Atracao magnetica do Ima */
        if (estado->timer_ima_j1 > 0 && b->vx < 0.0) {
            centro_raq = estado->j1.y + (estado->j1.altura / 2.0);
            centro_bola = b->y + (BOLA_TAM / 2.0);
            puxao = (centro_raq - centro_bola) * 0.014;
            if (puxao > 0.36) {
                puxao = 0.36;
            } else if (puxao < -0.36) {
                puxao = -0.36;
            }
            b->vy += puxao;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
        } else if (estado->timer_ima_j2 > 0 && b->vx > 0.0) {
            centro_raq = estado->j2.y + (estado->j2.altura / 2.0);
            centro_bola = b->y + (BOLA_TAM / 2.0);
            puxao = (centro_raq - centro_bola) * 0.014;
            if (puxao > 0.36) {
                puxao = 0.36;
            } else if (puxao < -0.36) {
                puxao = -0.36;
            }
            b->vy += puxao;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
        }

        for (i = RASTRO_MAX - 1; i > 0; i--) {
            b->rastro_x[i] = b->rastro_x[i - 1];
            b->rastro_y[i] = b->rastro_y[i - 1];
        }
        b->rastro_x[0] = b->x;
        b->rastro_y[0] = b->y;

        if ((b->super_ativa || b->flamejante_dono != 0) && b->timer_invisivel <= 0 && (rand() % 2 == 0)) {
            disparar_anel_particulas(estado->particulas,
                                     b->x + (BOLA_TAM / 2.0),
                                     b->y + (BOLA_TAM / 2.0),
                                     2,
                                     2.2,
                                     COR_SUPER_FOGO);
        }

        b->x += b->vx * fator_vel;
        b->y += b->vy * fator_vel;

        /* Quique nas bordas superior e inferior */
        if (b->y <= (double)ARENA_TOP) {
            b->y = (double)ARENA_TOP;
            b->vy = fabs(b->vy);
            if (b->timer_invisivel <= 0) {
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         (double)ARENA_TOP + 4.0,
                                         18,
                                         3.5,
                                         PALETA_CORES[estado->idx_cor_bola].nucleo);
            }
        } else if (b->y + BOLA_TAM >= (double)ARENA_BOTTOM) {
            b->y = (double)ARENA_BOTTOM - BOLA_TAM;
            b->vy = -fabs(b->vy);
            if (b->timer_invisivel <= 0) {
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         (double)ARENA_BOTTOM - 4.0,
                                         18,
                                         3.5,
                                         PALETA_CORES[estado->idx_cor_bola].nucleo);
            }
        }

        /* Teleporte pelos Portais Espaciais */
        if (estado->portal_timer > 0 && b->cooldown_portal == 0) {
            colidiu_portal_a = (b->x <= estado->portal_a_x + PORTAL_LARG &&
                                b->x + BOLA_TAM >= estado->portal_a_x &&
                                b->y + BOLA_TAM >= estado->portal_a_y &&
                                b->y <= estado->portal_a_y + PORTAL_ALT);
            colidiu_portal_b = (b->x <= estado->portal_b_x + PORTAL_LARG &&
                                b->x + BOLA_TAM >= estado->portal_b_x &&
                                b->y + BOLA_TAM >= estado->portal_b_y &&
                                b->y <= estado->portal_b_y + PORTAL_ALT);

            if (colidiu_portal_a) {
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         28,
                                         4.2,
                                         COR_PORTAL_A_NUCLEO);
                b->x = estado->portal_b_x + (PORTAL_LARG / 2.0) - (BOLA_TAM / 2.0);
                b->y = estado->portal_b_y + (PORTAL_ALT / 2.0) - (BOLA_TAM / 2.0);
                b->cooldown_portal = 26;
                for (i = 0; i < RASTRO_MAX; i++) {
                    b->rastro_x[i] = b->x;
                    b->rastro_y[i] = b->y;
                }
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         28,
                                         4.2,
                                         COR_PORTAL_B_NUCLEO);
            } else if (colidiu_portal_b) {
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         28,
                                         4.2,
                                         COR_PORTAL_B_NUCLEO);
                b->x = estado->portal_a_x + (PORTAL_LARG / 2.0) - (BOLA_TAM / 2.0);
                b->y = estado->portal_a_y + (PORTAL_ALT / 2.0) - (BOLA_TAM / 2.0);
                b->cooldown_portal = 26;
                for (i = 0; i < RASTRO_MAX; i++) {
                    b->rastro_x[i] = b->x;
                    b->rastro_y[i] = b->y;
                }
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         28,
                                         4.2,
                                         COR_PORTAL_A_NUCLEO);
            }
        }

        /* Colisao com Parede Protetora do J1 */
        colidiu_parede1 = (estado->parede_j1.ativa &&
                           b->vx < 0.0 &&
                           b->x <= estado->parede_j1.x + estado->parede_j1.largura &&
                           b->x + BOLA_TAM >= estado->parede_j1.x &&
                           b->y + BOLA_TAM >= estado->parede_j1.y &&
                           b->y <= estado->parede_j1.y + estado->parede_j1.altura);
        if (colidiu_parede1) {
            processar_colisao_parede(estado, b, &estado->parede_j1, 1);
            continue;
        }

        /* Colisao com Parede Protetora do J2 */
        colidiu_parede2 = (estado->parede_j2.ativa &&
                           b->vx > 0.0 &&
                           b->x + BOLA_TAM >= estado->parede_j2.x &&
                           b->x <= estado->parede_j2.x + estado->parede_j2.largura &&
                           b->y + BOLA_TAM >= estado->parede_j2.y &&
                           b->y <= estado->parede_j2.y + estado->parede_j2.altura);
        if (colidiu_parede2) {
            processar_colisao_parede(estado, b, &estado->parede_j2, -1);
            continue;
        }

        /* Colisao AABB com Raquete 1 */
        colidiu_j1 = (b->vx < 0.0 &&
                      b->x <= estado->j1.x + estado->j1.largura &&
                      b->x + BOLA_TAM >= estado->j1.x &&
                      b->y + BOLA_TAM >= estado->j1.y &&
                      b->y <= estado->j1.y + estado->j1.altura);
        if (colidiu_j1) {
            if (b->flamejante_dono == 2) {
                /* Bola flamejante do J2 atravessa a raquete do J1 uma vez */
                b->flamejante_dono = 0;
                estado->flash_j1 = 8;
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         52,
                                         5.4,
                                         COR_SUPER_FOGO);
            } else {
                b->x = estado->j1.x + estado->j1.largura;
                estado->flash_j1 = 5;
                aplicar_rebote_raquete(estado, b, &estado->j1, 1);
                continue;
            }
        }

        /* Colisao AABB com Raquete 2 */
        colidiu_j2 = (b->vx > 0.0 &&
                      b->x + BOLA_TAM >= estado->j2.x &&
                      b->x <= estado->j2.x + estado->j2.largura &&
                      b->y + BOLA_TAM >= estado->j2.y &&
                      b->y <= estado->j2.y + estado->j2.altura);
        if (colidiu_j2) {
            if (b->flamejante_dono == 1) {
                /* Bola flamejante do J1 atravessa a raquete do J2 uma vez */
                b->flamejante_dono = 0;
                estado->flash_j2 = 8;
                disparar_anel_particulas(estado->particulas,
                                         b->x + (BOLA_TAM / 2.0),
                                         b->y + (BOLA_TAM / 2.0),
                                         52,
                                         5.4,
                                         COR_SUPER_FOGO);
            } else {
                b->x = estado->j2.x - BOLA_TAM;
                estado->flash_j2 = 5;
                aplicar_rebote_raquete(estado, b, &estado->j2, -1);
                continue;
            }
        }

        /* Escudo de Gol do J1 */
        if (estado->escudo_ativo_j1 && b->vx < 0.0 && b->x <= ESCUDO_J1_X + ESCUDO_LARG) {
            estado->escudo_ativo_j1 = 0;
            b->x = ESCUDO_J1_X + ESCUDO_LARG;
            b->vx = fabs(b->vx);
            b->flamejante_dono = 0;
            disparar_anel_particulas(estado->particulas,
                                     ESCUDO_J1_X + 4.0,
                                     b->y + (BOLA_TAM / 2.0),
                                     64,
                                     6.0,
                                     estado->j1.cor_nucleo);
            definir_banner(estado, "ESCUDO BLOQUEOU O GOL DO J1!", estado->j1.cor_nucleo);
            continue;
        }

        /* Escudo de Gol do J2 */
        if (estado->escudo_ativo_j2 && b->vx > 0.0 && b->x + BOLA_TAM >= ESCUDO_J2_X) {
            estado->escudo_ativo_j2 = 0;
            b->x = ESCUDO_J2_X - BOLA_TAM;
            b->vx = -fabs(b->vx);
            b->flamejante_dono = 0;
            disparar_anel_particulas(estado->particulas,
                                     ESCUDO_J2_X - 4.0,
                                     b->y + (BOLA_TAM / 2.0),
                                     64,
                                     6.0,
                                     estado->j2.cor_nucleo);
            definir_banner(estado, "ESCUDO BLOQUEOU O GOL DO J2!", estado->j2.cor_nucleo);
            continue;
        }

        /* Gol na esquerda (Ponto J2) */
        if (b->x <= (double)ARENA_LEFT) {
            b->ativa = 0;
            ultimo_pontuador = 2;
            registrar_ponto(estado, 2, b->y + (BOLA_TAM / 2.0));
            if (estado->pontos_j2 >= META_PONTOS) {
                return;
            }
            continue;
        }

        /* Gol na direita (Ponto J1) */
        if (b->x + BOLA_TAM >= (double)ARENA_RIGHT) {
            b->ativa = 0;
            ultimo_pontuador = 1;
            registrar_ponto(estado, 1, b->y + (BOLA_TAM / 2.0));
            if (estado->pontos_j1 >= META_PONTOS) {
                return;
            }
        }
    }

    if (contar_bolas_ativas(estado) == 0 &&
        estado->pontos_j1 < META_PONTOS &&
        estado->pontos_j2 < META_PONTOS) {
        lancar_bola_no_slot(&estado->bolas[0], (ultimo_pontuador == 2) ? -1 : 1);
    }
}

static int exibir_pausa(Tela *tela, const EstadoPartida *estado) {
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        desenhar_cena_partida(estado);
        tela_desenhar_bloco_brilho(280, 185, 400, 170, CRIAR_COR(16, 18, 26), COR_BORDA_BRANCA, 2);
        tela_desenhar_texto_px(280, 202, 400, 36, "JOGO PAUSADO", 28, FW_BOLD, COR_PART_AMARELA, 0);
        tela_desenhar_texto_px(280, 250, 400, 28, "[P / Espaco] Continuar", 18, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(280, 285, 400, 28, "[R] Reiniciar   |   [ESC / Q] Menu", 16, FW_NORMAL, COR_TEXTO_SUAVE, 0);
        tela_renderizar();

        if (capturar_pulso_vk('P') || capturar_pulso_vk(TECLA_ESPACO)) {
            limpar_pulsos_teclado();
            return 0;
        }
        if (capturar_pulso_vk('R')) {
            return 1;
        }
        if (capturar_pulso_vk('Q') || capturar_pulso_vk(TECLA_ESC)) {
            return 2;
        }

        tela_aguardar_ms(16);
    }

    return 2;
}

static AcaoPosPartida exibir_fim_partida(Tela *tela, const EstadoPartida *estado) {
    int selecionado;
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
    limpar_pulsos_teclado();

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

        if (capturar_pulso_vk(TECLA_CIMA) || capturar_pulso_vk('W')) {
            selecionado = (selecionado + 2) % 3;
        } else if (capturar_pulso_vk(TECLA_BAIXO) || capturar_pulso_vk('S')) {
            selecionado = (selecionado + 1) % 3;
        } else if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            if (selecionado == 0) {
                return ACAO_REINICIAR;
            }
            if (selecionado == 1) {
                return ACAO_MENU;
            }
            return ACAO_SAIR;
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            return ACAO_SAIR;
        }

        tela_aguardar_ms(16);
    }

    return ACAO_SAIR;
}

static AcaoPosPartida executar_partida(Tela *tela,
                                       ModoJogo modo,
                                       TipoPoder poder_j1,
                                       TipoPoder poder_j2,
                                       int idx_cor_j1,
                                       int idx_cor_j2,
                                       int idx_cor_bola) {
    EstadoPartida estado;
    int acao_pausa;
    unsigned long inicio_frame;
    unsigned long duracao;

    inicializar_partida(&estado, modo, poder_j1, poder_j2, idx_cor_j1, idx_cor_j2, idx_cor_bola);
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        inicio_frame = tela_tempo_ms();

        if (capturar_pulso_vk('P')) {
            acao_pausa = exibir_pausa(tela, &estado);
            if (acao_pausa == 1) {
                inicializar_partida(&estado, modo, poder_j1, poder_j2, idx_cor_j1, idx_cor_j2, idx_cor_bola);
                limpar_pulsos_teclado();
            } else if (acao_pausa == 2) {
                return ACAO_MENU;
            }
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            return ACAO_MENU;
        }

        /* Ativacao manual de poder especial */
        if (capturar_pulso_vk('E') || capturar_pulso_vk('D')) {
            acionar_poder_jogador(&estado, 1);
        }
        if (estado.modo != MODO_2_JOGADORES && capturar_pulso_vk(TECLA_ESPACO)) {
            acionar_poder_jogador(&estado, 1);
        }
        if (estado.modo == MODO_2_JOGADORES) {
            if (capturar_pulso_vk(VK_LEFT) || capturar_pulso_vk(TECLA_ENTER)) {
                acionar_poder_jogador(&estado, 2);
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

        atualizar_bolas(&estado);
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
 * Tela pre-partida para configurar Poderes e Cores de J1, J2 e da Bola.
 */
static int exibir_configuracao_partida(Tela *tela,
                                       ModoJogo modo,
                                       TipoPoder *poder_j1,
                                       TipoPoder *poder_j2,
                                       int *idx_cor_j1,
                                       int *idx_cor_j2,
                                       int *idx_cor_bola) {
    int p1;
    int p2;
    int c1;
    int c2;
    int cb;
    int linha_j1;
    int linha_j2;
    char titulo_j2[40];
    char buf_p1[48];
    char buf_c1[48];
    char buf_p2[48];
    char buf_c2[48];
    char buf_cb[48];
    const char *desc_l1_p1;
    const char *desc_l2_p1;
    const char *desc_l1_p2;
    const char *desc_l2_p2;

    p1 = (int)(*poder_j1);
    p2 = (int)(*poder_j2);
    c1 = *idx_cor_j1;
    c2 = *idx_cor_j2;
    cb = *idx_cor_bola;
    linha_j1 = 0;
    linha_j2 = 0;

    if (modo == MODO_2_JOGADORES) {
        sprintf(titulo_j2, "JOGADOR 2");
    } else {
        sprintf(titulo_j2, "%s", obter_nome_j2(modo));
    }

    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 24, JANELA_LARGURA, 38, "CONFIGURAR PARTIDA", 30, FW_BOLD, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(0,
                               62,
                               JANELA_LARGURA,
                               22,
                               "Carregue o poder com 2 pontos seguidos e ative na partida com a tecla especial",
                               15,
                               FW_NORMAL,
                               COR_PART_AMARELA,
                               0);

        /* Cartao Esquerdo - Jogador 1 */
        tela_desenhar_bloco_brilho(56, 98, 404, 276, COR_CARTAO_FUNDO, PALETA_CORES[c1].brilho, 3);
        tela_desenhar_texto_px(56, 110, 404, 28, "JOGADOR 1", 22, FW_BOLD, PALETA_CORES[c1].nucleo, 0);

        /* Previa visual da raquete J1 */
        tela_desenhar_bloco_brilho(82, 162, 12, 74, PALETA_CORES[c1].nucleo, PALETA_CORES[c1].brilho, 3);

        sprintf(buf_p1, "< %s >", obter_nome_poder((TipoPoder)p1));
        sprintf(buf_c1, "< %s >", PALETA_CORES[c1].nome);

        tela_desenhar_texto_px(110, 146, 330, 20, "PODER ESPECIAL:", 13, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(110,
                               168,
                               330,
                               28,
                               buf_p1,
                               19,
                               FW_BOLD,
                               (linha_j1 == 0) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                               0);

        tela_desenhar_texto_px(110, 204, 330, 20, "COR DO JOGADOR:", 13, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(110,
                               226,
                               330,
                               28,
                               buf_c1,
                               18,
                               FW_BOLD,
                               (linha_j1 == 1) ? COR_PART_AMARELA : PALETA_CORES[c1].nucleo,
                               0);

        obter_descricao_poder((TipoPoder)p1, &desc_l1_p1, &desc_l2_p1);
        tela_desenhar_texto_px(56, 268, 404, 20, desc_l1_p1, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(56, 290, 404, 20, desc_l2_p1, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(56, 336, 404, 22, "[W / S] Linha   |   [A / D] Trocar", 14, FW_BOLD, PALETA_CORES[c1].nucleo, 0);

        /* Cartao Direito - Jogador 2 / CPU */
        tela_desenhar_bloco_brilho(500, 98, 404, 276, COR_CARTAO_FUNDO, PALETA_CORES[c2].brilho, 3);
        tela_desenhar_texto_px(500, 110, 404, 28, titulo_j2, 22, FW_BOLD, PALETA_CORES[c2].nucleo, 0);

        /* Previa visual da raquete J2 */
        tela_desenhar_bloco_brilho(866, 162, 12, 74, PALETA_CORES[c2].nucleo, PALETA_CORES[c2].brilho, 3);

        sprintf(buf_p2, "< %s >", obter_nome_poder((TipoPoder)p2));
        sprintf(buf_c2, "< %s >", PALETA_CORES[c2].nome);

        tela_desenhar_texto_px(520, 146, 330, 20, "PODER ESPECIAL:", 13, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(520,
                               168,
                               330,
                               28,
                               buf_p2,
                               19,
                               FW_BOLD,
                               (linha_j2 == 0) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                               0);

        tela_desenhar_texto_px(520, 204, 330, 20, "COR DO JOGADOR:", 13, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(520,
                               226,
                               330,
                               28,
                               buf_c2,
                               18,
                               FW_BOLD,
                               (linha_j2 == 1) ? COR_PART_AMARELA : PALETA_CORES[c2].nucleo,
                               0);

        obter_descricao_poder((TipoPoder)p2, &desc_l1_p2, &desc_l2_p2);
        tela_desenhar_texto_px(500, 268, 404, 20, desc_l1_p2, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(500, 290, 404, 20, desc_l2_p2, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(500, 336, 404, 22, "[Cima / Baixo] Linha   |   [Esq / Dir] Trocar", 14, FW_BOLD, PALETA_CORES[c2].nucleo, 0);

        /* Caixa Inferior - Cor da Bola */
        tela_desenhar_bloco_brilho(250, 390, 460, 74, COR_CARTAO_FUNDO, PALETA_CORES[cb].brilho, 2);
        tela_desenhar_bloco_brilho(282, 419, 14, 14, PALETA_CORES[cb].nucleo, PALETA_CORES[cb].brilho, 3);
        sprintf(buf_cb, "COR DA BOLA:  < %s >", PALETA_CORES[cb].nome);
        tela_desenhar_texto_px(300, 402, 390, 28, buf_cb, 18, FW_BOLD, PALETA_CORES[cb].nucleo, 0);
        tela_desenhar_texto_px(300, 432, 390, 22, "Pressione [Q] ou [E] para mudar a cor da bola", 13, FW_NORMAL, COR_TEXTO_SUAVE, 0);

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 36,
                               JANELA_LARGURA,
                               24,
                               "[ENTER] Iniciar Partida      |      [ESC] Voltar ao Menu",
                               16,
                               FW_BOLD,
                               COR_DESTAQUE_MENU,
                               0);

        tela_renderizar();

        /* Controles J1 na tela de configuracao */
        if (capturar_pulso_vk('W') || capturar_pulso_vk('S')) {
            linha_j1 = 1 - linha_j1;
        } else if (capturar_pulso_vk('A')) {
            if (linha_j1 == 0) {
                p1 = (p1 + NUM_PODERES - 1) % NUM_PODERES;
            } else {
                c1 = (c1 + NUM_CORES_CUSTOM - 1) % NUM_CORES_CUSTOM;
            }
        } else if (capturar_pulso_vk('D')) {
            if (linha_j1 == 0) {
                p1 = (p1 + 1) % NUM_PODERES;
            } else {
                c1 = (c1 + 1) % NUM_CORES_CUSTOM;
            }
        }

        /* Controles J2 na tela de configuracao */
        if (capturar_pulso_vk(TECLA_CIMA) || capturar_pulso_vk(TECLA_BAIXO)) {
            linha_j2 = 1 - linha_j2;
        } else if (capturar_pulso_vk(VK_LEFT)) {
            if (linha_j2 == 0) {
                p2 = (p2 + NUM_PODERES - 1) % NUM_PODERES;
            } else {
                c2 = (c2 + NUM_CORES_CUSTOM - 1) % NUM_CORES_CUSTOM;
            }
        } else if (capturar_pulso_vk(VK_RIGHT)) {
            if (linha_j2 == 0) {
                p2 = (p2 + 1) % NUM_PODERES;
            } else {
                c2 = (c2 + 1) % NUM_CORES_CUSTOM;
            }
        }

        /* Cor da bola */
        if (capturar_pulso_vk('Q')) {
            cb = (cb + NUM_CORES_CUSTOM - 1) % NUM_CORES_CUSTOM;
        } else if (capturar_pulso_vk('E') || capturar_pulso_vk(VK_TAB)) {
            cb = (cb + 1) % NUM_CORES_CUSTOM;
        }

        if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            *poder_j1 = (TipoPoder)p1;
            *poder_j2 = (TipoPoder)p2;
            *idx_cor_j1 = c1;
            *idx_cor_j2 = c2;
            *idx_cor_bola = cb;
            return 1;
        }
        if (capturar_pulso_vk(TECLA_ESC)) {
            return 0;
        }

        tela_aguardar_ms(16);
    }

    return 0;
}

static void exibir_instrucoes(Tela *tela) {
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 26, JANELA_LARGURA, 38, "CONTROLES E PODERES ESPECIAIS", 30, FW_BOLD, COR_DESTAQUE_MENU, 0);

        tela_desenhar_texto_px(80, 82, 800, 24, "Jogador 1: Mover [W / S]   |   Ativar Poder Carregado [E ou D]", 16, FW_NORMAL, PALETA_CORES[0].nucleo, -1);
        tela_desenhar_texto_px(80, 108, 800, 24, "Jogador 2: Mover [Cima / Baixo]   |   Ativar Poder [Seta Esq / Enter]", 16, FW_NORMAL, PALETA_CORES[1].nucleo, -1);
        tela_desenhar_texto_px(80, 134, 800, 24, "Carregamento: Faca 2 pontos seguidos para liberar a tecla especial.", 16, FW_BOLD, COR_PART_AMARELA, -1);

        /* Coluna Esquerda de Poderes */
        tela_desenhar_texto_px(80, 174, 390, 22, "- Super Bola: disparo veloz quebra-parede", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(80, 200, 390, 22, "- Parede Protetora: bloqueia ate 2 chutes", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(80, 226, 390, 22, "- Bola Dupla: solta uma 2a bola na arena", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(80, 252, 390, 22, "- Raio Desviador: muda o curso p/ o rival", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(80, 278, 390, 22, "- Escudo de Gol: evita 1 gol (1x por jogo)", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);
        tela_desenhar_texto_px(80, 304, 390, 22, "- Tempo Lento: reduz velocidade da bola", 15, FW_NORMAL, COR_BORDA_BRANCA, -1);

        /* Coluna Direita de Poderes */
        tela_desenhar_texto_px(500, 174, 390, 22, "- Portal Espacial: teleporta a bola", 15, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 200, 390, 22, "- Encolher Rival: diminui raquete inimiga", 15, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 226, 390, 22, "- Ima Magnetico: atrai bola p/ sua raquete", 15, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 252, 390, 22, "- Bola Flamejante: atravessa raquete 1x", 15, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 278, 390, 22, "- Invisibilidade: oculta a bola por 1s", 15, FW_NORMAL, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 304, 390, 22, "- Pausar: [P]   |   Menu: [ESC]", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);

        tela_desenhar_texto_px(0, 388, JANELA_LARGURA, 28, "Equipe: Samuel Moreira Alencar, Luidi e Savio", 17, FW_BOLD, COR_PART_AMARELA, 0);
        tela_desenhar_texto_px(0, 456, JANELA_LARGURA, 28, "Pressione ENTER ou ESC para voltar", 16, FW_NORMAL, COR_BORDA_BRANCA, 0);

        tela_renderizar();

        if (capturar_pulso_vk(TECLA_ENTER) ||
            capturar_pulso_vk(TECLA_ESPACO) ||
            capturar_pulso_vk(TECLA_ESC) ||
            capturar_pulso_vk('Q')) {
            return;
        }

        tela_aguardar_ms(16);
    }
}

int main(void) {
    Tela tela;
    int selecionado;
    int i;
    AcaoPosPartida acao;
    ModoJogo modo;
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    int idx_cor_j1;
    int idx_cor_j2;
    int idx_cor_bola;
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
    poder_j1 = PODER_BOLA_FLAMEJANTE;
    poder_j2 = PODER_PORTAL;
    idx_cor_j1 = 0;
    idx_cor_j2 = 1;
    idx_cor_bola = 2;
    limpar_pulsos_teclado();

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

        if (capturar_pulso_vk(TECLA_CIMA) || capturar_pulso_vk('W')) {
            selecionado = (selecionado + 5) % 6;
        } else if (capturar_pulso_vk(TECLA_BAIXO) || capturar_pulso_vk('S')) {
            selecionado = (selecionado + 1) % 6;
        } else if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            if (selecionado == 5) {
                break;
            }
            if (selecionado == 4) {
                exibir_instrucoes(&tela);
                limpar_pulsos_teclado();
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

            if (!exibir_configuracao_partida(&tela,
                                             modo,
                                             &poder_j1,
                                             &poder_j2,
                                             &idx_cor_j1,
                                             &idx_cor_j2,
                                             &idx_cor_bola)) {
                limpar_pulsos_teclado();
                continue;
            }

            do {
                acao = executar_partida(&tela,
                                        modo,
                                        poder_j1,
                                        poder_j2,
                                        idx_cor_j1,
                                        idx_cor_j2,
                                        idx_cor_bola);
            } while (acao == ACAO_REINICIAR);

            limpar_pulsos_teclado();
            if (acao == ACAO_SAIR) {
                break;
            }
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            break;
        }

        tela_aguardar_ms(16);
    }

    tela_encerrar();
    return 0;
}