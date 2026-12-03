/*
 * main.c - Jogo Pong Grafico Neon em Win32 GDI (ANSI C)
 *          Completo: Mouse UI, Tela Cheia (F11), Velocidade dinamica,
 *          Meta de gols configuravel, Opcoes desativaveis,
 *          Modo 4 Raquetes (1 em cada lateral) e Modo 4 Players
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

/* Cantoneiras do modo 4 raquetes (4 laterais) */
#define CANTO_4L_H_LARG 76.0
#define CANTO_4L_V_ALT 26.0

/* Parametros das raquetes, paredes e bolas */
#define RAQUETE_LARG 12.0
#define RAQUETE_ALT 86.0
#define RAQUETE_ALT_ENCOLHIDA 44.0
#define RAQUETE_ALT_GIGANTE 134.0
#define RAQUETE_VEL 7.2
#define RAQUETE_J1_X 42.0
#define RAQUETE_J2_X (JANELA_LARGURA - 42.0 - RAQUETE_LARG)

/* Raquetes horizontais (Topo = J3, Base = J4) */
#define RAQUETE_H_LARG 116.0
#define RAQUETE_H_ALT 12.0
#define RAQUETE_H_VEL 8.2
#define RAQUETE_J3_Y 32.0
#define RAQUETE_J4_Y (JANELA_ALTURA - 32.0 - RAQUETE_H_ALT)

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
#define BOLA_VEL_INFINITO_MAX 25.0
#define BOLA_VEL_SUPER 16.4
#define ANGULO_MAX_RAD 0.85

#define FRAME_ALVO_MS 16
#define MAX_ESTRELAS 75
#define MAX_PARTICULAS 260
#define MAX_BOLAS 3
#define MAX_OBSTACULOS 2
#define MAX_ITENS 2
#define MAX_REPLAY_FRAMES 140
#define RASTRO_MAX 12
#define NUM_CORES_CUSTOM 6
#define NUM_PODERES 12
#define NUM_REGRAS 8
#define NUM_OPCOES_GOLS 7
#define NUM_OPCOES_VEL 7

/* Paleta base do cenario */
#define COR_FUNDO_ESCURO CRIAR_COR(8, 8, 12)
#define COR_BORDA_BRANCA CRIAR_COR(245, 245, 240)
#define COR_FAIXA_ESQ CRIAR_COR(26, 108, 72)
#define COR_FAIXA_DIR CRIAR_COR(128, 22, 48)
#define COR_FAIXA_TOP CRIAR_COR(18, 85, 115)
#define COR_FAIXA_BOT CRIAR_COR(118, 98, 16)
#define COR_SUPER_NUCLEO CRIAR_COR(255, 255, 255)
#define COR_SUPER_FOGO CRIAR_COR(255, 95, 20)
#define COR_SUPER_CIANO CRIAR_COR(40, 235, 255)
#define COR_PAREDE_TRINCADA CRIAR_COR(255, 165, 35)
#define COR_PORTAL_A_NUCLEO CRIAR_COR(70, 240, 255)
#define COR_PORTAL_A_BRILHO CRIAR_COR(18, 95, 130)
#define COR_PORTAL_B_NUCLEO CRIAR_COR(215, 95, 255)
#define COR_PORTAL_B_BRILHO CRIAR_COR(95, 25, 135)
#define COR_OBSTACULO_NUCLEO CRIAR_COR(65, 210, 255)
#define COR_OBSTACULO_BRILHO CRIAR_COR(20, 75, 115)
#define COR_PART_AMARELA CRIAR_COR(255, 232, 55)
#define COR_PART_ROSA CRIAR_COR(255, 48, 118)
#define COR_PART_CIANO CRIAR_COR(55, 235, 255)
#define COR_PART_ROXA CRIAR_COR(200, 90, 255)
#define COR_PART_VERDE CRIAR_COR(80, 255, 145)
#define COR_TEXTO_SUAVE CRIAR_COR(150, 160, 175)
#define COR_DESTAQUE_MENU CRIAR_COR(75, 255, 168)
#define COR_CARTAO_FUNDO CRIAR_COR(15, 18, 26)
#define COR_BOTAO_HOVER CRIAR_COR(26, 34, 48)

typedef enum {
    MODO_CPU_FACIL = 0,
    MODO_CPU_MEDIO = 1,
    MODO_CPU_DIFICIL = 2,
    MODO_2_JOGADORES = 3,
    MODO_4_RAQUETES_CPU = 4,
    MODO_4_PLAYERS = 5
} ModoJogo;

typedef enum {
    REGRA_CLASSICO = 0,
    REGRA_PRIMEIRO_10 = 1,
    REGRA_SOBREVIVENCIA = 2,
    REGRA_SEM_HABILIDADES = 3,
    REGRA_CAOS = 4,
    REGRA_BOLA_MULTIPLA = 5,
    REGRA_MORTE_SUBITA = 6,
    REGRA_INFINITO = 7
} RegraPartida;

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
    BOLA_ESP_NORMAL = 0,
    BOLA_ESP_ZIGZAG = 1,
    BOLA_ESP_TURBO = 2,
    BOLA_ESP_FANTASMA = 3
} TipoBolaEspecial;

typedef enum {
    ITEM_RAQUETE_GRANDE = 0,
    ITEM_CARGA_PODER = 1,
    ITEM_ESCUDO_RAPIDO = 2,
    ITEM_BOLA_EXTRA = 3,
    ITEM_IMPULSO_VELOZ = 4
} TipoItemCampo;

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
    ModoJogo modo;
    RegraPartida regra;
    int meta_gols;
    int velocidade_pct;
    int obstaculos_ativo;
    int bolas_especiais_ativo;
    int powerups_campo_ativo;
    int replay_ativo;
    int jogador_cpu[4];
    TipoPoder poder_j[4];
    int cor_j[4];
    int idx_cor_bola;
} ConfigPartida;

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
    int ativo;
    double x;
    double y;
    double largura;
    double altura;
    double vy;
    int flash;
} Obstaculo;

typedef struct {
    int ativo;
    TipoItemCampo tipo;
    double x;
    double y;
    double tamanho;
    int timer_vida;
} ItemCampo;

typedef struct {
    int ativa;
    double x;
    double y;
    double vx;
    double vy;
    double velocidade;
    double spin;
    TipoBolaEspecial especial;
    int fase_especial;
    int ultimo_rebatedor;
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
    float j1_y;
    float j1_alt;
    float j2_y;
    float j2_alt;
    float j3_x;
    float j4_x;
    int bola_ativa[MAX_BOLAS];
    float bola_x[MAX_BOLAS];
    float bola_y[MAX_BOLAS];
    int bola_super[MAX_BOLAS];
    int bola_esp[MAX_BOLAS];
    int pontos_j1;
    int pontos_j2;
} FrameReplay;

typedef struct {
    ConfigPartida cfg;
    int modo_4_lados;
    char nomes[4][24];
    Raquete raquetes[4];
    double vel_raquete[4];
    int flash_raquete[4];
    int pontos[4];
    int sequencia[4];
    int combo[4];
    int maior_combo;
    int poder_pronto[4];
    Parede parede_j1;
    Parede parede_j2;
    Obstaculo obstaculos[MAX_OBSTACULOS];
    ItemCampo itens[MAX_ITENS];
    int timer_spawn_item;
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
    int timer_gigante_j1;
    int timer_gigante_j2;
    int timer_ima_j1;
    int timer_ima_j2;
    int timer_caos;
    Bola bolas[MAX_BOLAS];
    RaioVisual raio_fx;
    Estrela estrelas[MAX_ESTRELAS];
    Particula particulas[MAX_PARTICULAS];
    int rally_atual;
    int maior_rally;
    int total_rebatidas;
    int maior_vel_pct;
    unsigned long tempo_inicio_ms;
    unsigned long tempo_decorrido_ms;
    int provocacao_timer;
    int provocacao_jogador;
    char provocacao_texto[24];
    int banner_timer;
    CorRGB banner_cor;
    char banner_texto[72];
} EstadoPartida;

static const OpcaoCor PALETA_CORES[NUM_CORES_CUSTOM] = {
    { "VERDE NEON",   CRIAR_COR(75, 255, 168),  CRIAR_COR(22, 115, 72) },
    { "ROSA NEON",    CRIAR_COR(255, 24, 82),   CRIAR_COR(125, 18, 45) },
    { "CIANO",        CRIAR_COR(40, 235, 255),  CRIAR_COR(18, 95, 120) },
    { "AMARELO",      CRIAR_COR(255, 238, 28),  CRIAR_COR(120, 105, 12) },
    { "ROXO PLASMA",  CRIAR_COR(195, 85, 255),  CRIAR_COR(85, 28, 125) },
    { "BRANCO PURO",  CRIAR_COR(245, 245, 240), CRIAR_COR(95, 100, 110) }
};

static const int OPCOES_GOLS[NUM_OPCOES_GOLS] = { 1, 3, 5, 7, 10, 15, 20 };
static const int OPCOES_VEL[NUM_OPCOES_VEL] = { 50, 75, 100, 125, 150, 175, 200 };

static unsigned char g_pulso_anterior[256];
static FrameReplay g_replay_buffer[MAX_REPLAY_FRAMES];
static int g_replay_head = 0;
static int g_replay_count = 0;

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

static int mouse_sobre(int x, int y, int w, int h) {
    int mx;
    int my;
    mx = tela_mouse_x();
    my = tela_mouse_y();
    return (mx >= x && mx <= x + w && my >= y && my <= y + h);
}

static int desenhar_botao_ui(int x,
                            int y,
                            int w,
                            int h,
                            const char *texto,
                            int tam_fonte,
                            CorRGB cor_borda,
                            CorRGB cor_texto,
                            int ativo_destaque) {
    int hover;
    CorRGB fundo;
    CorRGB borda;

    hover = mouse_sobre(x, y, w, h);
    fundo = (hover || ativo_destaque) ? COR_BOTAO_HOVER : COR_CARTAO_FUNDO;
    borda = hover ? COR_PART_AMARELA : cor_borda;

    tela_desenhar_bloco_brilho(x, y, w, h, fundo, borda, hover ? 2 : 1);
    tela_desenhar_texto_px(x,
                           y,
                           w,
                           h,
                           texto,
                           tam_fonte,
                           FW_BOLD,
                           hover ? COR_PART_AMARELA : cor_texto,
                           0);
    return hover;
}

static int eh_modo_4_lados(ModoJogo modo) {
    return (modo == MODO_4_RAQUETES_CPU || modo == MODO_4_PLAYERS);
}

static void limpar_replay(void) {
    g_replay_head = 0;
    g_replay_count = 0;
}

static void gravar_frame_replay(const EstadoPartida *estado) {
    FrameReplay *f;
    int i;

    f = &g_replay_buffer[g_replay_head];
    f->j1_y = (float)estado->raquetes[0].y;
    f->j1_alt = (float)estado->raquetes[0].altura;
    f->j2_y = (float)estado->raquetes[1].y;
    f->j2_alt = (float)estado->raquetes[1].altura;
    f->j3_x = (float)estado->raquetes[2].x;
    f->j4_x = (float)estado->raquetes[3].x;
    f->pontos_j1 = estado->pontos[0];
    f->pontos_j2 = estado->pontos[1];

    for (i = 0; i < MAX_BOLAS; i++) {
        f->bola_ativa[i] = estado->bolas[i].ativa;
        f->bola_x[i] = (float)estado->bolas[i].x;
        f->bola_y[i] = (float)estado->bolas[i].y;
        f->bola_super[i] = estado->bolas[i].super_ativa;
        f->bola_esp[i] = (int)estado->bolas[i].especial;
    }

    g_replay_head = (g_replay_head + 1) % MAX_REPLAY_FRAMES;
    if (g_replay_count < MAX_REPLAY_FRAMES) {
        g_replay_count++;
    }
}

static const char *obter_nome_regra(RegraPartida regra) {
    if (regra == REGRA_PRIMEIRO_10) {
        return "PRIMEIRO A 10";
    }
    if (regra == REGRA_SOBREVIVENCIA) {
        return "SOBREVIVENCIA";
    }
    if (regra == REGRA_SEM_HABILIDADES) {
        return "SEM HABILIDADES";
    }
    if (regra == REGRA_CAOS) {
        return "CAOS";
    }
    if (regra == REGRA_BOLA_MULTIPLA) {
        return "BOLA MULTIPLA";
    }
    if (regra == REGRA_MORTE_SUBITA) {
        return "MORTE SUBITA";
    }
    if (regra == REGRA_INFINITO) {
        return "INFINITO";
    }
    return "CLASSICO";
}

static const char *obter_nome_poder(TipoPoder poder) {
    if (poder == PODER_SUPER_BOLA) {
        return "SUPER BOLA";
    }
    if (poder == PODER_PAREDE) {
        return "PAREDE";
    }
    if (poder == PODER_BOLA_DUPLA) {
        return "BOLA DUPLA";
    }
    if (poder == PODER_RAIO) {
        return "RAIO";
    }
    if (poder == PODER_ESCUDO) {
        return "ESCUDO";
    }
    if (poder == PODER_TEMPO_LENTO) {
        return "TEMPO LENTO";
    }
    if (poder == PODER_PORTAL) {
        return "PORTAL";
    }
    if (poder == PODER_ENCOLHER) {
        return "ENCOLHER";
    }
    if (poder == PODER_IMA) {
        return "IMA";
    }
    if (poder == PODER_BOLA_FLAMEJANTE) {
        return "FLAMEJANTE";
    }
    if (poder == PODER_INVISIBILIDADE) {
        return "INVISIVEL";
    }
    return "NENHUM";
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
    estado->banner_timer = 105;
}

static void iniciar_provocacao(EstadoPartida *estado, int jogador_idx) {
    const char *frases[6] = {
        "RECEBA!",
        "NA GAVETA!",
        "FACIL DEMAIS!",
        "SEGURA ESSA!",
        "IMPARAVEL!",
        "GOOOLACO!"
    };

    if (jogador_idx < 0 || jogador_idx >= 4) {
        return;
    }

    estado->provocacao_jogador = jogador_idx;
    estado->provocacao_timer = 74;
    sprintf(estado->provocacao_texto, "%s", frases[rand() % 6]);

    disparar_anel_particulas(estado->particulas,
                             estado->raquetes[jogador_idx].x + (estado->raquetes[jogador_idx].largura / 2.0),
                             estado->raquetes[jogador_idx].y + (estado->raquetes[jogador_idx].altura / 2.0),
                             36,
                             4.4,
                             COR_PART_AMARELA);
}

