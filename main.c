/*
 * main.c - Jogo Pong Grafico Neon em Win32 GDI (ANSI C)
 *          Completo: 8 modos, 11 poderes, combos, efeito curva,
 *          obstaculos, bolas especiais, power-ups, provocacoes e replay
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
#define RAQUETE_ALT_GIGANTE 134.0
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

typedef enum {
    MODO_CPU_FACIL = 0,
    MODO_CPU_MEDIO = 1,
    MODO_CPU_DIFICIL = 2,
    MODO_2_JOGADORES = 3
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
    int bola_ativa[MAX_BOLAS];
    float bola_x[MAX_BOLAS];
    float bola_y[MAX_BOLAS];
    int bola_super[MAX_BOLAS];
    int bola_esp[MAX_BOLAS];
    int pontos_j1;
    int pontos_j2;
} FrameReplay;

typedef struct {
    ModoJogo modo;
    RegraPartida regra;
    int obstaculos_habilitados;
    int meta_pontos;
    char nome_j1[24];
    char nome_j2[24];
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    int idx_cor_j1;
    int idx_cor_j2;
    int idx_cor_bola;
    Raquete j1;
    Raquete j2;
    double vel_y_j1;
    double vel_y_j2;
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
    int pontos_j1;
    int pontos_j2;
    int sequencia_j1;
    int sequencia_j2;
    int combo_j1;
    int combo_j2;
    int maior_combo;
    int poder_pronto_j1;
    int poder_pronto_j2;
    int rally_atual;
    int maior_rally;
    int total_rebatidas;
    int maior_vel_pct;
    unsigned long tempo_inicio_ms;
    unsigned long tempo_decorrido_ms;
    int flash_j1;
    int flash_j2;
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
    { "AMARELO",      CRIAR_COR(255, 238, 28),  CRIAR_COR(120, 105, 12) },
    { "CIANO",        CRIAR_COR(40, 235, 255),  CRIAR_COR(18, 95, 120) },
    { "ROXO PLASMA",  CRIAR_COR(195, 85, 255),  CRIAR_COR(85, 28, 125) },
    { "BRANCO PURO",  CRIAR_COR(245, 245, 240), CRIAR_COR(95, 100, 110) }
};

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

static void limpar_replay(void) {
    g_replay_head = 0;
    g_replay_count = 0;
}

static void gravar_frame_replay(const EstadoPartida *estado) {
    FrameReplay *f;
    int i;

    f = &g_replay_buffer[g_replay_head];
    f->j1_y = (float)estado->j1.y;
    f->j1_alt = (float)estado->j1.altura;
    f->j2_y = (float)estado->j2.y;
    f->j2_alt = (float)estado->j2.altura;
    f->pontos_j1 = estado->pontos_j1;
    f->pontos_j2 = estado->pontos_j2;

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
    return "CLASSICO (7 PTS)";
}

static const char *obter_descricao_regra(RegraPartida regra) {
    if (regra == REGRA_PRIMEIRO_10) {
        return "Vence quem fizer 10 pontos primeiro.";
    }
    if (regra == REGRA_SOBREVIVENCIA) {
        return "Aguente o maximo de tempo sem sofrer nenhum gol.";
    }
    if (regra == REGRA_SEM_HABILIDADES) {
        return "Partida pura sem poderes, totalmente baseada em habilidade.";
    }
    if (regra == REGRA_CAOS) {
        return "Habilidades aleatorias aparecem constantemente na arena.";
    }
    if (regra == REGRA_BOLA_MULTIPLA) {
        return "Comeca e mantem 3 bolas simultaneas em jogo.";
    }
    if (regra == REGRA_MORTE_SUBITA) {
        return "Quem sofrer o proximo gol perde imediatamente.";
    }
    if (regra == REGRA_INFINITO) {
        return "Sem limite de pontos: a velocidade aumenta progressivamente.";
    }
    return "Partida tradicional ate 7 pontos com poderes carregaveis.";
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
        *l1 = "Lanca uma bola extra simultanea";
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
    estado->banner_timer = 110;
}

static void iniciar_provocacao(EstadoPartida *estado, int pontuador) {
    const char *frases[6] = {
        "RECEBA!",
        "NA GAVETA!",
        "FACIL DEMAIS!",
        "SEGURA ESSA!",
        "IMPARAVEL!",
        "GOOOLACO!"
    };
    int idx;

    idx = rand() % 6;
    estado->provocacao_jogador = pontuador;
    estado->provocacao_timer = 78;
    sprintf(estado->provocacao_texto, "%s", frases[idx]);

    if (pontuador == 1) {
        disparar_anel_particulas(estado->particulas,
                                 estado->j1.x + (estado->j1.largura / 2.0),
                                 estado->j1.y + (estado->j1.altura / 2.0),
                                 38,
                                 4.4,
                                 COR_PART_AMARELA);
    } else {
        disparar_anel_particulas(estado->particulas,
                                 estado->j2.x + (estado->j2.largura / 2.0),
                                 estado->j2.y + (estado->j2.altura / 2.0),
                                 38,
                                 4.4,
                                 COR_PART_AMARELA);
    }
}

static void lancar_bola_no_slot(Bola *bola, int direcao_x, double offset_y) {
    double angulo;
    int sinal_y;
    int i;

    bola->ativa = 1;
    bola->x = (JANELA_LARGURA / 2.0) - (BOLA_TAM / 2.0);
    bola->y = (JANELA_ALTURA / 2.0) - (BOLA_TAM / 2.0) + offset_y;
    if (bola->y < ARENA_TOP + 24.0) {
        bola->y = ARENA_TOP + 24.0;
    } else if (bola->y + BOLA_TAM > ARENA_BOTTOM - 24.0) {
        bola->y = ARENA_BOTTOM - BOLA_TAM - 24.0;
    }

    bola->spin = 0.0;
    bola->especial = BOLA_ESP_NORMAL;
    bola->fase_especial = 0;
    bola->ultimo_rebatedor = (direcao_x > 0) ? 1 : 2;
    bola->super_ativa = 0;
    bola->dono_super = 0;
    bola->flamejante_dono = 0;
    bola->timer_invisivel = 0;
    bola->cooldown_portal = 0;
    bola->velocidade = BOLA_VEL_INICIAL;

    angulo = ((double)(12 + (rand() % 20))) * 3.14159265 / 180.0;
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

static void executar_efeito_poder(EstadoPartida *estado,
                                  int jogador,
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

    dir_inimigo = (jogador == 1) ? 1 : -1;
    cor_jogador = (jogador == 1) ? estado->j1.cor_nucleo : estado->j2.cor_nucleo;

    if (poder == PODER_PAREDE) {
        ativar_parede_jogador(estado, jogador);
        if (origem_caos) {
            sprintf(msg, "CAOS: PAREDE PROTETORA (J%d)!", jogador);
        } else {
            sprintf(msg, "PAREDE PROTETORA DO JOGADOR %d!", jogador);
        }
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_ESCUDO) {
        if (jogador == 1) {
            if (!origem_caos && estado->escudo_usado_j1) {
                return;
            }
            estado->escudo_ativo_j1 = 1;
            if (!origem_caos) {
                estado->escudo_usado_j1 = 1;
            }
            for (i = 0; i < 6; i++) {
                disparar_anel_particulas(estado->particulas,
                                         ESCUDO_J1_X + 3.0,
                                         ARENA_TOP + 45.0 + (i * 80.0),
                                         14,
                                         3.5,
                                         cor_jogador);
            }
        } else {
            if (!origem_caos && estado->escudo_usado_j2) {
                return;
            }
            estado->escudo_ativo_j2 = 1;
            if (!origem_caos) {
                estado->escudo_usado_j2 = 1;
            }
            for (i = 0; i < 6; i++) {
                disparar_anel_particulas(estado->particulas,
                                         ESCUDO_J2_X + 3.0,
                                         ARENA_TOP + 45.0 + (i * 80.0),
                                         14,
                                         3.5,
                                         cor_jogador);
            }
        }
        if (origem_caos) {
            sprintf(msg, "CAOS: ESCUDO DE GOL (J%d)!", jogador);
        } else {
            sprintf(msg, "ESCUDO DE GOL ATIVADO (JOGADOR %d)!", jogador);
        }
        definir_banner(estado, msg, cor_jogador);
        return;
    }

    if (poder == PODER_TEMPO_LENTO) {
        estado->timer_tempo_lento = 270;
        if (origem_caos) {
            sprintf(msg, "CAOS: TEMPO LENTO!");
        } else {
            sprintf(msg, "TEMPO LENTO ATIVADO POR J%d!", jogador);
        }
        definir_banner(estado, msg, COR_PART_CIANO);
        return;
    }

    if (poder == PODER_PORTAL) {
        estado->portal_timer = 420;
        estado->portal_a_x = (JANELA_LARGURA / 2.0) - 115.0 - (PORTAL_LARG / 2.0);
        estado->portal_a_y = ARENA_TOP + 48.0 + (double)(rand() % 55);
        estado->portal_b_x = (JANELA_LARGURA / 2.0) + 115.0 - (PORTAL_LARG / 2.0);
        estado->portal_b_y = ARENA_BOTTOM - 48.0 - PORTAL_ALT - (double)(rand() % 55);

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

        if (origem_caos) {
            sprintf(msg, "CAOS: PORTAL ESPACIAL ABERTO!");
        } else {
            sprintf(msg, "PORTAL ESPACIAL ABERTO POR J%d!", jogador);
        }
        definir_banner(estado, msg, COR_PORTAL_A_NUCLEO);
        return;
    }

    if (poder == PODER_ENCOLHER) {
        if (jogador == 1) {
            estado->timer_encolher_j2 = 360;
            disparar_anel_particulas(estado->particulas,
                                     estado->j2.x + (estado->j2.largura / 2.0),
                                     estado->j2.y + (estado->j2.altura / 2.0),
                                     44,
                                     5.0,
                                     COR_PART_ROSA);
            definir_banner(estado,
                           origem_caos ? "CAOS: RAQUETE J2 ENCOLHIDA!" : "RAQUETE DO JOGADOR 2 ENCOLHIDA!",
                           cor_jogador);
        } else {
            estado->timer_encolher_j1 = 360;
            disparar_anel_particulas(estado->particulas,
                                     estado->j1.x + (estado->j1.largura / 2.0),
                                     estado->j1.y + (estado->j1.altura / 2.0),
                                     44,
                                     5.0,
                                     COR_PART_ROSA);
            definir_banner(estado,
                           origem_caos ? "CAOS: RAQUETE J1 ENCOLHIDA!" : "RAQUETE DO JOGADOR 1 ENCOLHIDA!",
                           cor_jogador);
        }
        return;
    }

    if (poder == PODER_IMA) {
        if (jogador == 1) {
            estado->timer_ima_j1 = 330;
        } else {
            estado->timer_ima_j2 = 330;
        }
        if (origem_caos) {
            sprintf(msg, "CAOS: IMA MAGNETICO (J%d)!", jogador);
        } else {
            sprintf(msg, "IMA MAGNETICO ATIVO (JOGADOR %d)!", jogador);
        }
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
        b->dono_super = jogador;
        b->ultimo_rebatedor = jogador;
        b->spin = 0.0;
        b->velocidade = BOLA_VEL_SUPER;
        b->vx = (double)dir_inimigo * b->velocidade * cos(angulo);
        b->vy = b->velocidade * sin(angulo);

        disparar_anel_particulas(estado->particulas,
                                 b->x + (BOLA_TAM / 2.0),
                                 b->y + (BOLA_TAM / 2.0),
                                 64,
                                 6.4,
                                 COR_SUPER_FOGO);

        if (origem_caos) {
            sprintf(msg, "CAOS: SUPER BOLA!");
        } else {
            sprintf(msg, "SUPER BOLA DO JOGADOR %d!", jogador);
        }
        definir_banner(estado, msg, (jogador == 1) ? COR_SUPER_CIANO : COR_SUPER_FOGO);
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
        b_extra->ultimo_rebatedor = jogador;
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

        if (origem_caos) {
            sprintf(msg, "CAOS: BOLA EXTRA EM JOGO!");
        } else {
            sprintf(msg, "BOLA DUPLA DO JOGADOR %d!", jogador);
        }
        definir_banner(estado, msg, cor_jogador);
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

        b->ultimo_rebatedor = jogador;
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

        if (origem_caos) {
            sprintf(msg, "CAOS: RAIO DESVIADOR!");
        } else {
            sprintf(msg, "RAIO DESVIADOR DO JOGADOR %d!", jogador);
        }
        definir_banner(estado, msg, COR_PART_CIANO);
        return;
    }

    if (poder == PODER_BOLA_FLAMEJANTE) {
        b->flamejante_dono = jogador;
        b->ultimo_rebatedor = jogador;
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

        if (origem_caos) {
            sprintf(msg, "CAOS: BOLA FLAMEJANTE!");
        } else {
            sprintf(msg, "BOLA FLAMEJANTE DO JOGADOR %d!", jogador);
        }
        definir_banner(estado, msg, COR_SUPER_FOGO);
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

        if (origem_caos) {
            sprintf(msg, "CAOS: BOLA INVISIVEL!");
        } else {
            sprintf(msg, "BOLA INVISIVEL (JOGADOR %d)!", jogador);
        }
        definir_banner(estado, msg, COR_PART_ROXA);
    }
}

static void acionar_poder_jogador(EstadoPartida *estado, int jogador) {
    if (estado->regra == REGRA_SEM_HABILIDADES) {
        return;
    }

    if (jogador == 1) {
        if (!estado->poder_pronto_j1 || estado->poder_j1 == PODER_NENHUM) {
            return;
        }
        if (estado->poder_j1 == PODER_BOLA_DUPLA && contar_bolas_ativas(estado) >= MAX_BOLAS) {
            return;
        }
        estado->poder_pronto_j1 = 0;
        estado->sequencia_j1 = 0;
        executar_efeito_poder(estado, 1, estado->poder_j1, 0);
    } else {
        if (!estado->poder_pronto_j2 || estado->poder_j2 == PODER_NENHUM) {
            return;
        }
        if (estado->poder_j2 == PODER_BOLA_DUPLA && contar_bolas_ativas(estado) >= MAX_BOLAS) {
            return;
        }
        estado->poder_pronto_j2 = 0;
        estado->sequencia_j2 = 0;
        executar_efeito_poder(estado, 2, estado->poder_j2, 0);
    }
}

static void inicializar_obstaculos(EstadoPartida *estado) {
    int i;

    for (i = 0; i < MAX_OBSTACULOS; i++) {
        estado->obstaculos[i].ativo = 0;
        estado->obstaculos[i].flash = 0;
    }

    if (!estado->obstaculos_habilitados) {
        return;
    }

    /* Dois blocos centrais escalonados no meio da arena */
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

    if (estado->regra == REGRA_SEM_HABILIDADES) {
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
    slot->y = ARENA_TOP + 56.0 + (double)(rand() % (ARENA_BOTTOM - ARENA_TOP - 136));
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

    coletor = (b->ultimo_rebatedor == 2) ? 2 : 1;
    cor_coletor = (coletor == 1) ? estado->j1.cor_nucleo : estado->j2.cor_nucleo;

    disparar_anel_particulas(estado->particulas,
                             item->x + (item->tamanho / 2.0),
                             item->y + (item->tamanho / 2.0),
                             42,
                             4.8,
                             cor_coletor);

    if (item->tipo == ITEM_RAQUETE_GRANDE) {
        if (coletor == 1) {
            estado->timer_gigante_j1 = 420;
        } else {
            estado->timer_gigante_j2 = 420;
        }
        sprintf(msg, "ITEM J%d: RAQUETE GIGANTE!", coletor);
        definir_banner(estado, msg, cor_coletor);
    } else if (item->tipo == ITEM_CARGA_PODER) {
        if (coletor == 1 && estado->poder_j1 != PODER_NENHUM) {
            estado->poder_pronto_j1 = 1;
            sprintf(msg, "ITEM J1: PODER CARREGADO [E/D]!");
        } else if (coletor == 2 && estado->poder_j2 != PODER_NENHUM) {
            estado->poder_pronto_j2 = 1;
            sprintf(msg, "ITEM J2: PODER CARREGADO!");
        } else {
            b->velocidade += 1.8;
            sprintf(msg, "ITEM J%d: IMPULSO DE ENERGIA!", coletor);
        }
        definir_banner(estado, msg, COR_PART_AMARELA);
    } else if (item->tipo == ITEM_ESCUDO_RAPIDO) {
        if (coletor == 1) {
            estado->escudo_ativo_j1 = 1;
        } else {
            estado->escudo_ativo_j2 = 1;
        }
        sprintf(msg, "ITEM J%d: ESCUDO TEMPORARIO!", coletor);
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
            b_extra->dono_super = 0;
            b_extra->flamejante_dono = 0;
            b_extra->timer_invisivel = 0;
            b_extra->cooldown_portal = 0;
            b_extra->velocidade = 8.4;
            angulo = 0.35;
            b_extra->vx = ((coletor == 1) ? 1.0 : -1.0) * b_extra->velocidade * cos(angulo);
            b_extra->vy = ((b->vy >= 0.0) ? -1.0 : 1.0) * b_extra->velocidade * sin(angulo);
            for (i = 0; i < RASTRO_MAX; i++) {
                b_extra->rastro_x[i] = b_extra->x;
                b_extra->rastro_y[i] = b_extra->y;
            }
            sprintf(msg, "ITEM J%d: BOLA EXTRA!", coletor);
            definir_banner(estado, msg, COR_PART_VERDE);
        }
    } else {
        b->velocidade += 2.2;
        if (b->velocidade > BOLA_VEL_MAX) {
            b->velocidade = BOLA_VEL_MAX;
        }
        sprintf(msg, "ITEM J%d: TURBO NA BOLA!", coletor);
        definir_banner(estado, msg, COR_SUPER_FOGO);
    }

    item->ativo = 0;
}

static void inicializar_partida(EstadoPartida *estado,
                                ModoJogo modo,
                                RegraPartida regra,
                                int obstaculos_habilitados,
                                int meta_override,
                                const char *nome_j1,
                                const char *nome_j2,
                                TipoPoder poder_j1,
                                TipoPoder poder_j2,
                                int idx_cor_j1,
                                int idx_cor_j2,
                                int idx_cor_bola) {
    int i;
    double y_ini;

    estado->modo = modo;
    estado->regra = regra;
    estado->obstaculos_habilitados = obstaculos_habilitados;
    estado->idx_cor_j1 = idx_cor_j1;
    estado->idx_cor_j2 = idx_cor_j2;
    estado->idx_cor_bola = idx_cor_bola;

    if (nome_j1 != NULL) {
        sprintf(estado->nome_j1, "%s", nome_j1);
    } else {
        sprintf(estado->nome_j1, "JOGADOR 1");
    }

    if (nome_j2 != NULL) {
        sprintf(estado->nome_j2, "%s", nome_j2);
    } else {
        sprintf(estado->nome_j2, "%s", obter_nome_j2(modo));
    }

    if (regra == REGRA_SEM_HABILIDADES) {
        estado->poder_j1 = PODER_NENHUM;
        estado->poder_j2 = PODER_NENHUM;
    } else {
        estado->poder_j1 = poder_j1;
        estado->poder_j2 = poder_j2;
    }

    if (meta_override > 0) {
        estado->meta_pontos = meta_override;
    } else if (regra == REGRA_PRIMEIRO_10) {
        estado->meta_pontos = 10;
    } else if (regra == REGRA_MORTE_SUBITA || regra == REGRA_SOBREVIVENCIA) {
        estado->meta_pontos = 1;
    } else if (regra == REGRA_INFINITO) {
        estado->meta_pontos = 999;
    } else {
        estado->meta_pontos = 7;
    }

    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->sequencia_j1 = 0;
    estado->sequencia_j2 = 0;
    estado->combo_j1 = 0;
    estado->combo_j2 = 0;
    estado->maior_combo = 0;
    estado->poder_pronto_j1 = 0;
    estado->poder_pronto_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->total_rebatidas = 0;
    estado->maior_vel_pct = 100;
    estado->tempo_inicio_ms = tela_tempo_ms();
    estado->tempo_decorrido_ms = 0;
    estado->flash_j1 = 0;
    estado->flash_j2 = 0;
    estado->vel_y_j1 = 0.0;
    estado->vel_y_j2 = 0.0;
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
    estado->timer_spawn_item = 260;
    estado->provocacao_timer = 0;
    estado->provocacao_jogador = 0;
    estado->provocacao_texto[0] = '\0';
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

    if (regra == REGRA_BOLA_MULTIPLA) {
        lancar_bola_no_slot(&estado->bolas[0], 1, -70.0);
        lancar_bola_no_slot(&estado->bolas[1], -1, 0.0);
        lancar_bola_no_slot(&estado->bolas[2], 1, 70.0);
        definir_banner(estado, "MODO BOLA MULTIPLA: 3 BOLAS EM JOGO!", COR_PART_AMARELA);
    } else {
        lancar_bola_no_slot(&estado->bolas[0], (rand() % 2 == 0) ? 1 : -1, 0.0);
        if (regra == REGRA_SOBREVIVENCIA) {
            definir_banner(estado, "SOBREVIVENCIA: NAO SOFRA NENHUM GOL!", COR_PART_CIANO);
        } else if (regra == REGRA_MORTE_SUBITA) {
            definir_banner(estado, "MORTE SUBITA: 1 GOL DECIDE A PARTIDA!", COR_PART_ROSA);
        } else if (regra == REGRA_CAOS) {
            definir_banner(estado, "MODO CAOS: HABILIDADES CONSTANTES!", COR_PART_ROXA);
        } else if (regra == REGRA_INFINITO) {
            definir_banner(estado, "MODO INFINITO: VELOCIDADE PROGRESSIVA!", COR_SUPER_FOGO);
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

    /* Obstaculos centrais */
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

    /* Power-ups colecionaveis na arena */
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
    double max_vel;
    char hud_rodape[128];
    char status_j1[80];
    char status_j2[80];
    char combo_str1[48];
    char combo_str2[48];
    char texto_tempo[24];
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

    /* Placar gigante (ou cronometro gigante no modo Sobrevivencia) */
    centro_x = JANELA_LARGURA / 2;
    if (estado->regra == REGRA_SOBREVIVENCIA) {
        formatar_tempo(estado->tempo_decorrido_ms, texto_tempo);
        tela_desenhar_texto_px(centro_x - 160,
                               22,
                               320,
                               66,
                               texto_tempo,
                               54,
                               FW_BOLD,
                               COR_PART_CIANO,
                               0);
    } else {
        tela_desenhar_placar_gigante(estado->pontos_j1, estado->pontos_j2);
    }

    /* Indicador de Combo e Multiplicador */
    mult1 = 1 + (estado->combo_j1 / 3);
    if (mult1 > 5) {
        mult1 = 5;
    }
    mult2 = 1 + (estado->combo_j2 / 3);
    if (mult2 > 5) {
        mult2 = 5;
    }

    if (estado->combo_j1 >= 2) {
        sprintf(combo_str1, "COMBO %d (%dx)", estado->combo_j1, mult1);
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
    if (estado->combo_j2 >= 2) {
        sprintf(combo_str2, "COMBO %d (%dx)", estado->combo_j2, mult2);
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

    /* Indicador de poder abaixo do placar */
    if (estado->regra == REGRA_SEM_HABILIDADES) {
        sprintf(status_j1, "%s: PURO", estado->nome_j1);
        sprintf(status_j2, "%s: PURO", estado->nome_j2);
    } else if (estado->regra == REGRA_CAOS) {
        sprintf(status_j1, "%s | CAOS ATIVO", estado->nome_j1);
        sprintf(status_j2, "%s | CAOS ATIVO", estado->nome_j2);
    } else {
        if (estado->poder_j1 == PODER_NENHUM) {
            sprintf(status_j1, "%s: CLASSICO", estado->nome_j1);
        } else if (estado->poder_j1 == PODER_ESCUDO && estado->escudo_usado_j1 && !estado->escudo_ativo_j1) {
            sprintf(status_j1, "%s: ESCUDO (USADO)", estado->nome_j1);
        } else if (estado->poder_pronto_j1) {
            sprintf(status_j1, "%s: %s PRONTO! [E / D]", estado->nome_j1, obter_nome_poder(estado->poder_j1));
        } else {
            sprintf(status_j1,
                    "%s: %s [%c .]",
                    estado->nome_j1,
                    obter_nome_poder(estado->poder_j1),
                    (estado->sequencia_j1 >= 1) ? 'o' : '.');
        }

        if (estado->poder_j2 == PODER_NENHUM) {
            sprintf(status_j2, "%s: CLASSICO", estado->nome_j2);
        } else if (estado->poder_j2 == PODER_ESCUDO && estado->escudo_usado_j2 && !estado->escudo_ativo_j2) {
            sprintf(status_j2, "%s: ESCUDO (USADO)", estado->nome_j2);
        } else if (estado->poder_pronto_j2) {
            if (estado->modo == MODO_2_JOGADORES) {
                sprintf(status_j2, "%s: %s PRONTO! [ESQ]", estado->nome_j2, obter_nome_poder(estado->poder_j2));
            } else {
                sprintf(status_j2, "%s: %s PRONTO!", estado->nome_j2, obter_nome_poder(estado->poder_j2));
            }
        } else {
            sprintf(status_j2,
                    "%s: %s [%c .]",
                    estado->nome_j2,
                    obter_nome_poder(estado->poder_j2),
                    (estado->sequencia_j2 >= 1) ? 'o' : '.');
        }
    }

    tela_desenhar_texto_px(centro_x - 380,
                           96,
                           330,
                           20,
                           status_j1,
                           13,
                           FW_BOLD,
                           estado->poder_pronto_j1 ? COR_PART_AMARELA : estado->j1.cor_nucleo,
                           1);
    tela_desenhar_texto_px(centro_x + 50,
                           96,
                           330,
                           20,
                           status_j2,
                           13,
                           FW_BOLD,
                           estado->poder_pronto_j2 ? COR_PART_AMARELA : estado->j2.cor_nucleo,
                           -1);

    /* Banner de ativacao */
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

    /* Obstaculos e Power-ups */
    desenhar_obstaculos_e_itens(estado);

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

        if (b->timer_invisivel > 0) {
            continue;
        }
        if (b->especial == BOLA_ESP_FANTASMA && (b->fase_especial % 46) < 16) {
            continue;
        }

        limite_rastro = (b->super_ativa || b->flamejante_dono != 0) ? RASTRO_MAX : 8;
        if (b->super_ativa || b->flamejante_dono != 0) {
            cor_rastro = COR_SUPER_FOGO;
        } else if (b->especial == BOLA_ESP_ZIGZAG) {
            cor_rastro = CRIAR_COR(22, 115, 58);
        } else if (b->especial == BOLA_ESP_TURBO) {
            cor_rastro = CRIAR_COR(135, 55, 14);
        } else if (b->especial == BOLA_ESP_FANTASMA) {
            cor_rastro = COR_PORTAL_B_BRILHO;
        } else if (fabs(b->spin) > 0.25) {
            cor_rastro = COR_PORTAL_A_BRILHO;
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
        } else if (fabs(b->spin) > 0.25) {
            cor_bola_n = PALETA_CORES[estado->idx_cor_bola].nucleo;
            cor_bola_b = COR_PART_CIANO;
            raio_bola = 5;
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

    /* Raquetes com clarao branco e animacao comemorativa de provocacao */
    r1_temp = estado->j1;
    if (estado->flash_j1 > 0) {
        r1_temp.cor_nucleo = COR_BORDA_BRANCA;
        r1_temp.cor_brilho = estado->j1.cor_nucleo;
    }
    if (estado->provocacao_timer > 0 && estado->provocacao_jogador == 1) {
        r1_temp.x += ((estado->provocacao_timer / 4) % 2 == 0) ? 4.0 : 0.0;
        r1_temp.cor_brilho = COR_PART_AMARELA;
    }
    tela_desenhar_raquete(&r1_temp);

    r2_temp = estado->j2;
    if (estado->flash_j2 > 0) {
        r2_temp.cor_nucleo = COR_BORDA_BRANCA;
        r2_temp.cor_brilho = estado->j2.cor_nucleo;
    }
    if (estado->provocacao_timer > 0 && estado->provocacao_jogador == 2) {
        r2_temp.x -= ((estado->provocacao_timer / 4) % 2 == 0) ? 4.0 : 0.0;
        r2_temp.cor_brilho = COR_PART_AMARELA;
    }
    tela_desenhar_raquete(&r2_temp);

    /* Balao de Provocacao ao marcar gol */
    if (estado->provocacao_timer > 0) {
        if (estado->provocacao_jogador == 1) {
            bx_prov = (int)(r1_temp.x + r1_temp.largura + 14.0);
            by_prov = (int)(r1_temp.y + (r1_temp.altura / 2.0) - 16.0);
        } else {
            bx_prov = (int)(r2_temp.x - 144.0);
            by_prov = (int)(r2_temp.y + (r2_temp.altura / 2.0) - 16.0);
        }
        if (by_prov < ARENA_TOP + 20) {
            by_prov = ARENA_TOP + 20;
        } else if (by_prov > ARENA_BOTTOM - 52) {
            by_prov = ARENA_BOTTOM - 52;
        }
        tela_desenhar_bloco_brilho(bx_prov, by_prov, 130, 30, COR_CARTAO_FUNDO, COR_PART_AMARELA, 2);
        tela_desenhar_texto_px(bx_prov, by_prov, 130, 30, estado->provocacao_texto, 14, FW_BOLD, COR_PART_AMARELA, 0);
    }

    /* HUD discreto no rodape */
    if (estado->timer_tempo_lento > 0) {
        max_vel *= 0.52;
    }
    vel_pct = (int)((max_vel / BOLA_VEL_INICIAL) * 100.0 + 0.5);

    if (estado->regra == REGRA_SOBREVIVENCIA) {
        sprintf(hud_rodape,
                "MODO: SOBREVIVENCIA   |   DEFESAS: %02d   |   VEL: %d%%   |   [P] PAUSAR   [ESC] MENU",
                estado->total_rebatidas,
                vel_pct);
    } else if (estado->regra == REGRA_INFINITO) {
        sprintf(hud_rodape,
                "MODO: INFINITO   |   RALLY: %02d   |   VEL: %d%%   |   [P] PAUSAR   [ESC] ENCERRAR",
                estado->rally_atual,
                vel_pct);
    } else {
        sprintf(hud_rodape,
                "MODO: %s (META %d)   |   RALLY: %02d   |   VEL: %d%%   |   [P] PAUSAR   [ESC] MENU",
                obter_nome_regra(estado->regra),
                estado->meta_pontos,
                estado->rally_atual,
                vel_pct);
    }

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

/*
 * Exibe o Replay em camera lenta dos ultimos ~2,3 segundos antes do gol.
 */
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
    CorRGB cor_b_n;
    CorRGB cor_b_b;

    if (g_replay_count < 35) {
        return;
    }

    total = g_replay_count;
    inicio_idx = (g_replay_head - total + MAX_REPLAY_FRAMES) % MAX_REPLAY_FRAMES;

    r1_rep = estado->j1;
    r2_rep = estado->j2;
    limpar_pulsos_teclado();

    for (passo = 0; passo < total; passo += 2) {
        if (!tela_processar_eventos(tela)) {
            return;
        }
        if (capturar_pulso_vk(TECLA_ESPACO) || capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESC)) {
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

        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_linha_tracejada_v(JANELA_LARGURA / 2, ARENA_TOP + 8, ARENA_BOTTOM - 8, 4, 24, 18, COR_BORDA_BRANCA);

        tela_desenhar_placar_gigante(f->pontos_j1, f->pontos_j2);

        r1_rep.y = (double)f->j1_y;
        r1_rep.altura = (double)f->j1_alt;
        r2_rep.y = (double)f->j2_y;
        r2_rep.altura = (double)f->j2_alt;
        tela_desenhar_raquete(&r1_rep);
        tela_desenhar_raquete(&r2_rep);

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
                cor_b_n = PALETA_CORES[estado->idx_cor_bola].nucleo;
                cor_b_b = PALETA_CORES[estado->idx_cor_bola].brilho;
            }
            tela_desenhar_bloco_brilho((int)(f->bola_x[b_idx] + 0.5),
                                       (int)(f->bola_y[b_idx] + 0.5),
                                       (int)BOLA_TAM,
                                       (int)BOLA_TAM,
                                       cor_b_n,
                                       cor_b_b,
                                       4);
        }

        /* Tarja de Replay piscando no canto superior esquerdo */
        if (((passo / 8) % 2) == 0) {
            tela_desenhar_bloco_brilho(34, 24, 190, 32, CRIAR_COR(45, 12, 18), COR_PART_ROSA, 2);
            tela_desenhar_texto_px(34, 24, 190, 32, "●  REPLAY", 16, FW_BOLD, COR_BORDA_BRANCA, 0);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 28,
                               JANELA_LARGURA,
                               22,
                               "REPLAY DA JOGADA (CAMERA LENTA)   |   [ESPACO] PULAR",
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

static void aplicar_rebote_raquete(EstadoPartida *estado,
                                   Bola *b,
                                   const Raquete *raquete,
                                   double vel_y_raquete,
                                   int rebatedor,
                                   int nova_dir_x) {
    double centro_raq;
    double centro_bola;
    double rel;
    double angulo;
    double teto_vel;
    double inc_vel;
    int vel_pct;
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

    /* Aplica efeito de curva (spin) baseado no ponto de impacto e movimento da raquete */
    b->spin = (rel * 0.72) + (vel_y_raquete * 0.045);
    if (b->spin > 1.0) {
        b->spin = 1.0;
    } else if (b->spin < -1.0) {
        b->spin = -1.0;
    }

    b->ultimo_rebatedor = rebatedor;

    /* Atualiza sistema de combos do rebatedor */
    if (rebatedor == 1) {
        estado->combo_j1++;
        combo_atual = estado->combo_j1;
        if (combo_atual > estado->maior_combo) {
            estado->maior_combo = combo_atual;
        }
        if (estado->regra != REGRA_SEM_HABILIDADES &&
            combo_atual > 0 &&
            (combo_atual % 4 == 0) &&
            estado->poder_j1 != PODER_NENHUM &&
            !estado->poder_pronto_j1) {
            estado->poder_pronto_j1 = 1;
            definir_banner(estado, "COMBO 4X: PODER J1 CARREGADO [E/D]!", COR_PART_AMARELA);
        }
    } else {
        estado->combo_j2++;
        combo_atual = estado->combo_j2;
        if (combo_atual > estado->maior_combo) {
            estado->maior_combo = combo_atual;
        }
        if (estado->regra != REGRA_SEM_HABILIDADES &&
            combo_atual > 0 &&
            (combo_atual % 4 == 0) &&
            estado->poder_j2 != PODER_NENHUM &&
            !estado->poder_pronto_j2) {
            estado->poder_pronto_j2 = 1;
            definir_banner(estado, "COMBO 4X: PODER J2 CARREGADO!", COR_PART_AMARELA);
        }
    }

    teto_vel = (estado->regra == REGRA_INFINITO) ? BOLA_VEL_INFINITO_MAX : BOLA_VEL_MAX;
    inc_vel = (estado->regra == REGRA_INFINITO) ? 0.65 : BOLA_VEL_INCREMENTO;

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

    /* Transformacao aleatoria em Bola Especial durante ralis disputados */
    if (estado->regra != REGRA_SEM_HABILIDADES &&
        b->especial == BOLA_ESP_NORMAL &&
        !b->super_ativa &&
        estado->rally_atual >= 3 &&
        (rand() % 4 == 0)) {
        int sorteio;
        sorteio = 1 + (rand() % 3);
        b->especial = (TipoBolaEspecial)sorteio;
        b->fase_especial = 0;
        if (b->especial == BOLA_ESP_ZIGZAG) {
            definir_banner(estado, "BOLA ESPECIAL: ZIGUE-ZAGUE!", COR_PART_VERDE);
        } else if (b->especial == BOLA_ESP_TURBO) {
            definir_banner(estado, "BOLA ESPECIAL: TURBO!", COR_SUPER_FOGO);
        } else {
            definir_banner(estado, "BOLA ESPECIAL: FANTASMA!", COR_PART_ROXA);
        }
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
    double y_antes;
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

    y_antes = estado->j2.y;
    if (alvo_y < centro_cpu - 6.0) {
        tela_mover_raquete(&estado->j2, -vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    } else if (alvo_y > centro_cpu + 6.0) {
        tela_mover_raquete(&estado->j2, vel_cpu, ARENA_TOP, ARENA_BOTTOM);
    }
    estado->vel_y_j2 = estado->j2.y - y_antes;

    if (estado->poder_pronto_j2 && estado->regra != REGRA_SEM_HABILIDADES) {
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
    if (estado->regra == REGRA_SOBREVIVENCIA) {
        if (estado->modo == MODO_2_JOGADORES) {
            return (estado->pontos_j1 >= 1 || estado->pontos_j2 >= 1);
        }
        return (estado->pontos_j2 >= 1);
    }

    return (estado->pontos_j1 >= estado->meta_pontos ||
            estado->pontos_j2 >= estado->meta_pontos);
}

static void registrar_ponto(EstadoPartida *estado,
                            const Bola *bola_gol,
                            int pontuador,
                            double y_gol,
                            int *solicitar_replay) {
    int jogada_destaque;

    jogada_destaque = (estado->rally_atual >= 3 ||
                       bola_gol->super_ativa ||
                       bola_gol->especial != BOLA_ESP_NORMAL ||
                       estado->combo_j1 >= 3 ||
                       estado->combo_j2 >= 3);

    if (pontuador == 2) {
        estado->pontos_j2++;
        estado->sequencia_j2++;
        estado->sequencia_j1 = 0;
        estado->combo_j1 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_LEFT + 12.0,
                                 y_gol,
                                 64,
                                 6.2,
                                 estado->j2.cor_nucleo);

        iniciar_provocacao(estado, 2);

        if (estado->regra != REGRA_SEM_HABILIDADES &&
            estado->regra != REGRA_CAOS &&
            estado->sequencia_j2 >= 2 &&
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
        estado->combo_j2 = 0;
        estado->rally_atual = 0;

        disparar_anel_particulas(estado->particulas,
                                 (double)ARENA_RIGHT - 12.0,
                                 y_gol,
                                 64,
                                 6.2,
                                 estado->j1.cor_nucleo);

        iniciar_provocacao(estado, 1);

        if (estado->regra != REGRA_SEM_HABILIDADES &&
            estado->regra != REGRA_CAOS &&
            estado->sequencia_j1 >= 2 &&
            estado->poder_j1 != PODER_NENHUM &&
            !estado->poder_pronto_j1 &&
            !(estado->poder_j1 == PODER_ESCUDO && estado->escudo_usado_j1)) {
            estado->poder_pronto_j1 = 1;
            definir_banner(estado, "PODER J1 PRONTO! APERTE [E] OU [D]", COR_PART_AMARELA);
        }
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
    int colidiu_j1;
    int colidiu_j2;
    int colidiu_parede1;
    int colidiu_parede2;
    int colidiu_portal_a;
    int colidiu_portal_b;
    int ultimo_pontuador;
    int alvo_bolas;
    double fator_vel;
    double centro_raq;
    double centro_bola;
    double puxao;
    double mag;
    double vel_efetiva;
    TipoPoder poder_caos;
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

    /* Atualiza movimento dos obstaculos */
    for (i = 0; i < MAX_OBSTACULOS; i++) {
        if (!estado->obstaculos[i].ativo) {
            continue;
        }
        if (estado->obstaculos[i].flash > 0) {
            estado->obstaculos[i].flash--;
        }
        estado->obstaculos[i].y += estado->obstaculos[i].vy;
        if (estado->obstaculos[i].y <= ARENA_TOP + 34.0) {
            estado->obstaculos[i].y = ARENA_TOP + 34.0;
            estado->obstaculos[i].vy = fabs(estado->obstaculos[i].vy);
        } else if (estado->obstaculos[i].y + estado->obstaculos[i].altura >= ARENA_BOTTOM - 34.0) {
            estado->obstaculos[i].y = ARENA_BOTTOM - 34.0 - estado->obstaculos[i].altura;
            estado->obstaculos[i].vy = -fabs(estado->obstaculos[i].vy);
        }
    }

    /* Spawn periodico de Power-ups aleatorios */
    if (estado->regra != REGRA_SEM_HABILIDADES) {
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

    /* No modo Caos, habilidades surgem constantemente */
    if (estado->regra == REGRA_CAOS) {
        estado->timer_caos--;
        if (estado->timer_caos <= 0) {
            estado->timer_caos = 210;
            poder_caos = (TipoPoder)(1 + (rand() % (NUM_PODERES - 1)));
            executar_efeito_poder(estado, (rand() % 2) + 1, poder_caos, 1);
        }
    }

    atualizar_altura_raquete_dinamica(&estado->j1, estado->timer_encolher_j1, estado->timer_gigante_j1);
    atualizar_altura_raquete_dinamica(&estado->j2, estado->timer_encolher_j2, estado->timer_gigante_j2);

    fator_vel = (estado->timer_tempo_lento > 0) ? 0.52 : 1.0;
    ultimo_pontuador = 0;

    for (b_idx = 0; b_idx < MAX_BOLAS; b_idx++) {
        b = &estado->bolas[b_idx];
        if (!b->ativa) {
            continue;
        }

        b->fase_especial++;

        if (estado->regra == REGRA_INFINITO && b->velocidade < BOLA_VEL_INFINITO_MAX) {
            b->velocidade += 0.008;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
            if ((int)((b->velocidade / BOLA_VEL_INICIAL) * 100.0 + 0.5) > estado->maior_vel_pct) {
                estado->maior_vel_pct = (int)((b->velocidade / BOLA_VEL_INICIAL) * 100.0 + 0.5);
            }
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

        /* Efeito de curva (Spin / Magnus) durante o voo */
        if (fabs(b->spin) > 0.05) {
            b->vy += b->spin * 0.042 * fator_vel;
            mag = sqrt((b->vx * b->vx) + (b->vy * b->vy));
            if (mag > 0.1) {
                b->vx = (b->vx / mag) * b->velocidade;
                b->vy = (b->vy / mag) * b->velocidade;
            }
            b->spin *= 0.992;
        }

        /* Comportamento das Bolas Especiais */
        vel_efetiva = fator_vel;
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

        num_sub = (b->velocidade * vel_efetiva > 11.0) ? 2 : 1;
        for (sub = 0; sub < num_sub && b->ativa; sub++) {
            b->x += (b->vx * vel_efetiva) / (double)num_sub;
            b->y += (b->vy * vel_efetiva) / (double)num_sub;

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

            /* Coleta de Power-ups aleatorios no campo */
            for (i = 0; i < MAX_ITENS; i++) {
                if (estado->itens[i].ativo &&
                    b->x <= estado->itens[i].x + estado->itens[i].tamanho &&
                    b->x + BOLA_TAM >= estado->itens[i].x &&
                    b->y + BOLA_TAM >= estado->itens[i].y &&
                    b->y <= estado->itens[i].y + estado->itens[i].tamanho) {
                    aplicar_item_coletado(estado, b, &estado->itens[i]);
                }
            }

            /* Colisao com Obstaculos centrais */
            for (i = 0; i < MAX_OBSTACULOS; i++) {
                if (estado->obstaculos[i].ativo &&
                    b->x <= estado->obstaculos[i].x + estado->obstaculos[i].largura &&
                    b->x + BOLA_TAM >= estado->obstaculos[i].x &&
                    b->y + BOLA_TAM >= estado->obstaculos[i].y &&
                    b->y <= estado->obstaculos[i].y + estado->obstaculos[i].altura) {
                    resolver_colisao_obstaculo(estado, b, &estado->obstaculos[i]);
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
                break;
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
                break;
            }

            /* Colisao AABB com Raquete 1 */
            colidiu_j1 = (b->vx < 0.0 &&
                          b->x <= estado->j1.x + estado->j1.largura &&
                          b->x + BOLA_TAM >= estado->j1.x &&
                          b->y + BOLA_TAM >= estado->j1.y &&
                          b->y <= estado->j1.y + estado->j1.altura);
            if (colidiu_j1) {
                if (b->flamejante_dono == 2) {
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
                    aplicar_rebote_raquete(estado, b, &estado->j1, estado->vel_y_j1, 1, 1);
                    break;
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
                    aplicar_rebote_raquete(estado, b, &estado->j2, estado->vel_y_j2, 2, -1);
                    break;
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
                break;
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
                break;
            }

            /* Gol na esquerda (Ponto J2) */
            if (b->x <= (double)ARENA_LEFT) {
                b->ativa = 0;
                ultimo_pontuador = 2;
                registrar_ponto(estado, b, 2, b->y + (BOLA_TAM / 2.0), solicitar_replay);
                break;
            }

            /* Gol na direita (Ponto J1) */
            if (b->x + BOLA_TAM >= (double)ARENA_RIGHT) {
                b->ativa = 0;
                ultimo_pontuador = 1;
                registrar_ponto(estado, b, 1, b->y + (BOLA_TAM / 2.0), solicitar_replay);
                break;
            }
        }
    }

    alvo_bolas = (estado->regra == REGRA_BOLA_MULTIPLA) ? MAX_BOLAS : 1;
    if (contar_bolas_ativas(estado) < alvo_bolas && !partida_terminou(estado)) {
        for (i = 0; i < MAX_BOLAS && contar_bolas_ativas(estado) < alvo_bolas; i++) {
            if (!estado->bolas[i].ativa) {
                int dir_lancamento;
                if (ultimo_pontuador == 2) {
                    dir_lancamento = -1;
                } else if (ultimo_pontuador == 1) {
                    dir_lancamento = 1;
                } else {
                    dir_lancamento = (i % 2 == 0) ? 1 : -1;
                }
                lancar_bola_no_slot(&estado->bolas[i], dir_lancamento, (double)((i - 1) * 55));
            }
        }
    }
}

static int exibir_pausa(Tela *tela, const EstadoPartida *estado, int em_campeonato) {
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        desenhar_cena_partida(estado);
        tela_desenhar_bloco_brilho(280, 185, 400, 170, CRIAR_COR(16, 18, 26), COR_BORDA_BRANCA, 2);
        tela_desenhar_texto_px(280, 202, 400, 36, "JOGO PAUSADO", 28, FW_BOLD, COR_PART_AMARELA, 0);
        tela_desenhar_texto_px(280, 250, 400, 28, "[P / Espaco] Continuar", 18, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(280,
                               285,
                               400,
                               28,
                               em_campeonato ? "[ESC / Q] Abandonar Torneio" : "[R] Reiniciar   |   [ESC / Q] Menu",
                               16,
                               FW_NORMAL,
                               COR_TEXTO_SUAVE,
                               0);
        tela_renderizar();

        if (capturar_pulso_vk('P') || capturar_pulso_vk(TECLA_ESPACO)) {
            limpar_pulsos_teclado();
            return 0;
        }
        if (!em_campeonato && capturar_pulso_vk('R')) {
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
    char titulo[72];
    char resumo[108];
    char tempo_str[24];
    char linha[64];
    CorRGB cor_item;

    if (estado->regra == REGRA_SOBREVIVENCIA) {
        formatar_tempo(estado->tempo_decorrido_ms, tempo_str);
        if (estado->modo == MODO_2_JOGADORES) {
            if (estado->pontos_j1 > estado->pontos_j2) {
                sprintf(titulo, "%s SOBREVIVEU!", estado->nome_j1);
            } else {
                sprintf(titulo, "%s SOBREVIVEU!", estado->nome_j2);
            }
        } else {
            sprintf(titulo, "FIM DA SOBREVIVENCIA!");
        }
        sprintf(resumo,
                "Tempo: %s   |   Defesas: %d   |   Maior Combo: %d",
                tempo_str,
                estado->total_rebatidas,
                estado->maior_combo);
    } else if (estado->regra == REGRA_INFINITO) {
        formatar_tempo(estado->tempo_decorrido_ms, tempo_str);
        sprintf(titulo, "SESSAO INFINITA ENCERRADA!");
        sprintf(resumo,
                "Placar: %d x %d   |   Tempo: %s   |   Vel. Max: %d%%",
                estado->pontos_j1,
                estado->pontos_j2,
                tempo_str,
                estado->maior_vel_pct);
    } else {
        if (estado->pontos_j1 > estado->pontos_j2) {
            sprintf(titulo, "VITORIA DE %s!", estado->nome_j1);
        } else {
            sprintf(titulo, "VITORIA DE %s!", estado->nome_j2);
        }
        sprintf(resumo,
                "Placar: %d x %d   |   Maior Rally: %d   |   Maior Combo: %d",
                estado->pontos_j1,
                estado->pontos_j2,
                estado->maior_rally,
                estado->maior_combo);
    }

    selecionado = 0;
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 75, JANELA_LARGURA, 50, titulo, 36, FW_BOLD, COR_DESTAQUE_MENU, 0);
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
                                       RegraPartida regra,
                                       int obstaculos_habilitados,
                                       int meta_override,
                                       const char *nome_j1,
                                       const char *nome_j2,
                                       TipoPoder poder_j1,
                                       TipoPoder poder_j2,
                                       int idx_cor_j1,
                                       int idx_cor_j2,
                                       int idx_cor_bola,
                                       int em_campeonato,
                                       int *vencedor_camp,
                                       int *placar1_camp,
                                       int *placar2_camp) {
    EstadoPartida estado;
    int acao_pausa;
    int solicitar_replay;
    double y_antes_j1;
    double y_antes_j2;
    unsigned long inicio_frame;
    unsigned long duracao;
    unsigned long pausa_inicio;

    inicializar_partida(&estado,
                        modo,
                        regra,
                        obstaculos_habilitados,
                        meta_override,
                        nome_j1,
                        nome_j2,
                        poder_j1,
                        poder_j2,
                        idx_cor_j1,
                        idx_cor_j2,
                        idx_cor_bola);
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
                inicializar_partida(&estado,
                                    modo,
                                    regra,
                                    obstaculos_habilitados,
                                    meta_override,
                                    nome_j1,
                                    nome_j2,
                                    poder_j1,
                                    poder_j2,
                                    idx_cor_j1,
                                    idx_cor_j2,
                                    idx_cor_bola);
                limpar_pulsos_teclado();
            } else if (acao_pausa == 2) {
                return ACAO_MENU;
            }
        } else if (capturar_pulso_vk(TECLA_ESC) || capturar_pulso_vk('Q')) {
            if (estado.regra == REGRA_INFINITO && !em_campeonato) {
                return exibir_fim_partida(tela, &estado);
            }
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

        /* Movimentacao continua simultanea e calculo da velocidade da raquete */
        y_antes_j1 = estado.j1.y;
        if (tela_tecla_pressionada('W')) {
            tela_mover_raquete(&estado.j1, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
        }
        if (tela_tecla_pressionada('S')) {
            tela_mover_raquete(&estado.j1, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
        }

        if (estado.modo == MODO_2_JOGADORES) {
            estado.vel_y_j1 = estado.j1.y - y_antes_j1;
            y_antes_j2 = estado.j2.y;
            if (tela_tecla_pressionada(TECLA_CIMA)) {
                tela_mover_raquete(&estado.j2, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada(TECLA_BAIXO)) {
                tela_mover_raquete(&estado.j2, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            estado.vel_y_j2 = estado.j2.y - y_antes_j2;
        } else {
            if (tela_tecla_pressionada(TECLA_CIMA)) {
                tela_mover_raquete(&estado.j1, -RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            if (tela_tecla_pressionada(TECLA_BAIXO)) {
                tela_mover_raquete(&estado.j1, RAQUETE_VEL, ARENA_TOP, ARENA_BOTTOM);
            }
            estado.vel_y_j1 = estado.j1.y - y_antes_j1;
            atualizar_cpu(&estado);
        }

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
                    *placar1_camp = estado.pontos_j1;
                }
                if (placar2_camp != NULL) {
                    *placar2_camp = estado.pontos_j2;
                }
                if (vencedor_camp != NULL) {
                    *vencedor_camp = (estado.pontos_j1 > estado.pontos_j2) ? 1 : 2;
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

/*
 * Tela pre-partida para configurar Modo de Jogo, Obstaculos, Poderes e Cores.
 */
static int exibir_configuracao_partida(Tela *tela,
                                       ModoJogo modo,
                                       RegraPartida *regra,
                                       int *obstaculos_habilitados,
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
    int r_idx;
    int obs_on;
    int linha_j1;
    int linha_j2;
    char titulo_j2[40];
    char buf_regra[72];
    char buf_p1[48];
    char buf_c1[48];
    char buf_p2[48];
    char buf_c2[48];
    char buf_cb[64];
    const char *desc_l1_p1;
    const char *desc_l2_p1;
    const char *desc_l1_p2;
    const char *desc_l2_p2;

    p1 = (int)(*poder_j1);
    p2 = (int)(*poder_j2);
    c1 = *idx_cor_j1;
    c2 = *idx_cor_j2;
    cb = *idx_cor_bola;
    r_idx = (int)(*regra);
    obs_on = *obstaculos_habilitados;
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

        tela_desenhar_texto_px(0, 16, JANELA_LARGURA, 34, "CONFIGURAR PARTIDA", 28, FW_BOLD, COR_BORDA_BRANCA, 0);

        /* Caixa Superior - Modo de Jogo e Obstaculos */
        tela_desenhar_bloco_brilho(80, 54, 800, 52, COR_CARTAO_FUNDO, COR_DESTAQUE_MENU, 2);
        sprintf(buf_regra,
                "MODO: < %s >   |   OBSTACULOS [O]: %s",
                obter_nome_regra((RegraPartida)r_idx),
                obs_on ? "ATIVOS" : "DESATIVADOS");
        tela_desenhar_texto_px(80, 58, 800, 24, buf_regra, 17, FW_BOLD, COR_DESTAQUE_MENU, 0);
        tela_desenhar_texto_px(80,
                               82,
                               800,
                               20,
                               obter_descricao_regra((RegraPartida)r_idx),
                               13,
                               FW_NORMAL,
                               COR_BORDA_BRANCA,
                               0);

        /* Cartao Esquerdo - Jogador 1 */
        tela_desenhar_bloco_brilho(56, 118, 404, 256, COR_CARTAO_FUNDO, PALETA_CORES[c1].brilho, 3);
        tela_desenhar_texto_px(56, 128, 404, 26, "JOGADOR 1", 21, FW_BOLD, PALETA_CORES[c1].nucleo, 0);
        tela_desenhar_bloco_brilho(82, 176, 12, 72, PALETA_CORES[c1].nucleo, PALETA_CORES[c1].brilho, 3);

        if ((RegraPartida)r_idx == REGRA_SEM_HABILIDADES) {
            sprintf(buf_p1, "BLOQUEADO (MODO PURO)");
        } else if ((RegraPartida)r_idx == REGRA_CAOS) {
            sprintf(buf_p1, "ALEATORIO (MODO CAOS)");
        } else {
            sprintf(buf_p1, "< %s >", obter_nome_poder((TipoPoder)p1));
        }
        sprintf(buf_c1, "< %s >", PALETA_CORES[c1].nome);

        tela_desenhar_texto_px(110, 160, 330, 18, "PODER ESPECIAL:", 12, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(110,
                               180,
                               330,
                               26,
                               buf_p1,
                               18,
                               FW_BOLD,
                               (linha_j1 == 0) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                               0);

        tela_desenhar_texto_px(110, 214, 330, 18, "COR DO JOGADOR:", 12, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(110,
                               234,
                               330,
                               26,
                               buf_c1,
                               18,
                               FW_BOLD,
                               (linha_j1 == 1) ? COR_PART_AMARELA : PALETA_CORES[c1].nucleo,
                               0);

        if ((RegraPartida)r_idx == REGRA_SEM_HABILIDADES) {
            desc_l1_p1 = "Sem poderes especiais nesta partida.";
            desc_l2_p1 = "Use efeito curva nas pontas da raquete!";
        } else if ((RegraPartida)r_idx == REGRA_CAOS) {
            desc_l1_p1 = "Poderes aleatorios surgem sozinhos";
            desc_l2_p1 = "a cada poucos segundos na arena!";
        } else {
            obter_descricao_poder((TipoPoder)p1, &desc_l1_p1, &desc_l2_p1);
        }
        tela_desenhar_texto_px(56, 274, 404, 18, desc_l1_p1, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(56, 294, 404, 18, desc_l2_p1, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(56, 340, 404, 20, "[W / S] Linha   |   [A / D] Trocar", 14, FW_BOLD, PALETA_CORES[c1].nucleo, 0);

        /* Cartao Direito - Jogador 2 / CPU */
        tela_desenhar_bloco_brilho(500, 118, 404, 256, COR_CARTAO_FUNDO, PALETA_CORES[c2].brilho, 3);
        tela_desenhar_texto_px(500, 128, 404, 26, titulo_j2, 21, FW_BOLD, PALETA_CORES[c2].nucleo, 0);
        tela_desenhar_bloco_brilho(866, 176, 12, 72, PALETA_CORES[c2].nucleo, PALETA_CORES[c2].brilho, 3);

        if ((RegraPartida)r_idx == REGRA_SEM_HABILIDADES) {
            sprintf(buf_p2, "BLOQUEADO (MODO PURO)");
        } else if ((RegraPartida)r_idx == REGRA_CAOS) {
            sprintf(buf_p2, "ALEATORIO (MODO CAOS)");
        } else {
            sprintf(buf_p2, "< %s >", obter_nome_poder((TipoPoder)p2));
        }
        sprintf(buf_c2, "< %s >", PALETA_CORES[c2].nome);

        tela_desenhar_texto_px(520, 160, 330, 18, "PODER ESPECIAL:", 12, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(520,
                               180,
                               330,
                               26,
                               buf_p2,
                               18,
                               FW_BOLD,
                               (linha_j2 == 0) ? COR_PART_AMARELA : COR_BORDA_BRANCA,
                               0);

        tela_desenhar_texto_px(520, 214, 330, 18, "COR DO JOGADOR:", 12, FW_BOLD, COR_TEXTO_SUAVE, 0);
        tela_desenhar_texto_px(520,
                               234,
                               330,
                               26,
                               buf_c2,
                               18,
                               FW_BOLD,
                               (linha_j2 == 1) ? COR_PART_AMARELA : PALETA_CORES[c2].nucleo,
                               0);

        if ((RegraPartida)r_idx == REGRA_SEM_HABILIDADES) {
            desc_l1_p2 = "Sem poderes especiais nesta partida.";
            desc_l2_p2 = "Use efeito curva nas pontas da raquete!";
        } else if ((RegraPartida)r_idx == REGRA_CAOS) {
            desc_l1_p2 = "Poderes aleatorios surgem sozinhos";
            desc_l2_p2 = "a cada poucos segundos na arena!";
        } else {
            obter_descricao_poder((TipoPoder)p2, &desc_l1_p2, &desc_l2_p2);
        }
        tela_desenhar_texto_px(500, 274, 404, 18, desc_l1_p2, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(500, 294, 404, 18, desc_l2_p2, 14, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(500, 340, 404, 20, "[Cima / Baixo] Linha   |   [Esq / Dir] Trocar", 14, FW_BOLD, PALETA_CORES[c2].nucleo, 0);

        /* Caixa Inferior - Cor da Bola */
        tela_desenhar_bloco_brilho(220, 388, 520, 64, COR_CARTAO_FUNDO, PALETA_CORES[cb].brilho, 2);
        tela_desenhar_bloco_brilho(250, 412, 14, 14, PALETA_CORES[cb].nucleo, PALETA_CORES[cb].brilho, 3);
        sprintf(buf_cb, "COR DA BOLA:  < %s >", PALETA_CORES[cb].nome);
        tela_desenhar_texto_px(268, 396, 440, 24, buf_cb, 17, FW_BOLD, PALETA_CORES[cb].nucleo, 0);
        tela_desenhar_texto_px(268, 424, 440, 20, "[Q / E] Cor da Bola   |   [TAB] Modo   |   [O] Obstaculos", 13, FW_NORMAL, COR_TEXTO_SUAVE, 0);

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 32,
                               JANELA_LARGURA,
                               22,
                               "[ENTER] Iniciar Partida      |      [TAB] Modo      |      [O] Obstaculos      |      [ESC] Voltar",
                               15,
                               FW_BOLD,
                               COR_DESTAQUE_MENU,
                               0);

        tela_renderizar();

        if (capturar_pulso_vk(VK_TAB)) {
            r_idx = (r_idx + 1) % NUM_REGRAS;
        }
        if (capturar_pulso_vk('O')) {
            obs_on = 1 - obs_on;
        }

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

        if (capturar_pulso_vk('Q')) {
            cb = (cb + NUM_CORES_CUSTOM - 1) % NUM_CORES_CUSTOM;
        } else if (capturar_pulso_vk('E')) {
            cb = (cb + 1) % NUM_CORES_CUSTOM;
        }

        if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            *regra = (RegraPartida)r_idx;
            *obstaculos_habilitados = obs_on;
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

/*
 * Modo Campeonato: torneio eliminatorio de 4 ou 8 jogadores.
 */
static void executar_campeonato(Tela *tela,
                                int obstaculos_habilitados,
                                TipoPoder poder_padrao_j1,
                                TipoPoder poder_padrao_j2,
                                int idx_cor_bola) {
    int num_jogadores;
    int cursor;
    int i;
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
    ModoJogo modo_partida;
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
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 26, JANELA_LARGURA, 38, "CAMPEONATO ELIMINATORIO", 30, FW_BOLD, COR_PART_AMARELA, 0);

        sprintf(linha, "FORMATO DO TORNEIO:  < %d JOGADORES >", num_jogadores);
        tela_desenhar_texto_px(0, 72, JANELA_LARGURA, 28, linha, 20, FW_BOLD, COR_DESTAQUE_MENU, 0);

        for (i = 0; i < num_jogadores; i++) {
            sprintf(linha,
                    "%s %s  [%s]  -  Cor: %s",
                    (i == cursor) ? ">>" : "  ",
                    nomes[i],
                    e_cpu[i] ? "CPU" : "HUMANO",
                    PALETA_CORES[cor_jogador[i]].nome);
            tela_desenhar_texto_px(160,
                                   116 + (i * 40),
                                   640,
                                   32,
                                   linha,
                                   18,
                                   FW_BOLD,
                                   (i == cursor) ? COR_PART_AMARELA : PALETA_CORES[cor_jogador[i]].nucleo,
                                   -1);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 64,
                               JANELA_LARGURA,
                               22,
                               "[W / S] Selecionar Jogador   |   [ESPACO] Humano / CPU   |   [C] Cor",
                               14,
                               FW_NORMAL,
                               COR_BORDA_BRANCA,
                               0);
        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 36,
                               JANELA_LARGURA,
                               24,
                               "[A / D] 4 ou 8 Jogadores   |   [ENTER] Iniciar Torneio   |   [ESC] Voltar",
                               15,
                               FW_BOLD,
                               COR_DESTAQUE_MENU,
                               0);

        tela_renderizar();

        if (capturar_pulso_vk('A') || capturar_pulso_vk('D') || capturar_pulso_vk(VK_LEFT) || capturar_pulso_vk(VK_RIGHT)) {
            num_jogadores = (num_jogadores == 4) ? 8 : 4;
            if (cursor >= num_jogadores) {
                cursor = 0;
            }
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
                tela_limpar(COR_FUNDO_ESCURO);
                tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
                tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
                tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
                tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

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

                tela_desenhar_texto_px(0,
                                       ARENA_BOTTOM - 40,
                                       JANELA_LARGURA,
                                       26,
                                       "[ENTER] Jogar Partida Atual      |      [ESC] Encerrar Campeonato",
                                       16,
                                       FW_BOLD,
                                       COR_BORDA_BRANCA,
                                       0);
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

            if (!e_cpu[p1] && !e_cpu[p2]) {
                modo_partida = MODO_2_JOGADORES;
            } else {
                modo_partida = MODO_CPU_MEDIO;
            }

            vencedor_slot = 1;
            g1 = 0;
            g2 = 0;
            acao = executar_partida(tela,
                                    modo_partida,
                                    REGRA_CLASSICO,
                                    obstaculos_habilitados,
                                    5,
                                    nomes[p1],
                                    nomes[p2],
                                    poder_padrao_j1,
                                    poder_padrao_j2,
                                    cor_jogador[p1],
                                    cor_jogador[p2],
                                    idx_cor_bola,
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
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 110, JANELA_LARGURA, 44, "CAMPEAO DO TORNEIO!", 36, FW_BOLD, COR_PART_AMARELA, 0);
        sprintf(linha, "%s", nomes[campeao]);
        tela_desenhar_texto_px(0, 180, JANELA_LARGURA, 56, linha, 46, FW_BOLD, PALETA_CORES[cor_jogador[campeao]].nucleo, 0);
        tela_desenhar_texto_px(0, 270, JANELA_LARGURA, 28, "Venceu todas as fases eliminatorias!", 19, FW_NORMAL, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(0, 420, JANELA_LARGURA, 28, "Pressione ENTER ou ESC para voltar ao Menu Principal", 17, FW_BOLD, COR_DESTAQUE_MENU, 0);
        tela_renderizar();

        if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO) || capturar_pulso_vk(TECLA_ESC)) {
            return;
        }
        tela_aguardar_ms(16);
    }
}

static void exibir_instrucoes(Tela *tela) {
    limpar_pulsos_teclado();

    while (tela_processar_eventos(tela)) {
        tela_limpar(COR_FUNDO_ESCURO);
        tela_desenhar_retangulo_px(0, 0, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_BOTTOM, JANELA_LARGURA, BORDA_H_ALTURA, COR_BORDA_BRANCA);
        tela_desenhar_retangulo_px(0, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_ESQ);
        tela_desenhar_retangulo_px(ARENA_RIGHT, ARENA_TOP, FAIXA_LATERAL_LARG, ARENA_BOTTOM - ARENA_TOP, COR_FAIXA_DIR);

        tela_desenhar_texto_px(0, 22, JANELA_LARGURA, 34, "GUIA COMPLETO DO PONG NEON", 28, FW_BOLD, COR_DESTAQUE_MENU, 0);

        tela_desenhar_texto_px(60, 68, 840, 22, "J1: Mover [W / S] | Poder [E / D]     ||     J2: Mover [Cima / Baixo] | Poder [Seta Esq]", 15, FW_BOLD, COR_BORDA_BRANCA, 0);

        /* Coluna Esquerda: Modos e Mecanicas */
        tela_desenhar_texto_px(60, 102, 410, 22, "MODOS E NOVAS MECANICAS:", 15, FW_BOLD, COR_PART_AMARELA, -1);
        tela_desenhar_texto_px(60, 126, 410, 20, "- 8 Modos [TAB]: Sobrevivencia, 1o a 10, Caos...", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 148, 410, 20, "- Combos: 4 rebatidas seguidas carregam poder!", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 170, 410, 20, "- Efeito Curva: acerte nas pontas da raquete", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 192, 410, 20, "- Obstaculos [O]: blocos moveis no centro", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 214, 410, 20, "- Bolas Especiais: Zigue-Zague, Turbo e Fantasma", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 236, 410, 20, "- Power-ups: itens colecionaveis surgem no campo", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 258, 410, 20, "- Provocacoes e Replay: gols de destaque", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(60, 280, 410, 20, "- Campeonato: torneio eliminatorio 4 ou 8P", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);

        /* Coluna Direita: 11 Poderes */
        tela_desenhar_texto_px(500, 102, 410, 22, "11 PODERES ESPECIAIS:", 15, FW_BOLD, COR_PART_CIANO, -1);
        tela_desenhar_texto_px(500, 126, 410, 20, "- Super Bola | Parede | Bola Dupla | Raio", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 148, 410, 20, "- Escudo de Gol: evita 1 gol (1x por jogo)", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 170, 410, 20, "- Tempo Lento: desacelera a bola", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 192, 410, 20, "- Portal Espacial: teleporta a bola", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 214, 410, 20, "- Encolher Rival: diminui raquete inimiga", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 236, 410, 20, "- Ima Magnetico: atrai bola p/ sua raquete", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 258, 410, 20, "- Bola Flamejante: atravessa raquete 1x", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);
        tela_desenhar_texto_px(500, 280, 410, 20, "- Invisibilidade: oculta a bola por 1s", 14, FW_NORMAL, COR_TEXTO_SUAVE, -1);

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
    RegraPartida regra;
    int obstaculos_habilitados;
    TipoPoder poder_j1;
    TipoPoder poder_j2;
    int idx_cor_j1;
    int idx_cor_j2;
    int idx_cor_bola;
    Estrela estrelas_menu[MAX_ESTRELAS];
    char linha[64];
    CorRGB cor_item;
    const char *opcoes[7] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "Modo Campeonato (Eliminatorias 4 / 8P)",
        "Instrucoes, Modos e Poderes",
        "Sair"
    };

    srand((unsigned int)time(NULL));
    if (!tela_inicializar(&tela, "PONG NEON - Engine Grafica 2D (ANSI C)")) {
        return 1;
    }

    inicializar_estrelas(estrelas_menu);
    selecionado = 0;
    regra = REGRA_CLASSICO;
    obstaculos_habilitados = 1;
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

        tela_desenhar_texto_px(0, 38, JANELA_LARGURA, 54, "P O N G", 50, FW_BOLD, COR_BORDA_BRANCA, 0);
        tela_desenhar_texto_px(0, 96, JANELA_LARGURA, 26, "ARCADE NEON EDITION  |  ANSI C + WIN32 GDI", 15, FW_NORMAL, COR_DESTAQUE_MENU, 0);

        for (i = 0; i < 7; i++) {
            if (i == selecionado) {
                sprintf(linha, ">>  %s  <<", opcoes[i]);
                cor_item = COR_PART_AMARELA;
            } else {
                sprintf(linha, "%s", opcoes[i]);
                cor_item = COR_TEXTO_SUAVE;
            }
            tela_desenhar_texto_px(0, 148 + (i * 42), JANELA_LARGURA, 32, linha, 20, FW_BOLD, cor_item, 0);
        }

        tela_desenhar_texto_px(0,
                               ARENA_BOTTOM - 36,
                               JANELA_LARGURA,
                               24,
                               "[Setas / W / S] Navegar    [Enter] Confirmar    [ESC] Sair",
                               15,
                               FW_NORMAL,
                               COR_TEXTO_SUAVE,
                               0);

        tela_renderizar();

        if (capturar_pulso_vk(TECLA_CIMA) || capturar_pulso_vk('W')) {
            selecionado = (selecionado + 6) % 7;
        } else if (capturar_pulso_vk(TECLA_BAIXO) || capturar_pulso_vk('S')) {
            selecionado = (selecionado + 1) % 7;
        } else if (capturar_pulso_vk(TECLA_ENTER) || capturar_pulso_vk(TECLA_ESPACO)) {
            if (selecionado == 6) {
                break;
            }
            if (selecionado == 5) {
                exibir_instrucoes(&tela);
                limpar_pulsos_teclado();
                continue;
            }
            if (selecionado == 4) {
                executar_campeonato(&tela, obstaculos_habilitados, poder_j1, poder_j2, idx_cor_bola);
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
                                             &regra,
                                             &obstaculos_habilitados,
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
                                        regra,
                                        obstaculos_habilitados,
                                        0,
                                        NULL,
                                        NULL,
                                        poder_j1,
                                        poder_j2,
                                        idx_cor_j1,
                                        idx_cor_j2,
                                        idx_cor_bola,
                                        0,
                                        NULL,
                                        NULL,
                                        NULL);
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