static void lancar_bola_no_slot(Bola *bola, int direcao_x, double offset_y) {
    double angulo;
    int sinal_y;
    int i;

    bola->ativa = 1;
    bola->x = (JANELA_LARGURA / 2.0) - (BOLA_TAM / 2.0);
    bola->y = (JANELA_ALTURA / 2.0) - (BOLA_TAM / 2.0) + offset_y;
    if (bola->y < ARENA_TOP + 54.0) {
        bola->y = ARENA_TOP + 54.0;
    } else if (bola->y + BOLA_TAM > ARENA_BOTTOM - 54.0) {
        bola->y = ARENA_BOTTOM - BOLA_TAM - 54.0;
    }

    bola->spin = 0.0;
    bola->especial = BOLA_ESP_NORMAL;
    bola->fase_especial = 0;
    bola->ultimo_rebatedor = (direcao_x > 0) ? 0 : 1;
    bola->super_ativa = 0;
    bola->dono_super = -1;
    bola->flamejante_dono = -1;
    bola->timer_invisivel = 0;
    bola->cooldown_portal = 0;
    bola->velocidade = BOLA_VEL_INICIAL;

    angulo = ((double)(15 + (rand() % 22))) * 3.14159265 / 180.0;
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

static void ativar_parede_jogador(EstadoPartida *estado, int j_idx) {
    Parede *p;
    double py;
    int i;
    CorRGB cor_efeito;

    if (j_idx == 0) {
        p = &estado->parede_j1;
        p->x = PAREDE_J1_X;
        cor_efeito = estado->raquetes[0].cor_nucleo;
    } else {
        p = &estado->parede_j2;
        p->x = PAREDE_J2_X;
        cor_efeito = estado->raquetes[1].cor_nucleo;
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

static void executar_efeito_poder(EstadoPartida *estado,
                                  int j_idx,
                                  TipoPoder poder,
                                  int origem_caos) {
    int idx_bola;
    int dir_inimigo;
    Bola *b;
    Bola *b_extra;
    double angulo;
    double alvo_y;
    double dy;
    int i;
    CorRGB cor_jogador;
    char msg[72];

    if (poder == PODER_NENHUM) {
        return;
    }

    dir_inimigo = (j_idx == 0) ? 1 : -1;
    cor_jogador = estado->raquetes[j_idx].cor_nucleo;

    if (poder == PODER_PAREDE) {
        ativar_parede_jogador(estado, (j_idx == 0) ? 0 : 1);
        sprintf(msg, "%sPAREDE PROTETORA (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_ESCUDO) {
        if (j_idx == 0) {
            if (!origem_caos && estado->escudo_usado_j1) {
                return;
            }
            estado->escudo_ativo_j1 = 1;
            if (!origem_caos) {
                estado->escudo_usado_j1 = 1;
            }
        } else {
            if (!origem_caos && estado->escudo_usado_j2) {
                return;
            }
            estado->escudo_ativo_j2 = 1;
            if (!origem_caos) {
                estado->escudo_usado_j2 = 1;
            }
        }
        sprintf(msg, "%sESCUDO DE GOL (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_TEMPO_LENTO) {
        estado->timer_tempo_lento = 270;
        sprintf(msg, "%sTEMPO LENTO ATIVADO!", origem_caos ? "CAOS: " : "");
        definir_banner(estado, msg, COR_PART_CIANO);
        return;
    }

    if (poder == PODER_PORTAL) {
        estado->portal_timer = 420;
        estado->portal_a_x = (JANELA_LARGURA / 2.0) - 115.0 - (PORTAL_LARG / 2.0);
        estado->portal_a_y = ARENA_TOP + 54.0 + (double)(rand() % 55);
        estado->portal_b_x = (JANELA_LARGURA / 2.0) + 115.0 - (PORTAL_LARG / 2.0);
        estado->portal_b_y = ARENA_BOTTOM - 54.0 - PORTAL_ALT - (double)(rand() % 55);
        sprintf(msg, "%sPORTAL ESPACIAL ABERTO!", origem_caos ? "CAOS: " : "");
        definir_banner(estado, msg, COR_PORTAL_A_NUCLEO);
        return;
    }

    if (poder == PODER_ENCOLHER) {
        if (j_idx == 0) {
            estado->timer_encolher_j2 = 360;
        } else {
            estado->timer_encolher_j1 = 360;
        }
        sprintf(msg, "%sRAQUETE RIVAL ENCOLHIDA!", origem_caos ? "CAOS: " : "");
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_IMA) {
        if (j_idx == 0) {
            estado->timer_ima_j1 = 330;
        } else {
            estado->timer_ima_j2 = 330;
        }
        sprintf(msg, "%sIMA MAGNETICO (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, cor_jogador);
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
        b->dono_super = j_idx;
        b->ultimo_rebatedor = j_idx;
        b->spin = 0.0;
        b->velocidade = BOLA_VEL_SUPER;
        b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
        b->vy = b->velocidade * sin(angulo);
        sprintf(msg, "%sSUPER BOLA (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, COR_SUPER_FOGO);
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
        b_extra->spin = 0.0;
        b_extra->especial = BOLA_ESP_NORMAL;
        b_extra->fase_especial = 0;
        b_extra->ultimo_rebatedor = j_idx;
        b_extra->super_ativa = 0;
        b_extra->dono_super = -1;
        b_extra->flamejante_dono = -1;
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
        sprintf(msg, "%sBOLA EXTRA EM JOGO!", origem_caos ? "CAOS: " : "");
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_RAIO) {
        if (j_idx == 0) {
            alvo_y = (estado->raquetes[1].y + (estado->raquetes[1].altura / 2.0) < JANELA_ALTURA / 2.0)
                         ? (ARENA_BOTTOM - 58.0)
                         : (ARENA_TOP + 58.0);
            estado->raio_fx.x1 = estado->raquetes[0].x + estado->raquetes[0].largura;
            estado->raio_fx.y1 = estado->raquetes[0].y + (estado->raquetes[0].altura / 2.0);
            estado->flash_raquete[0] = 10;
        } else {
            alvo_y = (estado->raquetes[0].y + (estado->raquetes[0].altura / 2.0) < JANELA_ALTURA / 2.0)
                         ? (ARENA_BOTTOM - 58.0)
                         : (ARENA_TOP + 58.0);
            estado->raio_fx.x1 = estado->raquetes[1].x;
            estado->raio_fx.y1 = estado->raquetes[1].y + (estado->raquetes[1].altura / 2.0);
            estado->flash_raquete[1] = 10;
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

        b->ultimo_rebatedor = j_idx;
        b->velocidade += 2.6;
        if (b->velocidade > 15.2) {
            b->velocidade = 15.2;
        }
        b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
        b->vy = b->velocidade * sin(angulo);
        sprintf(msg, "%sRAIO DESVIADOR (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, COR_PART_CIANO);
        return;
    }

    if (poder == PODER_BOLA_FLAMEJANTE) {
        b->flamejante_dono = j_idx;
        b->ultimo_rebatedor = j_idx;
        if ((j_idx == 0 && b->vx < 0.0) || (j_idx == 1 && b->vx > 0.0)) {
            b->vx = -b->vx;
        }
        sprintf(msg, "%sBOLA FLAMEJANTE (J%d)!", origem_caos ? "CAOS: " : "", j_idx + 1);
        definir_banner(estado, msg, COR_SUPER_FOGO);
        return;
    }

    if (poder == PODER_INVISIBILIDADE) {
        b->timer_invisivel = 56;
        sprintf(msg, "%sBOLA INVISIVEL!", origem_caos ? "CAOS: " : "");
        definir_banner(estado, msg, COR_PART_ROXA);
    }
}

static void acionar_poder_jogador(EstadoPartida *estado, int j_idx) {
    if (j_idx < 0 || j_idx >= 4) {
        return;
    }
    if (estado->cfg.regra == REGRA_SEM_HABILIDADES) {
        return;
    }
    if (!estado->poder_pronto[j_idx] || estado->cfg.poder_j[j_idx] == PODER_NENHUM) {
        return;
    }
    if (estado->cfg.poder_j[j_idx] == PODER_BOLA_DUPLA && contar_bolas_ativas(estado) >= MAX_BOLAS) {
        return;
    }

    estado->poder_pronto[j_idx] = 0;
    estado->sequencia[j_idx] = 0;
    executar_efeito_poder(estado, j_idx, estado->cfg.poder_j[j_idx], 0);
}

static void inicializar_obstaculos(EstadoPartida *estado) {
    int i;

    for (i = 0; i < MAX_OBSTACULOS; i++) {
        estado->obstaculos[i].ativo = 0;
        estado->obstaculos[i].flash = 0;
    }

    if (!estado->cfg.obstaculos_ativo) {
        return;
    }

    estado->obstaculos[0].ativo = 1;
    estado->obstaculos[0].x = (JANELA_LARGURA / 2.0) - 54.0;
    estado->obstaculos[0].y = 148.0;
    estado->obstaculos[0].largura = 14.0;
    estado->obstaculos[0].altura = 64.0;
    estado->obstaculos[0].vy = 1.15;

    estado->obstaculos[1].ativo = 1;
    estado->obstaculos[1].x = (JANELA_LARGURA / 2.0) + 40.0;
    estado->obstaculos[1].y = 328.0;
    estado->obstaculos[1].largura = 14.0;
    estado->obstaculos[1].altura = 64.0;
    estado->obstaculos[1].vy = -1.15;
}

static void gerar_item_aleatorio(EstadoPartida *estado) {
    int i;
    ItemCampo *slot;

    if (!estado->cfg.powerups_campo_ativo || estado->cfg.regra == REGRA_SEM_HABILIDADES) {
        return;
    }

    slot = NULL;
    for (i = 0; i < MAX_ITENS; i++) {
        if (!estado->itens[i].ativo) {
            slot = &estado->itens[i];
            break;
        }
    }
    if (slot == NULL) {
        return;
    }

    slot->ativo = 1;
    slot->tipo = (TipoItemCampo)(rand() % 5);
    slot->tamanho = 24.0;
    slot->x = (JANELA_LARGURA / 2.0) - 130.0 + (double)(rand() % 236);
    slot->y = ARENA_TOP + 76.0 + (double)(rand() % (ARENA_BOTTOM - ARENA_TOP - 176));
    slot->timer_vida = 660;

    disparar_anel_particulas(estado->particulas,
                             slot->x + (slot->tamanho / 2.0),
                             slot->y + (slot->tamanho / 2.0),
                             22,
                             3.4,
                             COR_PART_AMARELA);
}

static void aplicar_item_coletado(EstadoPartida *estado,
                                  Bola *b,
                                  ItemCampo *item) {
    int coletor;
    Bola *b_extra;
    int i;
    double angulo;
    char msg[72];
    CorRGB cor_coletor;

    coletor = b->ultimo_rebatedor;
    if (coletor < 0 || coletor >= 4) {
        coletor = 0;
    }
    cor_coletor = estado->raquetes[coletor].cor_nucleo;

    disparar_anel_particulas(estado->particulas,
                             item->x + (item->tamanho / 2.0),
                             item->y + (item->tamanho / 2.0),
                             42,
                             4.8,
                             cor_coletor);

    if (item->tipo == ITEM_RAQUETE_GRANDE && !estado->modo_4_lados) {
        if (coletor == 0) {
            estado->timer_gigante_j1 = 420;
        } else {
            estado->timer_gigante_j2 = 420;
        }
        sprintf(msg, "ITEM J%d: RAQUETE GIGANTE!", coletor + 1);
        definir_banner(estado, msg, cor_coletor);
    } else if (item->tipo == ITEM_CARGA_PODER) {
        if (estado->cfg.poder_j[coletor] != PODER_NENHUM) {
            estado->poder_pronto[coletor] = 1;
            sprintf(msg, "ITEM J%d: PODER CARREGADO!", coletor + 1);
        } else {
            b->velocidade += 1.8;
            sprintf(msg, "ITEM J%d: IMPULSO DE ENERGIA!", coletor + 1);
        }
        definir_banner(estado, msg, COR_PART_AMARELA);
    } else if (item->tipo == ITEM_ESCUDO_RAPIDO && !estado->modo_4_lados) {
        if (coletor == 0) {
            estado->escudo_ativo_j1 = 1;
        } else {
            estado->escudo_ativo_j2 = 1;
        }
        sprintf(msg, "ITEM J%d: ESCUDO TEMPORARIO!", coletor + 1);
        definir_banner(estado, msg, COR_PART_CIANO);
    } else if (item->tipo == ITEM_BOLA_EXTRA) {
        b_extra = NULL;
        for (i = 0; i < MAX_BOLAS; i++) {
            if (!estado->bolas[i].ativa) {
                b_extra = &estado->bolas[i];
                break;
            }
        }
        if (b_extra != NULL) {
            b_extra->ativa = 1;
            b_extra->x = b->x;
            b_extra->y = b->y;
            b_extra->spin = 0.0;
            b_extra->especial = BOLA_ESP_NORMAL;
            b_extra->fase_especial = 0;
            b_extra->ultimo_rebatedor = coletor;
            b_extra->super_ativa = 0;
            b_extra->dono_super = -1;
            b_extra->flamejante_dono = -1;
            b_extra->timer_invisivel = 0;
            b_extra->cooldown_portal = 0;
            b_extra->velocidade = 8.4;
            angulo = 0.35;
            b_extra->vx = ((coletor == 0) ? 1.0 : -1.0) * b_extra->velocidade * cos(angulo);
            b_extra->vy = ((b->vy >= 0.0) ? -1.0 : 1.0) * b_extra->velocidade * sin(angulo);
            for (i = 0; i < RASTRO_MAX; i++) {
                b_extra->rastro_x[i] = b_extra->x;
                b_extra->rastro_y[i] = b_extra->y;
            }
            sprintf(msg, "ITEM J%d: BOLA EXTRA!", coletor + 1);
            definir_banner(estado, msg, COR_PART_VERDE);
        }
    } else {
        b->velocidade += 2.2;
        if (b->velocidade > BOLA_VEL_MAX) {
            b->velocidade = BOLA_VEL_MAX;
        }
        sprintf(msg, "ITEM J%d: TURBO NA BOLA!", coletor + 1);
        definir_banner(estado, msg, COR_SUPER_FOGO);
    }

    item->ativo = 0;
}

static void inicializar_partida(EstadoPartida *estado,
                                const ConfigPartida *cfg,
                                const char *nome_camp_j1,
                                const char *nome_camp_j2) {
    int i;
    double y_ini;
    double x_h_ini;

    estado->cfg = *cfg;
    estado->modo_4_lados = eh_modo_4_lados(cfg->modo);

    if (estado->cfg.regra == REGRA_SEM_HABILIDADES) {
        for (i = 0; i < 4; i++) {
            estado->cfg.poder_j[i] = PODER_NENHUM;
        }
    }

    if (nome_camp_j1 != NULL) {
        sprintf(estado->nomes[0], "%s", nome_camp_j1);
    } else {
        sprintf(estado->nomes[0], cfg->jogador_cpu[0] ? "CPU 1" : "JOGADOR 1");
    }

    if (nome_camp_j2 != NULL) {
        sprintf(estado->nomes[1], "%s", nome_camp_j2);
    } else if (!estado->modo_4_lados && cfg->modo != MODO_2_JOGADORES) {
        if (cfg->modo == MODO_CPU_FACIL) {
            sprintf(estado->nomes[1], "CPU (FACIL)");
        } else if (cfg->modo == MODO_CPU_MEDIO) {
            sprintf(estado->nomes[1], "CPU (MEDIO)");
        } else {
            sprintf(estado->nomes[1], "CPU (DIFICIL)");
        }
    } else {
        sprintf(estado->nomes[1], cfg->jogador_cpu[1] ? "CPU 2" : "JOGADOR 2");
    }

    sprintf(estado->nomes[2], cfg->jogador_cpu[2] ? "CPU 3 (TOPO)" : "JOGADOR 3");
    sprintf(estado->nomes[3], cfg->jogador_cpu[3] ? "CPU 4 (BASE)" : "JOGADOR 4");

    for (i = 0; i < 4; i++) {
        estado->pontos[i] = 0;
        estado->sequencia[i] = 0;
        estado->combo[i] = 0;
        estado->poder_pronto[i] = 0;
        estado->vel_raquete[i] = 0.0;
        estado->flash_raquete[i] = 0;
    }

    estado->maior_combo = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->total_rebatidas = 0;
    estado->maior_vel_pct = 100;
    estado->tempo_inicio_ms = tela_tempo_ms();
    estado->tempo_decorrido_ms = 0;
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
    estado->timer_gigante_j1 = 0;
    estado->timer_gigante_j2 = 0;
    estado->timer_ima_j1 = 0;
    estado->timer_ima_j2 = 0;
    estado->timer_caos = 180;
    estado->timer_spawn_item = 250;
    estado->provocacao_timer = 0;
    estado->provocacao_jogador = -1;
    estado->provocacao_texto[0] = '\0';
    estado->raio_fx.timer = 0;
    estado->banner_timer = 0;
    estado->banner_cor = COR_PART_AMARELA;
    estado->banner_texto[0] = '\0';

    y_ini = (JANELA_ALTURA / 2.0) - (RAQUETE_ALT / 2.0);
    x_h_ini = (JANELA_LARGURA / 2.0) - (RAQUETE_H_LARG / 2.0);

    tela_inicializar_raquete(&estado->raquetes[0],
                             RAQUETE_J1_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             PALETA_CORES[cfg->cor_j[0]].nucleo,
                             PALETA_CORES[cfg->cor_j[0]].brilho);
    tela_inicializar_raquete(&estado->raquetes[1],
                             RAQUETE_J2_X,
                             y_ini,
                             RAQUETE_LARG,
                             RAQUETE_ALT,
                             PALETA_CORES[cfg->cor_j[1]].nucleo,
                             PALETA_CORES[cfg->cor_j[1]].brilho);
    tela_inicializar_raquete(&estado->raquetes[2],
                             x_h_ini,
                             RAQUETE_J3_Y,
                             RAQUETE_H_LARG,
                             RAQUETE_H_ALT,
                             PALETA_CORES[cfg->cor_j[2]].nucleo,
                             PALETA_CORES[cfg->cor_j[2]].brilho);
    tela_inicializar_raquete(&estado->raquetes[3],
                             x_h_ini,
                             RAQUETE_J4_Y,
                             RAQUETE_H_LARG,
                             RAQUETE_H_ALT,
                             PALETA_CORES[cfg->cor_j[3]].nucleo,
                             PALETA_CORES[cfg->cor_j[3]].brilho);

    estado->parede_j1.ativa = 0;
    estado->parede_j1.vida = 0;
    estado->parede_j1.flash = 0;
    estado->parede_j2.ativa = 0;
    estado->parede_j2.vida = 0;
    estado->parede_j2.flash = 0;

    inicializar_obstaculos(estado);
    for (i = 0; i < MAX_ITENS; i++) {
        estado->itens[i].ativo = 0;
    }

    inicializar_estrelas(estado->estrelas);
    for (i = 0; i < MAX_PARTICULAS; i++) {
        estado->particulas[i].vida = 0;
    }

    for (i = 0; i < MAX_BOLAS; i++) {
        estado->bolas[i].ativa = 0;
    }

    limpar_replay();

    if (cfg->regra == REGRA_BOLA_MULTIPLA) {
        lancar_bola_no_slot(&estado->bolas[0], 1, -60.0);
        lancar_bola_no_slot(&estado->bolas[1], -1, 0.0);
        lancar_bola_no_slot(&estado->bolas[2], 1, 60.0);
        definir_banner(estado, "BOLA MULTIPLA: 3 BOLAS EM JOGO!", COR_PART_AMARELA);
    } else {
        lancar_bola_no_slot(&estado->bolas[0], (rand() % 2 == 0) ? 1 : -1, 0.0);
        if (estado->modo_4_lados) {
            definir_banner(estado, "ARENA 4 LATERAIS: PROTEJA SEU LADO!", COR_DESTAQUE_MENU);
        }
    }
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

static void desenhar_obstaculos_e_itens(const EstadoPartida *estado) {
    int i;
    int ox;
    int oy;
    int ow;
    int oh;
    CorRGB n_cor;
    CorRGB b_cor;
    const char *sigla;

    for (i = 0; i < MAX_OBSTACULOS; i++) {
        if (!estado->obstaculos[i].ativo) {
            continue;
        }
        ox = (int)(estado->obstaculos[i].x + 0.5);
        oy = (int)(estado->obstaculos[i].y + 0.5);
        ow = (int)(estado->obstaculos[i].largura + 0.5);
        oh = (int)(estado->obstaculos[i].altura + 0.5);

        if (estado->obstaculos[i].flash > 0) {
            n_cor = COR_BORDA_BRANCA;
            b_cor = COR_PART_AMARELA;
        } else {
            n_cor = COR_OBSTACULO_NUCLEO;
            b_cor = COR_OBSTACULO_BRILHO;
        }
        tela_desenhar_bloco_brilho(ox, oy, ow, oh, n_cor, b_cor, 3);
    }

    for (i = 0; i < MAX_ITENS; i++) {
        if (!estado->itens[i].ativo) {
            continue;
        }
        ox = (int)(estado->itens[i].x + 0.5);
        oy = (int)(estado->itens[i].y + 0.5);
        ow = (int)(estado->itens[i].tamanho + 0.5);

        if (estado->itens[i].tipo == ITEM_RAQUETE_GRANDE) {
            n_cor = COR_PART_VERDE;
            b_cor = CRIAR_COR(18, 95, 50);
            sigla = "+R";
        } else if (estado->itens[i].tipo == ITEM_CARGA_PODER) {
            n_cor = COR_PART_AMARELA;
            b_cor = CRIAR_COR(110, 95, 12);
            sigla = "PW";
        } else if (estado->itens[i].tipo == ITEM_ESCUDO_RAPIDO) {
            n_cor = COR_PART_CIANO;
            b_cor = CRIAR_COR(18, 90, 120);
            sigla = "ES";
        } else if (estado->itens[i].tipo == ITEM_BOLA_EXTRA) {
            n_cor = COR_PART_ROXA;
            b_cor = CRIAR_COR(90, 25, 125);
            sigla = "2X";
        } else {
            n_cor = COR_SUPER_FOGO;
            b_cor = CRIAR_COR(125, 42, 10);
            sigla = ">>";
        }

        tela_desenhar_bloco_brilho(ox, oy, ow, ow, COR_CARTAO_FUNDO, n_cor, 3);
        tela_desenhar_texto_px(ox, oy, ow, ow, sigla, 12, FW_BOLD, n_cor, 0);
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

static void formatar_tempo(unsigned long ms, char *destino) {
    unsigned long total_seg;
    unsigned long min;
    unsigned long seg;
    unsigned long dec;

    total_seg = ms / 1000UL;
    min = total_seg / 60UL;
    seg = total_seg % 60UL;
    dec = (ms % 1000UL) / 100UL;
    sprintf(destino, "%02lu:%02lu.%lu", min, seg, dec);
}

static void desenhar_bordas_arena(int modo_4_lados) {
    tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
    tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

    if (!modo_4_lados) {
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
    } else {
        /* Gol superior (J3) e inferior (J4) com cantoneiras brancas */
        tela_desenhar_retangulo_px((int)CANTO_4L_H_LARG,
                                   0,
                                   JANELA_LARGURA - (int)(CANTO_4L_H_LARG * 2.0),
                                   BORDA_H_ALTURA,
                                   COR_FAIXA_TOP);
        tela_desenhar_retangulo_px((int)CANTO_4L_H_LARG,
                                   ARENA_BOTTOM,
                                   JANELA_LARGURA - (int)(CANTO_4L_H_LARG * 2.0),
                                   BORDA_H_ALTURA,
                                   COR_FAIXA_BOT);

        /* 4 Cantoneiras solidas */
        tela_desenhar_retangulo_px(0, 0, (int)CANTO_4L_H_LARG, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, 0, FAIXA_LATERAL_LARG, (int)CANTO_4L_V_ALT, COR_BORDA_BRANCA);

        tela_desenhar_retangulo_px(JANELA_LARGURA - (int)CANTO_4L_H_LARG, 0, (int)CANTO_4L_H_LARG, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(ARENA_RIGHT, 0, FAIXA_LATERAL_LARG, (int)CANTO_4L_V_ALT, COR_BORDA_BRANCA);

        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, (int)CANTO_4L_H_LARG, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM - (int)CANTO_4L_V_ALT, FAIXA_LATERAL_LARG, (int)CANTO_4L_V_ALT + BORDA_H_ALTURA, COR_BORDA_BRANCA);

        tela_desenhar_retangulo_px(JANELA_LARGURA - (int)CANTO_4L_H_LARG, ARENA_BOTTOM, (int)CANTO_4L_H_LARG, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_BOTTOM - (int)CANTO_4L_V_ALT, FAIXA_LATERAL_LARG, (int)CANTO_4L_V_ALT + BORDA_H_ALTURA, COR_BORDA_BRANCA);
    }
}

static void desenhar_cena_partida(const EstadoPartida *estado) {
    int i;
    int b_idx;
    int limite_rastro;
    int tam_rastro;
    int vel_pct;
    int centro_x;
    int mult1;
    int mult2;
    int bx_prov;
    int by_prov;
    int num_raq;
    double max_vel;
    char hud_rodape[140];
    char status_j1[80];
    char status_j2[80];
    char placar_4p[96];
    char combo_str1[48];
    char combo_str2[48];
    char texto_tempo[24];
    Raquete r_temp;
    CorRGB cor_bola_n;
    CorRGB cor_bola_b;
    CorRGB cor_rastro;
    int raio_bola;

    tela_limpar(COR_FUNDO_ESCURO);

    for (i = 0; i < MAX_ESTRELAS; i++) {
        tela_desenhar_retangulo_px(estado->estrelas[i].x,
                                   estado->estrelas[i].y,
                                   estado->estrelas[i].tam,
                                   estado->estrelas[i].tam,
                                   estado->estrelas[i].cor);
    }

    desenhar_bordas_arena(estado->modo_4_lados);

    tela_desenhar_linha_tracejada_v(JANELA_LARGURA / 2,
                                    ARENA_TOP + 54,
                                    ARENA_BOTTOM - 54,
                                    4,
                                    24,
                                    18,
                                    COR_BORDA_BRANCA);

    /* Placar */
    centro_x = JANELA_LARGURA / 2;
    if (estado->cfg.regra == REGRA_SOBREVIVENCIA) {
        formatar_tempo(estado->tempo_decorrido_ms, texto_tempo);
        tela_desenhar_texto_px(centro_x - 160,
                               50,
                               320,
                               66,
                               texto_tempo,
                               54,
                               FW_BOLD,
                               COR_PART_CIANO,
                               0);
    } else if (estado->modo_4_lados) {
        sprintf(placar_4p,
                "J1: %d   |   J2: %d   |   J3: %d   |   J4: %d",
                estado->pontos[0],
                estado->pontos[1],
                estado->pontos[2],
                estado->pontos[3]);
        tela_desenhar_bloco_brilho(centro_x - 240, 56, 480, 34, COR_CARTAO_FUNDO, COR_BORDA_BRANCA, 1);
        tela_desenhar_texto_px(centro_x - 240, 56, 480, 34, placar_4p, 18, FW_BOLD, COR_PART_AMARELA, 0);
    } else {
        tela_desenhar_placar_gigante(estado->pontos[0], estado->pontos[1]);
    }

    /* Indicador de Combo e Multiplicador */
    mult1 = 1 + (estado->combo[0] / 3);
    if (mult1 > 5) {
        mult1 = 5;
    }
    mult2 = 1 + (estado->combo[1] / 3);
    if (mult2 > 5) {
        mult2 = 5;
    }

    if (!estado->modo_4_lados) {
        if (estado->combo[0] >= 2) {
            sprintf(combo_str1, "COMBO %d (%dx)", estado->combo[0], mult1);
            tela_desenhar_texto_px(centro_x - 280,
                                   44,
                                   140,
                                   22,
                                   combo_str1,
                                   14,
                                   FW_BOLD,
                                   (mult1 >= 2) ? COR_PART_AMARELA : COR_PART_CIANO,
                                   1);
        }
        if (estado->combo[1] >= 2) {
            sprintf(combo_str2, "COMBO %d (%dx)", estado->combo[1], mult2);
            tela_desenhar_texto_px(centro_x + 140,
                                   44,
                                   140,
                                   22,
                                   combo_str2,
                                   14,
                                   FW_BOLD,
                                   (mult2 >= 2) ? COR_PART_AMARELA : COR_PART_CIANO,
                                   -1);
        }

        if (estado->cfg.regra == REGRA_SEM_HABILIDADES) {
            sprintf(status_j1, "%s: PURO", estado->nomes[0]);
            sprintf(status_j2, "%s: PURO", estado->nomes[1]);
        } else if (estado->cfg.regra == REGRA_CAOS) {
            sprintf(status_j1, "%s | CAOS", estado->nomes[0]);
            sprintf(status_j2, "%s | CAOS", estado->nomes[1]);
        } else {
            if (estado->cfg.poder_j[0] == PODER_NENHUM) {
                sprintf(status_j1, "%s: CLASSICO", estado->nomes[0]);
            } else if (estado->poder_pronto[0]) {
                sprintf(status_j1, "%s: %s PRONTO! [E]", estado->nomes[0], obter_nome_poder(estado->cfg.poder_j[0]));
            } else {
                sprintf(status_j1,
                        "%s: %s [%c .]",
                        estado->nomes[0],
                        obter_nome_poder(estado->cfg.poder_j[0]),
                        (estado->sequencia[0] >= 1) ? 'o' : '.');
            }

            if (estado->cfg.poder_j[1] == PODER_NENHUM) {
                sprintf(status_j2, "%s: CLASSICO", estado->nomes[1]);
            } else if (estado->poder_pronto[1]) {
                sprintf(status_j2, "%s: %s PRONTO!", estado->nomes[1], obter_nome_poder(estado->cfg.poder_j[1]));
            } else {
                sprintf(status_j2,
                        "%s: %s [%c .]",
                        estado->nomes[1],
                        obter_nome_poder(estado->cfg.poder_j[1]),
                        (estado->sequencia[1] >= 1) ? 'o' : '.');
            }
        }

        tela_desenhar_texto_px(centro_x - 380,
                               96,
                               330,
                               20,
                               status_j1,
                               13,
                               FW_BOLD,
                               estado->poder_pronto[0] ? COR_PART_AMARELA : estado->raquetes[0].cor_nucleo,
                               1);
        tela_desenhar_texto_px(centro_x + 50,
                               96,
                               330,
                               20,
                               status_j2,
                               13,
                               FW_BOLD,
                               estado->poder_pronto[1] ? COR_PART_AMARELA : estado->raquetes[1].cor_nucleo,
                               -1);
    }

    if (estado->banner_timer > 0) {
        tela_desenhar_bloco_brilho(centro_x - 245,
                                   124,
                                   490,
                                   34,
                                   CRIAR_COR(16, 20, 30),
                                   estado->banner_cor,
                                   2);
        tela_desenhar_texto_px(centro_x - 245,
                               124,
                               490,
                               34,
                               estado->banner_texto,
                               17,
                               FW_BOLD,
                               estado->banner_cor,
                               0);
    }

    if (estado->escudo_ativo_j1) {
        tela_desenhar_bloco_brilho((int)ESCUDO_J1_X,
                                   ARENA_TOP + 2,
                                   (int)ESCUDO_LARG,
                                   (ARENA_BOTTOM - ARENA_TOP) - 4,
                                   COR_BORDA_BRANCA,
                                   estado->raquetes[0].cor_nucleo,
                                   3);
    }
    if (estado->escudo_ativo_j2) {
        tela_desenhar_bloco_brilho((int)ESCUDO_J2_X,
                                   ARENA_TOP + 2,
                                   (int)ESCUDO_LARG,
                                   (ARENA_BOTTOM - ARENA_TOP) - 4,
                                   COR_BORDA_BRANCA,
                                   estado->raquetes[1].cor_nucleo,
                                   3);
    }

    desenhar_portais(estado);
    desenhar_obstaculos_e_itens(estado);
    desenhar_parede(&estado->parede_j1, estado->raquetes[0].cor_nucleo, estado->raquetes[0].cor_brilho);
    desenhar_parede(&estado->parede_j2, estado->raquetes[1].cor_nucleo, estado->raquetes[1].cor_brilho);
    desenhar_raio_visual(&estado->raio_fx);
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

        if (b->timer_invisivel > 0) {
            continue;
        }
        if (b->especial == BOLA_ESP_FANTASMA && (b->fase_especial % 46) < 16) {
            continue;
        }

        limite_rastro = (b->super_ativa || b->flamejante_dono >= 0) ? RASTRO_MAX : 8;
        if (b->super_ativa || b->flamejante_dono >= 0) {
            cor_rastro = COR_SUPER_FOGO;
        } else if (b->especial == BOLA_ESP_ZIGZAG) {
            cor_rastro = CRIAR_COR(22, 115, 58);
        } else if (b->especial == BOLA_ESP_TURBO) {
            cor_rastro = CRIAR_COR(135, 55, 14);
        } else if (b->especial == BOLA_ESP_FANTASMA) {
            cor_rastro = COR_PORTAL_B_BRILHO;
        } else if (fabs(b->spin) > 0.25) {
            cor_rastro = COR_PORTAL_A_BRILHO;
        } else {
            cor_rastro = PALETA_CORES[estado->cfg.idx_cor_bola].brilho;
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

        if (b->flamejante_dono >= 0) {
            cor_bola_n = COR_PART_AMARELA;
            cor_bola_b = COR_SUPER_FOGO;
            raio_bola = 6;
        } else if (b->super_ativa) {
            cor_bola_n = COR_SUPER_NUCLEO;
            cor_bola_b = (b->dono_super == 0) ? COR_SUPER_CIANO : COR_SUPER_FOGO;
            raio_bola = 6;
        } else if (b->especial == BOLA_ESP_ZIGZAG) {
            cor_bola_n = COR_PART_VERDE;
            cor_bola_b = COR_PART_AMARELA;
            raio_bola = 5;
        } else if (b->especial == BOLA_ESP_TURBO) {
            cor_bola_n = COR_BORDA_BRANCA;
            cor_bola_b = COR_SUPER_FOGO;
            raio_bola = 5;
        } else if (b->especial == BOLA_ESP_FANTASMA) {
            cor_bola_n = COR_PART_ROXA;
            cor_bola_b = COR_PART_CIANO;
            raio_bola = 5;
        } else {
            cor_bola_n = PALETA_CORES[estado->cfg.idx_cor_bola].nucleo;
            cor_bola_b = PALETA_CORES[estado->cfg.idx_cor_bola].brilho;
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

    /* Desenha 2 ou 4 raquetes */
    num_raq = estado->modo_4_lados ? 4 : 2;
    for (i = 0; i < num_raq; i++) {
        r_temp = estado->raquetes[i];
        if (estado->flash_raquete[i] > 0) {
            r_temp.cor_nucleo = COR_BORDA_BRANCA;
            r_temp.cor_brilho = estado->raquetes[i].cor_nucleo;
        }
        if (estado->provocacao_timer > 0 && estado->provocacao_jogador == i) {
            r_temp.cor_brilho = COR_PART_AMARELA;
        }
        tela_desenhar_raquete(&r_temp);
    }

    /* Balao de Provocacao */
    if (estado->provocacao_timer > 0 && estado->provocacao_jogador >= 0 && estado->provocacao_jogador < num_raq) {
        const Raquete *rp;
        rp = &estado->raquetes[estado->provocacao_jogador];
        if (estado->provocacao_jogador == 0) {
            bx_prov = (int)(rp->x + rp->largura + 14.0);
            by_prov = (int)(rp->y + (rp->altura / 2.0) - 15.0);
        } else if (estado->provocacao_jogador == 1) {
            bx_prov = (int)(rp->x - 144.0);
            by_prov = (int)(rp->y + (rp->altura / 2.0) - 15.0);
        } else if (estado->provocacao_jogador == 2) {
            bx_prov = (int)(rp->x + (rp->largura / 2.0) - 65.0);
            by_prov = (int)(rp->y + rp->altura + 12.0);
        } else {
            bx_prov = (int)(rp->x + (rp->largura / 2.0) - 65.0);
            by_prov = (int)(rp->y - 42.0);
        }
        if (bx_prov < 40) {
            bx_prov = 40;
        } else if (bx_prov > JANELA_LARGURA - 170) {
            bx_prov = JANELA_LARGURA - 170;
        }
        if (by_prov < 48) {
            by_prov = 48;
        } else if (by_prov > JANELA_ALTURA - 78) {
            by_prov = JANELA_ALTURA - 78;
        }
        tela_desenhar_bloco_brilho(bx_prov, by_prov, 130, 30, COR_CARTAO_FUNDO, COR_PART_AMARELA, 2);
        tela_desenhar_texto_px(bx_prov, by_prov, 130, 30, estado->provocacao_texto, 14, FW_BOLD, COR_PART_AMARELA, 0);
    }

    /* HUD rodape */
    vel_pct = (int)(((max_vel / BOLA_VEL_INICIAL) * (double)estado->cfg.velocidade_pct) + 0.5);
    if (estado->timer_tempo_lento > 0) {
        vel_pct = (int)((double)vel_pct * 0.52);
    }

    sprintf(hud_rodape,
            "%s (META %d)  |  VEL: %d%% (BASE %d%%)  |  [P] PAUSA/VEL  [F11] TELA CHEIA  [ESC] MENU",
            estado->modo_4_lados ? "4 LATERAIS" : obter_nome_regra(estado->cfg.regra),
            estado->cfg.meta_gols,
            vel_pct,
            estado->cfg.velocidade_pct);

    tela_desenhar_texto_px(0,
                           estado->modo_4_lados ? (ARENA_BOTTOM - 54) : (ARENA_BOTTOM - 26),
                           JANELA_LARGURA,
                           22,
                           hud_rodape,
                           12,
                           FW_NORMAL,
                           COR_TEXTO_SUAVE,
                           0);
}

static void exibir_replay(Tela *tela, const EstadoPartida *estado) {
    int total;
    int inicio_idx;
    int passo;
    int idx;
    int b_idx;
    int i;
    const FrameReplay *f;
    Raquete r1_rep;
    Raquete r2_rep;
    Raquete r3_rep;
    Raquete r4_rep;
    CorRGB cor_b_n;
    CorRGB cor_b_b;

    if (!estado->cfg.replay_ativo || g_replay_count < 35) {
        limpar_replay();
        return;
    }

    total = g_replay_count;
    inicio_idx = (g_replay_head - total + MAX_REPLAY_FRAMES) % MAX_REPLAY_FRAMES;

    r1_rep = estado->raquetes[0];
    r2_rep = estado->raquetes[1];
    r3_rep = estado->raquetes[2];
    r4_rep = estado->raquetes[3];
    limpar_pulsos_teclado();

    for (passo = 0; passo < total; passo += 2) {
        if (!tela_processar_eventos(tela)) {
            return;
        }
        if (capturar_pulso_vk(TECLA_ESPACO) ||
            capturar_pulso_vk(TECLA_ENTER) ||
            capturar_pulso_vk(TECLA_ESC) ||
            tela_mouse_clicou()) {
            break;
        }

        idx = (inicio_idx + passo) % MAX_REPLAY_FRAMES;
        f = &g_replay_buffer[idx];

        tela_limpar(COR_FUNDO_ESCURO);
        for (i = 0; i < MAX_ESTRELAS; i++) {
            tela_desenhar_retangulo_px(estado->estrelas[i].x,
                                       estado->estrelas[i].y,
                                       estado->estrelas[i].tam,
                                       estado->estrelas[i].tam,
                                       estado->estrelas[i].cor);
        }

        desenhar_bordas_arena(estado->modo_4_lados);
        tela_desenhar_linha_tracejada_v(JANELA_LARGURA / 2, ARENA_TOP + 54, ARENA_BOTTOM - 54, 4, 24, 18, COR_BORDA_BRANCA);

        if (!estado->modo_4_lados) {
            tela_desenhar_placar_gigante(f->pontos_j1, f->pontos_j2);
        }

        r1_rep.y = (double)f->j1_y;
        r1_rep.altura = (double)f->j1_alt;
        r2_rep.y = (double)f->j2_y;
        r2_rep.altura = (double)f->j2_alt;
        tela_desenhar_raquete(&r1_rep);
        tela_desenhar_raquete(&r2_rep);

        if (estado->modo_4_lados) {
            r3_rep.x = (double)f->j3_x;
            r4_rep.x = (double)f->j4_x;
            tela_desenhar_raquete(&r3_rep);
            tela_desenhar_raquete(&r4_rep);
        }

        for (b_idx = 0; b_idx < MAX_BOLAS; b_idx++) {
            if (!f->bola_ativa[b_idx]) {
                continue;
            }
            if (f->bola_super[b_idx]) {
                cor_b_n = COR_SUPER_NUCLEO;
                cor_b_b = COR_SUPER_FOGO;
            } else if (f->bola_esp[b_idx] == BOLA_ESP_ZIGZAG) {
                cor_b_n = COR_PART_VERDE;
                cor_b_b = COR_PART_AMARELA;
            } else if (f->bola_esp[b_idx] == BOLA_ESP_TURBO) {
                cor_b_n = COR_BORDA_BRANCA;
                cor_b_b = COR_SUPER_FOGO;
            } else {
                cor_b_n = PALETA_CORES[estado->cfg.idx_cor_bola].nucleo;
                cor_b_b = PALETA_CORES[estado->cfg.idx_cor_bola].brilho;
            }
            tela_desenhar_bloco_brilho((int)(f->bola_x[b_idx] + 0.5),
                                       (int)(f->bola_y[b_idx] + 0.5),
                                       (int)BOLA_TAM,
                                       (int)BOLA_TAM,
                                       cor_b_n,
                                       cor_b_b,
                                       4);
        }

        if (((passo / 8) % 2) == 0) {
            tela_desenhar_bloco_brilho(34, 48, 180, 30, CRIAR_COR(45, 12, 18), COR_PART_ROSA, 2);
            tela_desenhar_texto_px(34, 48, 180, 30, "●  REPLAY", 15, FW_BOLD, COR_BORDA_BRANCA, 0);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 54,
                               JANELA_LARGURA,
                               22,
                               "REPLAY DA JOGADA   |   [CLIQUE OU ESPACO] PULAR",
                               14,
                               FW_BOLD,
                               COR_PART_AMARELA,
                               0);

        tela_renderizar();
        tela_aguardar_ms(28);
    }

    limpar_replay();
    limpar_pulsos_teclado();
}

static void aplicar_rebote_vertical_raquete(EstadoPartida *estado,
                                            Bola *b,
                                            const Raquete *raquete,
                                            double vel_y_raquete,
                                            int rebatedor_idx,
                                            int nova_dir_x) {
    double centro_raq;
    double centro_bola;
    double rel;
    double angulo;
    double teto_vel;
    double inc_vel;
    int era_super;
    int combo_atual;

    centro_raq = raquete->y + (raquete->altura / 2.0);
    centro_bola = b->y + (BOLA_TAM / 2.0);
    rel = (centro_bola - centro_raq) / (raquete->altura / 2.0);
    if (rel < -1.0) {
        rel = -1.0;
    } else if (rel > 1.0) {
        rel = 1.0;
    }

    b->spin = (rel * 0.72) + (vel_y_raquete * 0.045);
    if (b->spin > 1.0) {
        b->spin = 1.0;
    } else if (b->spin < -1.0) {
        b->spin = -1.0;
    }

    b->ultimo_rebatedor = rebatedor_idx;
    estado->combo[rebatedor_idx]++;
    combo_atual = estado->combo[rebatedor_idx];
    if (combo_atual > estado->maior_combo) {
        estado->maior_combo = combo_atual;
    }
    if (estado->cfg.regra != REGRA_SEM_HABILIDADES &&
        combo_atual > 0 &&
        (combo_atual % 4 == 0) &&
        estado->cfg.poder_j[rebatedor_idx] != PODER_NENHUM &&
        !estado->poder_pronto[rebatedor_idx]) {
        estado->poder_pronto[rebatedor_idx] = 1;
        definir_banner(estado, "COMBO 4X: PODER CARREGADO!", COR_PART_AMARELA);
    }

    teto_vel = (estado->cfg.regra == REGRA_INFINITO) ? BOLA_VEL_INFINITO_MAX : BOLA_VEL_MAX;
    inc_vel = (estado->cfg.regra == REGRA_INFINITO) ? 0.65 : BOLA_VEL_INCREMENTO;

    era_super = b->super_ativa;
    if (era_super) {
        b->super_ativa = 0;
        b->velocidade = 11.4;
    } else if (b->velocidade < teto_vel) {
        b->velocidade += inc_vel;
        if (b->velocidade > teto_vel) {
            b->velocidade = teto_vel;
        }
    }

    angulo = rel * ANGULO_MAX_RAD;
    b->vx = (double)nova_dir_x * b->velocidade * cos(angulo);
    b->vy = b->velocidade * sin(angulo);

    estado->rally_atual++;
    estado->total_rebatidas++;
    if (estado->rally_atual > estado->maior_rally) {
        estado->maior_rally = estado->rally_atual;
    }

    if (estado->cfg.bolas_especiais_ativo &&
        estado->cfg.regra != REGRA_SEM_HABILIDADES &&
        b->especial == BOLA_ESP_NORMAL &&
        !b->super_ativa &&
        estado->rally_atual >= 3 &&
        (rand() % 4 == 0)) {
        b->especial = (TipoBolaEspecial)(1 + (rand() % 3));
        b->fase_especial = 0;
        if (b->especial == BOLA_ESP_ZIGZAG) {
            definir_banner(estado, "BOLA ESPECIAL: ZIGUE-ZAGUE!", COR_PART_VERDE);
        } else if (b->especial == BOLA_ESP_TURBO) {
            definir_banner(estado, "BOLA ESPECIAL: TURBO!", COR_SUPER_FOGO);
        } else {
            definir_banner(estado, "BOLA ESPECIAL: FANTASMA!", COR_PART_ROXA);
        }
    }

    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
                             era_super ? 56 : 34,
                             4.8,
                             PALETA_CORES[estado->cfg.idx_cor_bola].nucleo);
}

static void aplicar_rebote_horizontal_raquete(EstadoPartida *estado,
                                              Bola *b,
                                              const Raquete *raquete,
                                              double vel_x_raquete,
                                              int rebatedor_idx,
                                              int nova_dir_y) {
    double centro_raq;
    double centro_bola;
    double rel;
    double angulo;

    centro_raq = raquete->x + (raquete->largura / 2.0);
    centro_bola = b->x + (BOLA_TAM / 2.0);
    rel = (centro_bola - centro_raq) / (raquete->largura / 2.0);
    if (rel < -1.0) {
        rel = -1.0;
    } else if (rel > 1.0) {
        rel = 1.0;
    }

    b->spin = (rel * 0.55) + (vel_x_raquete * 0.03);
    b->ultimo_rebatedor = rebatedor_idx;
    estado->combo[rebatedor_idx]++;

    if (b->velocidade < BOLA_VEL_MAX) {
        b->velocidade += 0.45;
    }

    angulo = rel * ANGULO_MAX_RAD;
    b->vx = b->velocidade * sin(angulo);
    b->vy = (double)nova_dir_y * b->velocidade * cos(angulo);

    estado->rally_atual++;
    estado->total_rebatidas++;
    if (estado->rally_atual > estado->maior_rally) {
        estado->maior_rally = estado->rally_atual;
    }

    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
                             34,
                             4.6,
                             raquete->cor_nucleo);
}

static void mover_raquete_horizontal(Raquete *r, double dx, double min_x, double max_x) {
    r->x += dx;
    if (r->x < min_x) {
        r->x = min_x;
    } else if (r->x + r->largura > max_x) {
        r->x = max_x - r->largura;
    }
}

static void atualizar_cpus(EstadoPartida *estado) {
    double vel_cpu;
    double alvo;
    double centro;
    double antes;
    const Bola *alvo_bola;
    int i;
    int j;

    if (estado->cfg.modo == MODO_CPU_FACIL) {
        vel_cpu = 4.4;
    } else if (estado->cfg.modo == MODO_CPU_DIFICIL) {
        vel_cpu = 7.0;
    } else {
        vel_cpu = 5.8;
    }

    /* CPU Lado Esquerdo (J1) se configurado como CPU */
    if (estado->cfg.jogador_cpu[0]) {
        alvo_bola = NULL;
        for (i = 0; i < MAX_BOLAS; i++) {
            if (estado->bolas[i].ativa && estado->bolas[i].timer_invisivel <= 0) {
                if (alvo_bola == NULL || estado->bolas[i].x < alvo_bola->x) {
                    alvo_bola = &estado->bolas[i];
                }
            }
        }
        centro = estado->raquetes[0].y + (estado->raquetes[0].altura / 2.0);
        alvo = (alvo_bola != NULL && alvo_bola->vx < 0.0) ? (alvo_bola->y + BOLA_TAM / 2.0) : (JANELA_ALTURA / 2.0);
        antes = estado->raquetes[0].y;
        if (alvo < centro - 6.0) {
            tela_mover_raquete(&estado->raquetes[0], -vel_cpu, ARENA_TOP + 26.0, ARENA_BOTTOM - 26.0);
        } else if (alvo > centro + 6.0) {
            tela_mover_raquete(&estado->raquetes[0], vel_cpu, ARENA_TOP + 26.0, ARENA_BOTTOM - 26.0);
        }
        estado->vel_raquete[0] = estado->raquetes[0].y - antes;
    }

    /* CPU Lado Direito (J2) */
    if (estado->cfg.jogador_cpu[1]) {
        alvo_bola = NULL;
        for (i = 0; i < MAX_BOLAS; i++) {
            if (estado->bolas[i].ativa && estado->bolas[i].timer_invisivel <= 0) {
                if (alvo_bola == NULL || estado->bolas[i].x > alvo_bola->x) {
                    alvo_bola = &estado->bolas[i];
                }
            }
        }
        centro = estado->raquetes[1].y + (estado->raquetes[1].altura / 2.0);
        alvo = (alvo_bola != NULL && alvo_bola->vx > 0.0) ? (alvo_bola->y + BOLA_TAM / 2.0) : (JANELA_ALTURA / 2.0);
        antes = estado->raquetes[1].y;
        if (alvo < centro - 6.0) {
            tela_mover_raquete(&estado->raquetes[1], -vel_cpu, ARENA_TOP + 26.0, ARENA_BOTTOM - 26.0);
        } else if (alvo > centro + 6.0) {
            tela_mover_raquete(&estado->raquetes[1], vel_cpu, ARENA_TOP + 26.0, ARENA_BOTTOM - 26.0);
        }
        estado->vel_raquete[1] = estado->raquetes[1].y - antes;

        if (estado->poder_pronto[1]) {
            acionar_poder_jogador(estado, 1);
        }
    }

    /* CPUs Topo (J3) e Base (J4) no modo 4 laterais */
    if (estado->modo_4_lados) {
        for (j = 2; j < 4; j++) {
            if (!estado->cfg.jogador_cpu[j]) {
                continue;
            }
            alvo_bola = NULL;
            for (i = 0; i < MAX_BOLAS; i++) {
                if (estado->bolas[i].ativa && estado->bolas[i].timer_invisivel <= 0) {
                    if (alvo_bola == NULL ||
                        (j == 2 && estado->bolas[i].y < alvo_bola->y) ||
                        (j == 3 && estado->bolas[i].y > alvo_bola->y)) {
                        alvo_bola = &estado->bolas[i];
                    }
                }
            }
            centro = estado->raquetes[j].x + (estado->raquetes[j].largura / 2.0);
            if (alvo_bola != NULL && ((j == 2 && alvo_bola->vy < 0.0) || (j == 3 && alvo_bola->vy > 0.0))) {
                alvo = alvo_bola->x + (BOLA_TAM / 2.0);
            } else {
                alvo = JANELA_LARGURA / 2.0;
            }
            antes = estado->raquetes[j].x;
            if (alvo < centro - 8.0) {
                mover_raquete_horizontal(&estado->raquetes[j], -RAQUETE_H_VEL * 0.85, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
            } else if (alvo > centro + 8.0) {
                mover_raquete_horizontal(&estado->raquetes[j], RAQUETE_H_VEL * 0.85, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
            }
            estado->vel_raquete[j] = estado->raquetes[j].x - antes;
        }
    }
}

static void processar_colisao_parede(EstadoPartida *estado,
                                     Bola *b,
                                     Parede *parede,
                                     int nova_dir_x) {
    if (nova_dir_x > 0) {
        b->x = parede->x + parede->largura;
    } else {
        b->x = parede->x - BOLA_TAM;
    }

    b->vx = (double)nova_dir_x * fabs(b->vx);
    parede->flash = 8;

    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
                             22,
                             3.8,
                             COR_PAREDE_TRINCADA);

    if (b->super_ativa) {
        parede->vida = 0;
        b->super_ativa = 0;
        b->velocidade = 11.0;
        b->vx = (double)nova_dir_x * 10.2;
    } else {
        parede->vida--;
    }

    if (parede->vida <= 0) {
        parede->ativa = 0;
    }
}

static void resolver_colisao_obstaculo(EstadoPartida *estado, Bola *b, Obstaculo *obs) {
    double overlap_esq;
    double overlap_dir;
    double overlap_top;
    double overlap_bot;
    double min_x;
    double min_y;

    overlap_esq = (b->x + BOLA_TAM) - obs->x;
    overlap_dir = (obs->x + obs->largura) - b->x;
    overlap_top = (b->y + BOLA_TAM) - obs->y;
    overlap_bot = (obs->y + obs->altura) - b->y;

    min_x = (overlap_esq < overlap_dir) ? overlap_esq : overlap_dir;
    min_y = (overlap_top < overlap_bot) ? overlap_top : overlap_bot;

    if (min_x < min_y) {
        if (overlap_esq < overlap_dir) {
            b->x = obs->x - BOLA_TAM;
            b->vx = -fabs(b->vx);
        } else {
            b->x = obs->x + obs->largura;
            b->vx = fabs(b->vx);
        }
        b->vy += ((double)((rand() % 20) - 10)) * 0.12;
    } else {
        if (overlap_top < overlap_bot) {
            b->y = obs->y - BOLA_TAM;
            b->vy = -fabs(b->vy);
        } else {
            b->y = obs->y + obs->altura;
            b->vy = fabs(b->vy);
        }
    }

    obs->flash = 7;
    disparar_anel_particulas(estado->particulas,
                             b->x + (BOLA_TAM / 2.0),
                             b->y + (BOLA_TAM / 2.0),
                             26,
                             4.2,
                             COR_OBSTACULO_NUCLEO);
}

static int partida_terminou(const EstadoPartida *estado) {
    int i;
    int num_j;

    if (estado->cfg.regra == REGRA_SOBREVIVENCIA && !estado->modo_4_lados) {
        if (estado->cfg.modo == MODO_2_JOGADORES) {
            return (estado->pontos[0] >= 1 || estado->pontos[1] >= 1);
        }
        return (estado->pontos[1] >= 1);
    }

    num_j = estado->modo_4_lados ? 4 : 2;
    for (i = 0; i < num_j; i++) {
        if (estado->pontos[i] >= estado->cfg.meta_gols) {
            return 1;
        }
    }
    return 0;
}

static void registrar_ponto_arena(EstadoPartida *estado,
                                  const Bola *bola_gol,
                                  int lado_que_sofreu,
                                  double x_gol,
                                  double y_gol,
                                  int *solicitar_replay) {
    int pontuador;
    int jogada_destaque;
    int i;

    jogada_destaque = (estado->rally_atual >= 3 ||
                       bola_gol->super_ativa ||
                       bola_gol->especial != BOLA_ESP_NORMAL);

    if (!estado->modo_4_lados) {
        pontuador = (lado_que_sofreu == 0) ? 1 : 0;
    } else {
        pontuador = bola_gol->ultimo_rebatedor;
        if (pontuador < 0 || pontuador >= 4 || pontuador == lado_que_sofreu) {
            /* Gol contra: todos os outros 3 lados ganham 1 ponto */
            for (i = 0; i < 4; i++) {
                if (i != lado_que_sofreu) {
                    estado->pontos[i]++;
                }
            }
            estado->combo[lado_que_sofreu] = 0;
            estado->rally_atual = 0;
            disparar_anel_particulas(estado->particulas, x_gol, y_gol, 60, 6.0, COR_PART_ROSA);
            if (jogada_destaque && solicitar_replay != NULL) {
                *solicitar_replay = 1;
            }
            return;
        }
    }

    estado->pontos[pontuador]++;
    estado->sequencia[pontuador]++;
    estado->combo[lado_que_sofreu] = 0;
    estado->rally_atual = 0;

    disparar_anel_particulas(estado->particulas,
                             x_gol,
                             y_gol,
                             64,
                             6.2,
                             estado->raquetes[pontuador].cor_nucleo);

    iniciar_provocacao(estado, pontuador);

    if (!estado->modo_4_lados &&
        estado->cfg.regra != REGRA_SEM_HABILIDADES &&
        estado->cfg.regra != REGRA_CAOS &&
        estado->sequencia[pontuador] >= 2 &&
        estado->cfg.poder_j[pontuador] != PODER_NENHUM &&
        !estado->poder_pronto[pontuador]) {
        estado->poder_pronto[pontuador] = 1;
        definir_banner(estado, "PODER PRONTO!", COR_PART_AMARELA);
    }

    if (jogada_destaque && solicitar_replay != NULL) {
        *solicitar_replay = 1;
    }
}

static void atualizar_altura_raquete_dinamica(Raquete *raquete,
                                              int timer_encolher,
                                              int timer_gigante) {
    double alt_alvo;

    if (timer_encolher > 0) {
        alt_alvo = RAQUETE_ALT_ENCOLHIDA;
    } else if (timer_gigante > 0) {
        alt_alvo = RAQUETE_ALT_GIGANTE;
    } else {
        alt_alvo = RAQUETE_ALT;
    }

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

static void atualizar_bolas(EstadoPartida *estado, int *solicitar_replay) {
    int i;
    int b_idx;
    int sub;
    int num_sub;
    int alvo_bolas;
    double fator_vel;
    double vel_efetiva;
    double mag;
    TipoPoder poder_caos;
    Bola *b;

    for (i = 0; i < 4; i++) {
        if (estado->flash_raquete[i] > 0) {
            estado->flash_raquete[i]--;
        }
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
    if (estado->provocacao_timer > 0) {
        estado->provocacao_timer--;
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
    if (estado->timer_gigante_j1 > 0) {
        estado->timer_gigante_j1--;
    }
    if (estado->timer_gigante_j2 > 0) {
        estado->timer_gigante_j2--;
    }
    if (estado->timer_ima_j1 > 0) {
        estado->timer_ima_j1--;
    }
    if (estado->timer_ima_j2 > 0) {
        estado->timer_ima_j2--;
    }

    for (i = 0; i < MAX_OBSTACULOS; i++) {
        if (!estado->obstaculos[i].ativo) {
            continue;
        }
        if (estado->obstaculos[i].flash > 0) {
            estado->obstaculos[i].flash--;
        }
        estado->obstaculos[i].y += estado->obstaculos[i].vy;
        if (estado->obstaculos[i].y <= ARENA_TOP + 52.0) {
            estado->obstaculos[i].y = ARENA_TOP + 52.0;
            estado->obstaculos[i].vy = fabs(estado->obstaculos[i].vy);
        } else if (estado->obstaculos[i].y + estado->obstaculos[i].altura >= ARENA_BOTTOM - 52.0) {
            estado->obstaculos[i].y = ARENA_BOTTOM - 52.0 - estado->obstaculos[i].altura;
            estado->obstaculos[i].vy = -fabs(estado->obstaculos[i].vy);
        }
    }

    if (estado->cfg.powerups_campo_ativo && estado->cfg.regra != REGRA_SEM_HABILIDADES) {
        estado->timer_spawn_item--;
        if (estado->timer_spawn_item <= 0) {
            estado->timer_spawn_item = 360;
            gerar_item_aleatorio(estado);
        }
    }
    for (i = 0; i < MAX_ITENS; i++) {
        if (estado->itens[i].ativo) {
            estado->itens[i].timer_vida--;
            if (estado->itens[i].timer_vida <= 0) {
                estado->itens[i].ativo = 0;
            }
        }
    }

    if (estado->cfg.regra == REGRA_CAOS && !estado->modo_4_lados) {
        estado->timer_caos--;
        if (estado->timer_caos <= 0) {
            estado->timer_caos = 210;
            poder_caos = (TipoPoder)(1 + (rand() % (NUM_PODERES - 1)));
            executar_efeito_poder(estado, rand() % 2, poder_caos, 1);
        }
    }

    if (!estado->modo_4_lados) {
        atualizar_altura_raquete_dinamica(&estado->raquetes[0], estado->timer_encolher_j1, estado->timer_gigante_j1);
        atualizar_altura_raquete_dinamica(&estado->raquetes[1], estado->timer_encolher_j2, estado->timer_gigante_j2);
    }

    fator_vel = ((double)estado->cfg.velocidade_pct / 100.0) * ((estado->timer_tempo_lento > 0) ? 0.52 : 1.0);

    for (b_idx = 0; b_idx < MAX_BOLAS; b_idx++) {
        b = &estado->bolas[b_idx];
        if (!b->ativa) {
            continue;
        }

        b->fase_especial++;

        if (estado->cfg.regra == REGRA_INFINITO && b->velocidade < BOLA_VEL_INFINITO_MAX) {
            b->velocidade += 0.008;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
        }

        if (b->cooldown_portal > 0) {
            b->cooldown_portal--;
        }
        if (b->timer_invisivel > 0) {
            b->timer_invisivel--;
        }

        if (fabs(b->spin) > 0.05) {
            b->vy += b->spin * 0.042 * fator_vel;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
            b->spin *= 0.992;
        }

        vel_efetiva = fator_vel;
        if (estado->cfg.bolas_especiais_ativo) {
            if (b->especial == BOLA_ESP_ZIGZAG) {
                b->vy += sin((double)b->fase_especial * 0.24) * 0.48;
                mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
                if (mag > 0.1) {
                    b->vx = (b->vx / mag) * b->velocidade;
                    b->vy = (b->vy / mag) * b->velocidade;
                }
            } else if (b->especial == BOLA_ESP_TURBO) {
                if ((b->fase_especial % 40) < 18) {
                    vel_efetiva *= 1.35;
                }
            }
        }

        for (i = RASTRO_MAX - 1; i > 0; i--) {
            b->rastro_x[i] = b->rastro_x[i - 1];
            b->rastro_y[i] = b->rastro_y[i - 1];
        }
        b->rastro_x[0] = b->x;
        b->rastro_y[0] = b->y;

        num_sub = (b->velocidade * vel_efetiva > 10.5) ? 2 : 1;
        for (sub = 0; sub < num_sub && b->ativa; sub++) {
            b->x += (b->vx * vel_efetiva) / (double)num_sub;
            b->y += (b->vy * vel_efetiva) / (double)num_sub;

            /* Bordas superior/inferior ou Gol Superior/Inferior (Modo 4 Lados) */
            if (!estado->modo_4_lados) {
                if (b->y <= (double)ARENA_TOP) {
                    b->y = (double)ARENA_TOP;
                    b->vy = fabs(b->vy);
                } else if (b->y + BOLA_TAM >= (double)ARENA_BOTTOM) {
                    b->y = (double)ARENA_BOTTOM - BOLA_TAM;
                    b->vy = -fabs(b->vy);
                }
            } else {
                /* Topo (J3) */
                if (b->y <= (double)ARENA_TOP) {
                    if (b->x + BOLA_TAM <= CANTO_4L_H_LARG || b->x >= JANELA_LARGURA - CANTO_4L_H_LARG) {
                        b->y = (double)ARENA_TOP;
                        b->vy = fabs(b->vy);
                    } else {
                        b->ativa = 0;
                        registrar_ponto_arena(estado, b, 2, b->x + BOLA_TAM / 2.0, (double)ARENA_TOP + 10.0, solicitar_replay);
                        break;
                    }
                }
                /* Base (J4) */
                if (b->y + BOLA_TAM >= (double)ARENA_BOTTOM) {
                    if (b->x + BOLA_TAM <= CANTO_4L_H_LARG || b->x >= JANELA_LARGURA - CANTO_4L_H_LARG) {
                        b->y = (double)ARENA_BOTTOM - BOLA_TAM;
                        b->vy = -fabs(b->vy);
                    } else {
                        b->ativa = 0;
                        registrar_ponto_arena(estado, b, 3, b->x + BOLA_TAM / 2.0, (double)ARENA_BOTTOM - 10.0, solicitar_replay);
                        break;
                    }
                }
            }

            /* Coleta de itens */
            for (i = 0; i < MAX_ITENS; i++) {
                if (estado->itens[i].ativo &&
                    b->x <= estado->itens[i].x + estado->itens[i].tamanho &&
                    b->x + BOLA_TAM >= estado->itens[i].x &&
                    b->y + BOLA_TAM >= estado->itens[i].y &&
                    b->y <= estado->itens[i].y + estado->itens[i].tamanho) {
                    aplicar_item_coletado(estado, b, &estado->itens[i]);
                }
            }

            /* Obstaculos */
            for (i = 0; i < MAX_OBSTACULOS; i++) {
                if (estado->obstaculos[i].ativo &&
                    b->x <= estado->obstaculos[i].x + estado->obstaculos[i].largura &&
                    b->x + BOLA_TAM >= estado->obstaculos[i].x &&
                    b->y + BOLA_TAM >= estado->obstaculos[i].y &&
                    b->y <= estado->obstaculos[i].y + estado->obstaculos[i].altura) {
                    resolver_colisao_obstaculo(estado, b, &estado->obstaculos[i]);
                }
            }

            /* Portais */
            if (estado->portal_timer > 0 && b->cooldown_portal == 0) {
                if (b->x <= estado->portal_a_x + PORTAL_LARG &&
                    b->x + BOLA_TAM >= estado->portal_a_x &&
                    b->y + BOLA_TAM >= estado->portal_a_y &&
                    b->y <= estado->portal_a_y + PORTAL_ALT) {
                    b->x = estado->portal_b_x + (PORTAL_LARG / 2.0) - (BOLA_TAM / 2.0);
                    b->y = estado->portal_b_y + (PORTAL_ALT / 2.0) - (BOLA_TAM / 2.0);
                    b->cooldown_portal = 26;
                } else if (b->x <= estado->portal_b_x + PORTAL_LARG &&
                           b->x + BOLA_TAM >= estado->portal_b_x &&
                           b->y + BOLA_TAM >= estado->portal_b_y &&
                           b->y <= estado->portal_b_y + PORTAL_ALT) {
                    b->x = estado->portal_a_x + (PORTAL_LARG / 2.0) - (BOLA_TAM / 2.0);
                    b->y = estado->portal_a_y + (PORTAL_ALT / 2.0) - (BOLA_TAM / 2.0);
                    b->cooldown_portal = 26;
                }
            }

            /* Paredes Protetoras */
            if (estado->parede_j1.ativa &&
                b->vx < 0.0 &&
                b->x <= estado->parede_j1.x + estado->parede_j1.largura &&
                b->x + BOLA_TAM >= estado->parede_j1.x &&
                b->y + BOLA_TAM >= estado->parede_j1.y &&
                b->y <= estado->parede_j1.y + estado->parede_j1.altura) {
                processar_colisao_parede(estado, b, &estado->parede_j1, 1);
                break;
            }
            if (estado->parede_j2.ativa &&
                b->vx > 0.0 &&
                b->x + BOLA_TAM >= estado->parede_j2.x &&
                b->x <= estado->parede_j2.x + estado->parede_j2.largura &&
                b->y + BOLA_TAM >= estado->parede_j2.y &&
                b->y <= estado->parede_j2.y + estado->parede_j2.altura) {
                processar_colisao_parede(estado, b, &estado->parede_j2, -1);
                break;
            }

            /* Colisao Raquete 1 (Esquerda) */
            if (b->vx < 0.0 &&
                b->x <= estado->raquetes[0].x + estado->raquetes[0].largura &&
                b->x + BOLA_TAM >= estado->raquetes[0].x &&
                b->y + BOLA_TAM >= estado->raquetes[0].y &&
                b->y <= estado->raquetes[0].y + estado->raquetes[0].altura) {
                if (b->flamejante_dono == 1) {
                    b->flamejante_dono = -1;
                    estado->flash_raquete[0] = 8;
                } else {
                    b->x = estado->raquetes[0].x + estado->raquetes[0].largura;
                    estado->flash_raquete[0] = 5;
                    aplicar_rebote_vertical_raquete(estado, b, &estado->raquetes[0], estado->vel_raquete[0], 0, 1);
                    break;
                }
            }

            /* Colisao Raquete 2 (Direita) */
            if (b->vx > 0.0 &&
                b->x + BOLA_TAM >= estado->raquetes[1].x &&
                b->x <= estado->raquetes[1].x + estado->raquetes[1].largura &&
                b->y + BOLA_TAM >= estado->raquetes[1].y &&
                b->y <= estado->raquetes[1].y + estado->raquetes[1].altura) {
                if (b->flamejante_dono == 0) {
                    b->flamejante_dono = -1;
                    estado->flash_raquete[1] = 8;
                } else {
                    b->x = estado->raquetes[1].x - BOLA_TAM;
                    estado->flash_raquete[1] = 5;
                    aplicar_rebote_vertical_raquete(estado, b, &estado->raquetes[1], estado->vel_raquete[1], 1, -1);
                    break;
                }
            }

            /* Colisao Raquete 3 (Topo) e Raquete 4 (Base) no modo 4 laterais */
            if (estado->modo_4_lados) {
                if (b->vy < 0.0 &&
                    b->y <= estado->raquetes[2].y + estado->raquetes[2].altura &&
                    b->y + BOLA_TAM >= estado->raquetes[2].y &&
                    b->x + BOLA_TAM >= estado->raquetes[2].x &&
                    b->x <= estado->raquetes[2].x + estado->raquetes[2].largura) {
                    b->y = estado->raquetes[2].y + estado->raquetes[2].altura;
                    estado->flash_raquete[2] = 5;
                    aplicar_rebote_horizontal_raquete(estado, b, &estado->raquetes[2], estado->vel_raquete[2], 2, 1);
                    break;
                }
                if (b->vy > 0.0 &&
                    b->y + BOLA_TAM >= estado->raquetes[3].y &&
                    b->y <= estado->raquetes[3].y + estado->raquetes[3].altura &&
                    b->x + BOLA_TAM >= estado->raquetes[3].x &&
                    b->x <= estado->raquetes[3].x + estado->raquetes[3].largura) {
                    b->y = estado->raquetes[3].y - BOLA_TAM;
                    estado->flash_raquete[3] = 5;
                    aplicar_rebote_horizontal_raquete(estado, b, &estado->raquetes[3], estado->vel_raquete[3], 3, -1);
                    break;
                }
            }

            /* Escudos */
            if (estado->escudo_ativo_j1 && b->vx < 0.0 && b->x <= ESCUDO_J1_X + ESCUDO_LARG) {
                estado->escudo_ativo_j1 = 0;
                b->x = ESCUDO_J1_X + ESCUDO_LARG;
                b->vx = fabs(b->vx);
                break;
            }
            if (estado->escudo_ativo_j2 && b->vx > 0.0 && b->x + BOLA_TAM >= ESCUDO_J2_X) {
                estado->escudo_ativo_j2 = 0;
                b->x = ESCUDO_J2_X - BOLA_TAM;
                b->vx = -fabs(b->vx);
                break;
            }

            /* Gol Esquerda (J1 sofreu) */
            if (b->x <= (double)ARENA_LEFT) {
                if (estado->modo_4_lados &&
                    (b->y + BOLA_TAM <= CANTO_4L_V_ALT || b->y >= ARENA_BOTTOM - CANTO_4L_V_ALT)) {
                    b->x = (double)ARENA_LEFT;
                    b->vx = fabs(b->vx);
                } else {
                    b->ativa = 0;
                    registrar_ponto_arena(estado, b, 0, (double)ARENA_LEFT + 12.0, b->y + BOLA_TAM / 2.0, solicitar_replay);
                    break;
                }
            }

            /* Gol Direita (J2 sofreu) */
            if (b->x + BOLA_TAM >= (double)ARENA_RIGHT) {
                if (estado->modo_4_lados &&
                    (b->y + BOLA_TAM <= CANTO_4L_V_ALT || b->y >= ARENA_BOTTOM - CANTO_4L_V_ALT)) {
                    b->x = (double)ARENA_RIGHT - BOLA_TAM;
                    b->vx = -fabs(b->vx);
                } else {
                    b->ativa = 0;
                    registrar_ponto_arena(estado, b, 1, (double)ARENA_RIGHT - 12.0, b->y + BOLA_TAM / 2.0, solicitar_replay);
                    break;
                }
            }
        }
    }

    alvo_bolas = (estado->cfg.regra == REGRA_BOLA_MULTIPLA) ? MAX_BOLAS : 1;
    if (contar_bolas_ativas(estado) < alvo_bolas && !partida_terminou(estado)) {
        for (i = 0; i < MAX_BOLAS && contar_bolas_ativas(estado) < alvo_bolas; i++) {
            if (!estado->bolas[i].ativa) {
                lancar_bola_no_slot(&estado->bolas[i], (rand() % 2 == 0) ? 1 : -1, (double)((i - 1) * 50));
            }
        }
    }
}

/*
 * Tela de Pausa com ajuste ao vivo de velocidade, tela cheia e suporte ao mouse.
 */
static int exibir_pausa(Tela *tela, EstadoPartida *estado, int em_campeonato) {
    char buf_vel[48];
    int clicou;

    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        desenhar_cena_partida(estado);
        tela_desenhar_bloco_brilho(250, 120, 460, 290, CRIAR_COR(14, 17, 25), COR_BORDA_BRANCA, 2);
        tela_desenhar_texto_px(250, 134, 460, 34, "JOGO PAUSADO", 26, FW_BOLD, COR_PART_AMARELA, 0);

        /* Controle de velocidade durante a partida */
        sprintf(buf_vel, "VELOCIDADE: %d%%", estado->cfg.velocidade_pct);
        tela_desenhar_texto_px(270, 182, 230, 28, buf_vel, 16, FW_BOLD, COR_BORDA_BRANCA, -1);

        if (desenhar_botao_ui(515, 180, 42, 30, "-", 18, COR_PART_CIANO, COR_BORDA_BRANCA, 0) && clicou) {
            if (estado->cfg.velocidade_pct > 50) {
                estado->cfg.velocidade_pct -= 25;
            }
        }
        if (desenhar_botao_ui(567, 180, 42, 30, "+", 18, COR_PART_CIANO, COR_BORDA_BRANCA, 0) && clicou) {
            if (estado->cfg.velocidade_pct < 200) {
                estado->cfg.velocidade_pct += 25;
            }
        }

        if (desenhar_botao_ui(290, 224, 380, 32, "CONTINUAR PARTIDA  [P]", 15, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 0) && clicou) {
            limpar_pulsos_teclado();
            return 0;
        }
        if (desenhar_botao_ui(290,
                              264,
                              380,
                              32,
                              tela_esta_tela_cheia() ? "MODO JANELA  [F11]" : "TELA CHEIA  [F11]",
                              15,
                              COR_PART_CIANO,
                              COR_BORDA_BRANCA,
                              0) && clicou) {
            tela_alternar_tela_cheia();
        }
        if (!em_campeonato &&
            desenhar_botao_ui(290, 304, 380, 32, "REINICIAR PARTIDA  [R]", 15, COR_TEXTO_SUAVE, COR_BORDA_BRANCA, 0) && clicou) {
            return 1;
        }
        if (desenhar_botao_ui(290,
                              344,
                              380,
                              32,
                              em_campeonato ? "ABANDONAR TORNEIO  [ESC]" : "VOLTAR AO MENU  [ESC]",
                              15,
                              COR_PART_ROSA,
                              COR_BORDA_BRANCA,
                              0) && clicou) {
            return 2;
        }

        tela_renderizar();

        if (capturar_pulso_vk('A') || capturar_pulso_vk(VK_LEFT) || capturar_pulso_vk(VK_OEM_MINUS)) {
            if (estado->cfg.velocidade_pct > 50) {
                estado->cfg.velocidade_pct -= 25;
            }
        } else if (capturar_pulso_vk('D') || capturar_pulso_vk(VK_RIGHT) || capturar_pulso_vk(VK_OEM_PLUS)) {
            if (estado->cfg.velocidade_pct < 200) {
                estado->cfg.velocidade_pct += 25;
            }
        } else if (capturar_pulso_vk('P') || capturar_pulso_vk(TECLA_ESPACO)) {
            limpar_pulsos_teclado();
            return 0;
        } else if (!em_campeonato && capturar_pulso_vk('R')) {
            return 1;
        } else if (capturar_pulso_vk('Q') || capturar_pulso_vk(TECLA_ESC)) {
            return 2;
        }

        tela_aguardar_ms(16);
    }

    return 2;
}

static AcaoPosPartida exibir_fim_partida(Tela *tela, const EstadoPartida *estado) {
    int selecionado;
    int i;
    int clicou;
    int vencedor_idx;
    const char *opcoes[3] = {
        "Jogar Novamente",
        "Voltar ao Menu Principal",
        "Sair do Jogo"
    };
    char titulo[72];
    char resumo[108];
    char tempo_str[24];
    char linha[64];

    vencedor_idx = 0;
    for (i = 1; i < (estado->modo_4_lados ? 4 : 2); i++) {
        if (estado->pontos[i] > estado->pontos[vencedor_idx]) {
            vencedor_idx = i;
        }
    }

    if (estado->cfg.regra == REGRA_SOBREVIVENCIA && !estado->modo_4_lados) {
        formatar_tempo(estado->tempo_decorrido_ms, tempo_str);
        sprintf(titulo, "FIM DA SOBREVIVENCIA!");
        sprintf(resumo,
                "Tempo: %s   |   Defesas: %d   |   Maior Combo: %d",
                tempo_str,
                estado->total_rebatidas,
                estado->maior_combo);
    } else if (estado->modo_4_lados) {
        sprintf(titulo, "VITORIA DE %s!", estado->nomes[vencedor_idx]);
        sprintf(resumo,
                "Placar: J1 %d  |  J2 %d  |  J3 %d  |  J4 %d",
                estado->pontos[0],
                estado->pontos[1],
                estado->pontos[2],
                estado->pontos[3]);
    } else {
        sprintf(titulo, "VITORIA DE %s!", estado->nomes[vencedor_idx]);
        sprintf(resumo,
                "Placar: %d x %d   |   Maior Rally: %d   |   Maior Combo: %d",
                estado->pontos[0],
                estado->pontos[1],
                estado->maior_rally,
                estado->maior_combo);
    }

    selecionado = 0;
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 75, JANELA_LARGURA, 50, titulo, 36, FW_BOLD, COR_DESTAQUE_MENU, 0);
        tela_desenhar_texto_px(0, 140, JANELA_LARGURA, 32, resumo, 19, FW_NORMAL, COR_BORDA_BRANCA, 0);

        for (i = 0; i < 3; i++) {
            int bx;
            int by;
            bx = (JANELA_LARGURA / 2) - 210;
            by = 220 + (i * 54);
            if (mouse_sobre(bx, by, 420, 40)) {
                selecionado = i;
                if (clicou) {
                    if (i == 0) {
                        return ACAO_REINICIAR;
                    }
                    if (i == 1) {
                        return ACAO_MENU;
                    }
                    return ACAO_SAIR;
                }
            }
            sprintf(linha, "%s", opcoes[i]);
            desenhar_botao_ui(bx,
                              by,
                              420,
                              40,
                              linha,
                              20,
                              (i == selecionado) ? COR_PART_AMARELA : COR_TEXTO_SUAVE,
                              (i == selecionado) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                              (i == selecionado));
        }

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
                                       const ConfigPartida *cfg_inicial,
                                       const char *nome_camp_j1,
                                       const char *nome_camp_j2,
                                       int em_campeonato,
                                       int *vencedor_camp,
                                       int *placar1_camp,
                                       int *placar2_camp) {
    EstadoPartida estado;
    int acao_pausa;
    int solicitar_replay;
    double antes;
    unsigned long inicio_frame;
    unsigned long duracao;
    unsigned long pausa_inicio;

    inicializar_partida(&estado, cfg_inicial, nome_camp_j1, nome_camp_j2);
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        inicio_frame = tela_tempo_ms();
        estado.tempo_decorrido_ms = inicio_frame - estado.tempo_inicio_ms;
        solicitar_replay = 0;

        if (capturar_pulso_vk('P')) {
            pausa_inicio = tela_tempo_ms();
            acao_pausa = exibir_pausa(tela, &estado, em_campeonato);
            estado.tempo_inicio_ms += (tela_tempo_ms() - pausa_inicio);
            if (acao_pausa == 1) {
                inicializar_partida(&estado, cfg_inicial, nome_camp_j1, nome_camp_j2);
                limpar_pulsos_teclado();
            } else if (acao_pausa == 2) {
                return ACAO_MENU;
            }
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            if (estado.cfg.regra == REGRA_INFINITO && !em_campeonato) {
                return exibir_fim_partida(tela, &estado);
            }
            return ACAO_MENU;
        }

        /* Ativacao manual de poder especial */
        if (!estado.cfg.jogador_cpu[0] && (capturar_pulso_vk('E') || capturar_pulso_vk('D'))) {
            acionar_poder_jogador(&estado, 0);
        }
        if (!estado.cfg.jogador_cpu[1] && (capturar_pulso_vk(VK_LEFT) || capturar_pulso_vk(TECLA_ENTER))) {
            acionar_poder_jogador(&estado, 1);
        }

        /* Controles Jogador 1 (Esquerda: W / S) */
        if (!estado.cfg.jogador_cpu[0]) {
            antes = estado.raquetes[0].y;
            if (tela_tecla_pressionada('W')) {
                tela_mover_raquete(&estado.raquetes[0],
                                   -RAQUETE_VEL,
                                   estado.modo_4_lados ? (ARENA_TOP + 26.0) : ARENA_TOP,
                                   estado.modo_4_lados ? (ARENA_BOTTOM - 26.0) : ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada('S')) {
                tela_mover_raquete(&estado.raquetes[0],
                                   RAQUETE_VEL,
                                   estado.modo_4_lados ? (ARENA_TOP + 26.0) : ARENA_TOP,
                                   estado.modo_4_lados ? (ARENA_BOTTOM - 26.0) : ARENA_BOTTOM);
            }
            if (!estado.modo_4_lados && estado.cfg.modo != MODO_2_JOGADORES) {
                if (tela_tecla_pressionada(TECLA_CIMA)) {
                    tela_mover_raquete(&estado.raquetes[0], -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
                }
                if (tela_tecla_pressionada(TECLA_BAIXO)) {
                    tela_mover_raquete(&estado.raquetes[0], RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
                }
            }
            estado.vel_raquete[0] = estado.raquetes[0].y - antes;
        }

        /* Controles Jogador 2 (Direita: Setas Cima / Baixo) */
        if (!estado.cfg.jogador_cpu[1]) {
            antes = estado.raquetes[1].y;
            if (tela_tecla_pressionada(TECLA_CIMA)) {
                tela_mover_raquete(&estado.raquetes[1],
                                   -RAQUETE_VEL,
                                   estado.modo_4_lados ? (ARENA_TOP + 26.0) : ARENA_TOP,
                                   estado.modo_4_lados ? (ARENA_BOTTOM - 26.0) : ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada(TECLA_BAIXO)) {
                tela_mover_raquete(&estado.raquetes[1],
                                   RAQUETE_VEL,
                                   estado.modo_4_lados ? (ARENA_TOP + 26.0) : ARENA_TOP,
                                   estado.modo_4_lados ? (ARENA_BOTTOM - 26.0) : ARENA_BOTTOM);
            }
            estado.vel_raquete[1] = estado.raquetes[1].y - antes;
        }

        /* Controles Jogador 3 (Topo: J / L) e Jogador 4 (Base: F / H ou Numpad 4 / 6) */
        if (estado.modo_4_lados) {
            if (!estado.cfg.jogador_cpu[2]) {
                antes = estado.raquetes[2].x;
                if (tela_tecla_pressionada('J')) {
                    mover_raquete_horizontal(&estado.raquetes[2], -RAQUETE_H_VEL, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
                }
                if (tela_tecla_pressionada('L')) {
                    mover_raquete_horizontal(&estado.raquetes[2], RAQUETE_H_VEL, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
                }
                estado.vel_raquete[2] = estado.raquetes[2].x - antes;
            }
            if (!estado.cfg.jogador_cpu[3]) {
                antes = estado.raquetes[3].x;
                if (tela_tecla_pressionada('F') || tela_tecla_pressionada(VK_NUMPAD4)) {
                    mover_raquete_horizontal(&estado.raquetes[3], -RAQUETE_H_VEL, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
                }
                if (tela_tecla_pressionada('H') || tela_tecla_pressionada(VK_NUMPAD6)) {
                    mover_raquete_horizontal(&estado.raquetes[3], RAQUETE_H_VEL, ARENA_LEFT + CANTO_4L_H_LARG, ARENA_RIGHT - CANTO_4L_H_LARG);
                }
                estado.vel_raquete[3] = estado.raquetes[3].x - antes;
            }
        }

        atualizar_cpus(&estado);
        atualizar_bolas(&estado, &solicitar_replay);
        atualizar_particulas(estado.particulas);
        gravar_frame_replay(&estado);

        if (solicitar_replay && !em_campeonato) {
            pausa_inicio = tela_tempo_ms();
            exibir_replay(tela, &estado);
            estado.tempo_inicio_ms += (tela_tempo_ms() - pausa_inicio);
        }

        if (partida_terminou(&estado)) {
            if (em_campeonato) {
                if (placar1_camp != NULL) {
                    *placar1_camp = estado.pontos[0];
                }
                if (placar2_camp != NULL) {
                    *placar2_camp = estado.pontos[1];
                }
                if (vencedor_camp != NULL) {
                    *vencedor_camp = (estado.pontos[0] > estado.pontos[1]) ? 1 : 2;
                }
                return ACAO_MENU;
            }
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

static int indice_gols_atual(int meta) {
    int i;
    for (i = 0; i < NUM_OPCOES_GOLS; i++) {
        if (OPCOES_GOLS[i] == meta) {
            return i;
        }
    }
    return 3;
}

static int indice_vel_atual(int vel) {
    int i;
    for (i = 0; i < NUM_OPCOES_VEL; i++) {
        if (OPCOES_VEL[i] == vel) {
            return i;
        }
    }
    return 2;
}

/*
 * Tela pre-partida totalmente clicavel com mouse e teclado:
 * - Modo de jogo, Meta de gols, Velocidade, Tela cheia
 * - Toggles individuais para Obstaculos, Bolas Especiais, Power-ups e Replay
 * - Configuracao de 2 ou 4 jogadores (Humano/CPU, Poderes, Cores)
 */
static int exibir_configuracao_partida(Tela *tela, ConfigPartida *cfg) {
    int g_idx;
    int v_idx;
    int clicou;
    int i;
    int modo_4;
    char buf[72];

    modo_4 = eh_modo_4_lados(cfg->modo);
    g_idx = indice_gols_atual(cfg->meta_gols);
    v_idx = indice_vel_atual(cfg->velocidade_pct);

    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 14, JANELA_LARGURA, 30, "CONFIGURAR PARTIDA (CLIQUE OU TECLADO)", 23, FW_BOLD, COR_BORDA_BRANCA, 0);

        /* Botao Tela Cheia no topo direito */
        if (desenhar_botao_ui(785,
                              16,
                              145,
                              26,
                              tela_esta_tela_cheia() ? "JANELA [F11]" : "TELA CHEIA",
                              12,
                              COR_PART_CIANO,
                              COR_BORDA_BRANCA,
                              0) && clicou) {
            tela_alternar_tela_cheia();
        }

        /* Linha 1: Modo, Meta de Gols e Velocidade */
        sprintf(buf, "MODO: < %s >", obter_nome_regra(cfg->regra));
        if (desenhar_botao_ui(40, 50, 320, 34, buf, 15, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 0) && clicou) {
            cfg->regra = (RegraPartida)(((int)cfg->regra + 1) % NUM_REGRAS);
            if (cfg->regra == REGRA_PRIMEIRO_10) {
                cfg->meta_gols = 10;
            } else if (cfg->regra == REGRA_MORTE_SUBITA || cfg->regra == REGRA_SOBREVIVENCIA) {
                cfg->meta_gols = 1;
            } else if (cfg->regra == REGRA_CLASSICO) {
                cfg->meta_gols = 7;
            }
            g_idx = indice_gols_atual(cfg->meta_gols);
        }

        sprintf(buf, "GOLS: < %d >", cfg->meta_gols);
        if (desenhar_botao_ui(375, 50, 220, 34, buf, 16, COR_PART_AMARELA, COR_PART_AMARELA, 0) && clicou) {
            g_idx = (g_idx + 1) % NUM_OPCOES_GOLS;
            cfg->meta_gols = OPCOES_GOLS[g_idx];
        }

        sprintf(buf, "VELOCIDADE: < %d%% >", cfg->velocidade_pct);
        if (desenhar_botao_ui(610, 50, 310, 34, buf, 16, COR_PART_CIANO, COR_PART_CIANO, 0) && clicou) {
            v_idx = (v_idx + 1) % NUM_OPCOES_VEL;
            cfg->velocidade_pct = OPCOES_VEL[v_idx];
        }

        /* Linha 2: 4 Opcoes Desativaveis */
        sprintf(buf, "OBSTACULOS [O]: %s", cfg->obstaculos_ativo ? "ON" : "OFF");
        if (desenhar_botao_ui(40,
                              92,
                              210,
                              30,
                              buf,
                              13,
                              cfg->obstaculos_ativo ? COR_PART_VERDE : COR_PART_ROSA,
                              cfg->obstaculos_ativo ? COR_PART_VERDE : COR_TEXTO_SUAVE,
                              cfg->obstaculos_ativo) && clicou) {
            cfg->obstaculos_ativo = 1 - cfg->obstaculos_ativo;
        }

        sprintf(buf, "BOLAS ESP. [B]: %s", cfg->bolas_especiais_ativo ? "ON" : "OFF");
        if (desenhar_botao_ui(263,
                              92,
                              210,
                              30,
                              buf,
                              13,
                              cfg->bolas_especiais_ativo ? COR_PART_VERDE : COR_PART_ROSA,
                              cfg->bolas_especiais_ativo ? COR_PART_VERDE : COR_TEXTO_SUAVE,
                              cfg->bolas_especiais_ativo) && clicou) {
            cfg->bolas_especiais_ativo = 1 - cfg->bolas_especiais_ativo;
        }

        sprintf(buf, "POWER-UPS [I]: %s", cfg->powerups_campo_ativo ? "ON" : "OFF");
        if (desenhar_botao_ui(486,
                              92,
                              210,
                              30,
                              buf,
                              13,
                              cfg->powerups_campo_ativo ? COR_PART_VERDE : COR_PART_ROSA,
                              cfg->powerups_campo_ativo ? COR_PART_VERDE : COR_TEXTO_SUAVE,
                              cfg->powerups_campo_ativo) && clicou) {
            cfg->powerups_campo_ativo = 1 - cfg->powerups_campo_ativo;
        }

        sprintf(buf, "REPLAY [R]: %s", cfg->replay_ativo ? "ON" : "OFF");
        if (desenhar_botao_ui(710,
                              92,
                              210,
                              30,
                              buf,
                              13,
                              cfg->replay_ativo ? COR_PART_VERDE : COR_PART_ROSA,
                              cfg->replay_ativo ? COR_PART_VERDE : COR_TEXTO_SUAVE,
                              cfg->replay_ativo) && clicou) {
            cfg->replay_ativo = 1 - cfg->replay_ativo;
        }

        /* Cartoes dos Jogadores (2 ou 4) */
        if (!modo_4) {
            for (i = 0; i < 2; i++) {
                int cx;
                cx = (i == 0) ? 56 : 500;
                tela_desenhar_bloco_brilho(cx, 134, 404, 240, COR_CARTAO_FUNDO, PALETA_CORES[cfg->cor_j[i]].brilho, 2);
                tela_desenhar_texto_px(cx,
                                       142,
                                       404,
                                       26,
                                       (i == 0) ? "JOGADOR 1 (W / S)" : (cfg->modo == MODO_2_JOGADORES ? "JOGADOR 2 (SETAS)" : "CPU ADVERSARIA"),
                                       19,
                                       FW_BOLD,
                                       PALETA_CORES[cfg->cor_j[i]].nucleo,
                                       0);

                sprintf(buf, "PODER: < %s >", obter_nome_poder(cfg->poder_j[i]));
                if (desenhar_botao_ui(cx + 32, 182, 340, 34, buf, 15, COR_PART_AMARELA, COR_BORDA_BRANCA, 0) && clicou) {
                    cfg->poder_j[i] = (TipoPoder)(((int)cfg->poder_j[i] + 1) % NUM_PODERES);
                }

                sprintf(buf, "COR: < %s >", PALETA_CORES[cfg->cor_j[i]].nome);
                if (desenhar_botao_ui(cx + 32,
                                      228,
                                      340,
                                      34,
                                      buf,
                                      15,
                                      PALETA_CORES[cfg->cor_j[i]].nucleo,
                                      PALETA_CORES[cfg->cor_j[i]].nucleo,
                                      0) && clicou) {
                    cfg->cor_j[i] = (cfg->cor_j[i] + 1) % NUM_CORES_CUSTOM;
                }

                tela_desenhar_texto_px(cx,
                                       282,
                                       404,
                                       20,
                                       (i == 0) ? "Ativar poder: tecla [E]" : "Ativar poder: [Seta Esq]",
                                       13,
                                       FW_NORMAL,
                                       COR_TEXTO_SUAVE,
                                       0);
            }
        } else {
            const char *lados[4] = {
                "J1 ESQUERDA [W/S]",
                "J2 DIREITA [SETAS]",
                "J3 TOPO [J/L]",
                "J4 BASE [F/H]"
            };
            for (i = 0; i < 4; i++) {
                int cx;
                int cy;
                cx = (i % 2 == 0) ? 56 : 500;
                cy = (i < 2) ? 134 : 260;

                tela_desenhar_bloco_brilho(cx, cy, 404, 114, COR_CARTAO_FUNDO, PALETA_CORES[cfg->cor_j[i]].brilho, 2);
                tela_desenhar_texto_px(cx + 12,
                                       cy + 8,
                                       380,
                                       22,
                                       lados[i],
                                       15,
                                       FW_BOLD,
                                       PALETA_CORES[cfg->cor_j[i]].nucleo,
                                       0);

                sprintf(buf, "CONTROLE: %s", cfg->jogador_cpu[i] ? "CPU" : "HUMANO");
                if (desenhar_botao_ui(cx + 20,
                                      cy + 36,
                                      176,
                                      30,
                                      buf,
                                      13,
                                      cfg->jogador_cpu[i] ? COR_PART_CIANO : COR_PART_AMARELA,
                                      COR_BORDA_BRANCA,
                                      0) && clicou) {
                    cfg->jogador_cpu[i] = 1 - cfg->jogador_cpu[i];
                }

                sprintf(buf, "COR: %s", PALETA_CORES[cfg->cor_j[i]].nome);
                if (desenhar_botao_ui(cx + 206,
                                      cy + 36,
                                      178,
                                      30,
                                      buf,
                                      12,
                                      PALETA_CORES[cfg->cor_j[i]].nucleo,
                                      PALETA_CORES[cfg->cor_j[i]].nucleo,
                                      0) && clicou) {
                    cfg->cor_j[i] = (cfg->cor_j[i] + 1) % NUM_CORES_CUSTOM;
                }
            }
        }

        /* Cor da Bola + Botoes Voltar e Iniciar */
        sprintf(buf, "COR DA BOLA: < %s >", PALETA_CORES[cfg->idx_cor_bola].nome);
        if (desenhar_botao_ui(290,
                              386,
                              380,
                              32,
                              buf,
                              15,
                              PALETA_CORES[cfg->idx_cor_bola].nucleo,
                              PALETA_CORES[cfg->idx_cor_bola].nucleo,
                              0) && clicou) {
            cfg->idx_cor_bola = (cfg->idx_cor_bola + 1) % NUM_CORES_CUSTOM;
        }

        if (desenhar_botao_ui(180, 434, 240, 42, "VOLTAR  [ESC]", 17, COR_PART_ROSA, COR_BORDA_BRANCA, 0) && clicou) {
            return 0;
        }
        if (desenhar_botao_ui(460, 434, 320, 42, "INICIAR PARTIDA  [ENTER]", 18, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 1) && clicou) {
            return 1;
        }

        tela_renderizar();

        /* Atalhos de teclado complementares */
        if (capturar_pulso_vk(VK_TAB)) {
            cfg->regra = (RegraPartida)(((int)cfg->regra + 1) % NUM_REGRAS);
        } else if (capturar_pulso_vk('O')) {
            cfg->obstaculos_ativo = 1 - cfg->obstaculos_ativo;
        } else if (capturar_pulso_vk('B')) {
            cfg->bolas_especiais_ativo = 1 - cfg->bolas_especiais_ativo;
        } else if (capturar_pulso_vk('I')) {
            cfg->powerups_campo_ativo = 1 - cfg->powerups_campo_ativo;
        } else if (capturar_pulso_vk('R')) {
            cfg->replay_ativo = 1 - cfg->replay_ativo;
        } else if (capturar_pulso_vk(VK_OEM_MINUS)) {
            v_idx = (v_idx + NUM_OPCOES_VEL - 1) % NUM_OPCOES_VEL;
            cfg->velocidade_pct = OPCOES_VEL[v_idx];
        } else if (capturar_pulso_vk(VK_OEM_PLUS)) {
            v_idx = (v_idx + 1) % NUM_OPCOES_VEL;
            cfg->velocidade_pct = OPCOES_VEL[v_idx];
        } else if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            return 1;
        } else if (capturar_pulso_vk(TECLA_ESC)) {
            return 0;
        }

        tela_aguardar_ms(16);
    }

    return 0;
}

static void executar_campeonato(Tela *tela, const ConfigPartida *cfg_base) {
    int num_jogadores;
    int cursor;
    int i;
    int clicou;
    int e_cpu[8];
    int cor_jogador[8];
    char nomes[8][24];
    char linha[72];
    char titulo_rodada[48];
    int participantes[8];
    int qtd_rodada;
    int partida_idx;
    int p1;
    int p2;
    int vencedor_slot;
    int g1;
    int g2;
    int prox_participantes[4];
    int campeao;
    ConfigPartida cfg_match;
    AcaoPosPartida acao;

    num_jogadores = 4;
    cursor = 0;
    for (i = 0; i < 8; i++) {
        sprintf(nomes[i], "JOGADOR %d", i + 1);
        e_cpu[i] = (i >= 2) ? 1 : 0;
        cor_jogador[i] = i % NUM_CORES_CUSTOM;
    }

    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 22, JANELA_LARGURA, 34, "CAMPEONATO ELIMINATORIO", 28, FW_BOLD, COR_PART_AMARELA, 0);

        sprintf(linha, "FORMATO: < %d JOGADORES >", num_jogadores);
        if (desenhar_botao_ui(320, 62, 320, 32, linha, 17, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 0) && clicou) {
            num_jogadores = (num_jogadores == 4) ? 8 : 4;
            if (cursor >= num_jogadores) {
                cursor = 0;
            }
        }

        for (i = 0; i < num_jogadores; i++) {
            int ry;
            ry = 104 + (i * 38);
            sprintf(linha,
                    "%s  [%s]  -  Cor: %s",
                    nomes[i],
                    e_cpu[i] ? "CPU" : "HUMANO",
                    PALETA_CORES[cor_jogador[i]].nome);
            if (desenhar_botao_ui(200,
                                  ry,
                                  430,
                                  32,
                                  linha,
                                  15,
                                  (i == cursor) ? COR_PART_AMARELA : PALETA_CORES[cor_jogador[i]].nucleo,
                                  PALETA_CORES[cor_jogador[i]].nucleo,
                                  (i == cursor)) && clicou) {
                cursor = i;
                e_cpu[i] = 1 - e_cpu[i];
            }
            if (desenhar_botao_ui(642, ry, 118, 32, "COR", 14, COR_PART_CIANO, COR_BORDA_BRANCA, 0) && clicou) {
                cor_jogador[i] = (cor_jogador[i] + 1) % NUM_CORES_CUSTOM;
            }
        }

        if (desenhar_botao_ui(220, 434, 220, 40, "VOLTAR [ESC]", 16, COR_PART_ROSA, COR_BORDA_BRANCA, 0) && clicou) {
            return;
        }
        if (desenhar_botao_ui(470, 434, 270, 40, "INICIAR TORNEIO [ENTER]", 16, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 1) && clicou) {
            break;
        }

        tela_renderizar();

        if (capturar_pulso_vk('A') || capturar_pulso_vk('D')) {
            num_jogadores = (num_jogadores == 4) ? 8 : 4;
        } else if (capturar_pulso_vk('W') || capturar_pulso_vk(TECLA_CIMA)) {
            cursor = (cursor + num_jogadores - 1) % num_jogadores;
        } else if (capturar_pulso_vk('S') || capturar_pulso_vk(TECLA_BAIXO)) {
            cursor = (cursor + 1) % num_jogadores;
        } else if (capturar_pulso_vk(TECLA_ESPACO)) {
            e_cpu[cursor] = 1 - e_cpu[cursor];
        } else if (capturar_pulso_vk('C')) {
            cor_jogador[cursor] = (cor_jogador[cursor] + 1) % NUM_CORES_CUSTOM;
        } else if (capturar_pulso_vk(TECLA_ENTER)) {
            break;
        } else if (capturar_pulso_vk(TECLA_ESC)) {
            return;
        }

        tela_aguardar_ms(16);
    }

    if (!tela->aberta) {
        return;
    }

    qtd_rodada = num_jogadores;
    for (i = 0; i < qtd_rodada; i++) {
        participantes[i] = i;
    }

    while (qtd_rodada > 1 && tela->aberta) {
        if (qtd_rodada == 8) {
            sprintf(titulo_rodada, "QUARTAS DE FINAL");
        } else if (qtd_rodada == 4) {
            sprintf(titulo_rodada, "SEMIFINAIS");
        } else {
            sprintf(titulo_rodada, "GRANDE FINAL");
        }

        for (partida_idx = 0; partida_idx < (qtd_rodada / 2); partida_idx++) {
            p1 = participantes[partida_idx * 2];
            p2 = participantes[(partida_idx * 2) + 1];

            limpar_pulsos_teclado();
            while (tela_processar_eventos(tela)) {
                clicou = tela_mouse_clicou();

                tela_limpar(COR_FUNDO_ESCURO);
                desenhar_bordas_arena(0);

                tela_desenhar_texto_px(0, 30, JANELA_LARGURA, 40, titulo_rodada, 32, FW_BOLD, COR_PART_AMARELA, 0);
                tela_desenhar_texto_px(0, 74, JANELA_LARGURA, 24, "Partidas eliminatorias - primeiro a 5 pontos avanca!", 16, FW_NORMAL, COR_TEXTO_SUAVE, 0);

                for (i = 0; i < (qtd_rodada / 2); i++) {
                    int idx_a;
                    int idx_b;
                    idx_a = participantes[i * 2];
                    idx_b = participantes[(i * 2) + 1];
                    sprintf(linha,
                            "JOGO %d:   %s (%s)   vs   %s (%s)",
                            i + 1,
                            nomes[idx_a],
                            e_cpu[idx_a] ? "CPU" : "P",
                            nomes[idx_b],
                            e_cpu[idx_b] ? "CPU" : "P");
                    tela_desenhar_texto_px(80,
                                           140 + (i * 52),
                                           800,
                                           36,
                                           linha,
                                           20,
                                           FW_BOLD,
                                           (i == partida_idx) ? COR_DESTAQUE_MENU : COR_TEXTO_SUAVE,
                                           0);
                }

                if (desenhar_botao_ui(320, 420, 320, 42, "JOGAR PARTIDA  [ENTER]", 18, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 1) && clicou) {
                    break;
                }

                tela_renderizar();

                if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
                    break;
                }
                if (capturar_pulso_vk(TECLA_ESC)) {
                    return;
                }
                tela_aguardar_ms(16);
            }

            if (!tela->aberta) {
                return;
            }

            cfg_match = *cfg_base;
            cfg_match.modo = (!e_cpu[p1] && !e_cpu[p2]) ? MODO_2_JOGADORES : MODO_CPU_MEDIO;
            cfg_match.regra = REGRA_CLASSICO;
            cfg_match.meta_gols = 5;
            cfg_match.jogador_cpu[0] = e_cpu[p1];
            cfg_match.jogador_cpu[1] = e_cpu[p2];
            cfg_match.cor_j[0] = cor_jogador[p1];
            cfg_match.cor_j[1] = cor_jogador[p2];

            vencedor_slot = 1;
            g1 = 0;
            g2 = 0;
            acao = executar_partida(tela,
                                    &cfg_match,
                                    nomes[p1],
                                    nomes[p2],
                                    1,
                                    &vencedor_slot,
                                    &g1,
                                    &g2);

            if (acao == ACAO_SAIR || !tela->aberta) {
                return;
            }
            if (g1 == 0 && g2 == 0) {
                return;
            }

            prox_participantes[partida_idx] = (vencedor_slot == 1) ? p1 : p2;
        }

        qtd_rodada /= 2;
        for (i = 0; i < qtd_rodada; i++) {
            participantes[i] = prox_participantes[i];
        }
    }

    campeao = participantes[0];
    limpar_pulsos_teclado();
    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 110, JANELA_LARGURA, 44, "CAMPEAO DO TORNEIO!", 36, FW_BOLD, COR_PART_AMARELA, 0);
        sprintf(linha, "%s", nomes[campeao]);
        tela_desenhar_texto_px(0, 180, JANELA_LARGURA, 56, linha, 46, FW_BOLD, PALETA_CORES[cor_jogador[campeao]].nucleo, 0);
        if (desenhar_botao_ui(320, 410, 320, 42, "VOLTAR AO MENU", 18, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 1) && clicou) {
            return;
        }
        tela_renderizar();

        if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO) || capturar_pulso_vk(TECLA_ESC)) {
            return;
        }
        tela_aguardar_ms(16);
    }
}

static void exibir_instrucoes(Tela *tela) {
    int clicou;
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 22, JANELA_LARGURA, 34, "CONTROLES E RECURSOS", 28, FW_BOLD, COR_DESTAQUE_MENU, 0);

        tela_desenhar_texto_px(70, 74, 820, 22, "J1 (Esq): [W / S] | Poder [E]     ||     J2 (Dir): [Cima / Baixo] | Poder [Seta Esq]", 15, FW_BOLD, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(70, 102, 820, 22, "J3 (Topo): [J / L]                ||     J4 (Base): [F / H] ou [Numpad 4 / 6]", 15, FW_BOLD, COR_PART_CIANO, 0);

        tela_desenhar_texto_px(70, 146, 820, 22, "- Mouse: clique em qualquer opcao dos menus, configuracao ou pausa.", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(70, 174, 820, 22, "- Tela Cheia: pressione [F11] ou clique no botao TELA CHEIA.", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(70, 202, 820, 22, "- Velocidade: ajuste antes do jogo ou na pausa [P] (50% a 200%).", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(70, 230, 820, 22, "- Opcoes Desativaveis: ligue/desligue Bolas Especiais, Power-ups, Replay e Obstaculos.", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(70, 258, 820, 22, "- 4 Raquetes / 4 Players: arena cruzada com 1 raquete em cada lateral.", 15, FW_NORMAL, COR_TEXTO_SUAVE, -1);

        tela_desenhar_texto_px(0, 350, JANELA_LARGURA, 28, "Equipe: Samuel Moreira Alencar, Luidi e Savio", 17, FW_BOLD, COR_PART_AMARELA, 0);

        if (desenhar_botao_ui(340, 420, 280, 40, "VOLTAR AO MENU", 17, COR_DESTAQUE_MENU, COR_DESTAQUE_MENU, 1) && clicou) {
            return;
        }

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
    int clicou;
    AcaoPosPartida acao;
    ConfigPartida cfg;
    Estrela estrelas_menu[MAX_ESTRELAS];
    const char *opcoes[9] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "4 Raquetes - 1 em cada lateral (vs 3 CPUs)",
        "4 Players - Arena 4 Laterais",
        "Modo Campeonato (Eliminatorias 4 / 8P)",
        "Instrucoes e Controles",
        "Sair"
    };

    srand((unsigned int)time(NULL));
    if (!tela_inicializar(&tela, "PONG NEON - Engine Grafica 2D (ANSI C)")) {
        return 1;
    }

    inicializar_estrelas(estrelas_menu);
    selecionado = 0;

    cfg.modo = MODO_CPU_MEDIO;
    cfg.regra = REGRA_CLASSICO;
    cfg.meta_gols = 7;
    cfg.velocidade_pct = 100;
    cfg.obstaculos_ativo = 1;
    cfg.bolas_especiais_ativo = 1;
    cfg.powerups_campo_ativo = 1;
    cfg.replay_ativo = 1;
    cfg.jogador_cpu[0] = 0;
    cfg.jogador_cpu[1] = 1;
    cfg.jogador_cpu[2] = 1;
    cfg.jogador_cpu[3] = 1;
    cfg.poder_j[0] = PODER_BOLA_FLAMEJANTE;
    cfg.poder_j[1] = PODER_PORTAL;
    cfg.poder_j[2] = PODER_RAIO;
    cfg.poder_j[3] = PODER_SUPER_BOLA;
    cfg.cor_j[0] = 0;
    cfg.cor_j[1] = 1;
    cfg.cor_j[2] = 2;
    cfg.cor_j[3] = 3;
    cfg.idx_cor_bola = 3;

    limpar_pulsos_teclado();

    while (tela_processar_eventos(&tela)) {
        clicou = tela_mouse_clicou();

        tela_limpar(COR_FUNDO_ESCURO);
        for (i = 0; i < MAX_ESTRELAS; i++) {
            tela_desenhar_retangulo_px(estrelas_menu[i].x,
                                       estrelas_menu[i].y,
                                       estrelas_menu[i].tam,
                                       estrelas_menu[i].tam,
                                       estrelas_menu[i].cor);
        }

        desenhar_bordas_arena(0);

        tela_desenhar_texto_px(0, 24, JANELA_LARGURA, 46, "P O N G   N E O N", 42, FW_BOLD, COR_BORDA_BRANCA, 0);

        /* Botao Tela Cheia no topo direito */
        if (desenhar_botao_ui(775,
                              24,
                              155,
                              28,
                              tela_esta_tela_cheia() ? "JANELA [F11]" : "TELA CHEIA [F11]",
                              12,
                              COR_PART_CIANO,
                              COR_BORDA_BRANCA,
                              0) && clicou) {
            tela_alternar_tela_cheia();
        }

        for (i = 0; i < 9; i++) {
            int bx;
            int by;
            int ativar_opcao;

            bx = (JANELA_LARGURA / 2) - 240;
            by = 86 + (i * 44);
            ativar_opcao = 0;

            if (mouse_sobre(bx, by, 480, 36)) {
                selecionado = i;
                if (clicou) {
                    ativar_opcao = 1;
                }
            }

            desenhar_botao_ui(bx,
                              by,
                              480,
                              36,
                              opcoes[i],
                              17,
                              (i == selecionado) ? COR_PART_AMARELA : COR_TEXTO_SUAVE,
                              (i == selecionado) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                              (i == selecionado));

            if (ativar_opcao || (i == selecionado && (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)))) {
                if (i == 8) {
                    tela_encerrar();
                    return 0;
                }
                if (i == 7) {
                    exibir_instrucoes(&tela);
                    limpar_pulsos_teclado();
                    break;
                }
                if (i == 6) {
                    executar_campeonato(&tela, &cfg);
                    limpar_pulsos_teclado();
                    break;
                }

                if (i == 0) {
                    cfg.modo = MODO_CPU_FACIL;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 1;
                } else if (i == 1) {
                    cfg.modo = MODO_CPU_MEDIO;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 1;
                } else if (i == 2) {
                    cfg.modo = MODO_CPU_DIFICIL;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 1;
                } else if (i == 3) {
                    cfg.modo = MODO_2_JOGADORES;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 0;
                } else if (i == 4) {
                    cfg.modo = MODO_4_RAQUETES_CPU;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 1;
                    cfg.jogador_cpu[2] = 1;
                    cfg.jogador_cpu[3] = 1;
                } else if (i == 5) {
                    cfg.modo = MODO_4_PLAYERS;
                    cfg.jogador_cpu[0] = 0;
                    cfg.jogador_cpu[1] = 0;
                    cfg.jogador_cpu[2] = 0;
                    cfg.jogador_cpu[3] = 0;
                }

                if (exibir_configuracao_partida(&tela, &cfg)) {
                    do {
                        acao = executar_partida(&tela, &cfg, NULL, NULL, 0, NULL, NULL, NULL);
                    } while (acao == ACAO_REINICIAR);

                    if (acao == ACAO_SAIR) {
                        tela_encerrar();
                        return 0;
                    }
                }
                limpar_pulsos_teclado();
                break;
            }
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 32,
                               JANELA_LARGURA,
                               22,
                               "[Mouse ou Setas] Selecionar   [Enter] Confirmar   [F11] Tela Cheia   [ESC] Sair",
                               13,
                               FW_NORMAL,
                               COR_TEXTO_SUAVE,
                               0);

        tela_renderizar();

        if (capturar_pulso_vk(TECLA_CIMA) || capturar_pulso_vk('W')) {
            selecionado = (selecionado + 8) % 9;
        } else if (capturar_pulso_vk(TECLA_BAIXO) || capturar_pulso_vk('S')) {
            selecionado = (selecionado + 1) % 9;
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            break;
        }

        tela_aguardar_ms(16);
    }

    tela_encerrar();
    return 0;
}