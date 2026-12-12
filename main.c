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

/* Configuracoes gerais da partida */
#define META_PONTOS 7
#define ALVO_FRAME_SEG (1.0 / 60.0)
#define DT_MAXIMO_SEG 0.05
#define RASTRO_MAX 3

/*
 * Proporcao visual dos caracteres no terminal (~1:2 largura/altura).
 * Compensa o eixo vertical para que diagonais tenham inclinacao natural.
 */
#define ASPECTO_TERMINAL 0.50

/* Velocidades em unidades por segundo (independentes do FPS via delta time) */
#define VELOCIDADE_BOLA_SEG 44.0
#define INCREMENTO_VELOCIDADE 0.07
#define FATOR_VELOCIDADE_MAX 1.85
#define ANGULO_MAX_RAD 0.85

/* Velocidade das raquetes em linhas por segundo */
#define VELOCIDADE_RAQUETE_JOGADOR_SEG 26.0
#define VELOCIDADE_CPU_FACIL_SEG 14.0
#define VELOCIDADE_CPU_MEDIO_SEG 21.0
#define VELOCIDADE_CPU_DIFICIL_SEG 30.0

typedef enum {
    MODO_CPU_FACIL = 0,
    MODO_CPU_MEDIO = 1,
    MODO_CPU_DIFICIL = 2,
    MODO_2_JOGADORES = 3
} ModoJogo;

typedef enum {
    ACAO_MENU = 0,
    ACAO_REINICIAR = 1,
    ACAO_SAIR = 2
} AcaoPosPartida;

typedef struct {
    int quadra_lin_ini;
    int quadra_lin_fim;
    int quadra_col_ini;
    int quadra_col_fim;
    int arena_lin_min;
    int arena_lin_max;
    int arena_col_min;
    int arena_col_max;
    int meio_col;
    int meio_lin;
    int raquete_j1_x;
    int raquete_j2_x;
    int raquete_altura;
} LimitesQuadra;

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double fator_velocidade;
    int rastro_x[RASTRO_MAX];
    int rastro_y[RASTRO_MAX];
    int rastro_qtd;
} Bola;

typedef struct {
    ModoJogo modo;
    LimitesQuadra lim;
    Raquete raquete_j1;
    Raquete raquete_j2;
    double y_j1_continuo;
    double y_j2_continuo;
    Bola bola;
    int pontos_j1;
    int pontos_j2;
    int rally_atual;
    int maior_rally;
    int maior_velocidade_pct;
    double tempo_ia;
    double flash_borda_sup;
    double flash_borda_inf;
} EstadoPartida;

/*
 * Calcula os limites da arena de acordo com as dimensoes ativas da Tela.
 */
static void calcular_limites_quadra(const Tela *tela, LimitesQuadra *lim) {
    lim->quadra_lin_ini = 2;
    lim->quadra_lin_fim = tela->linhas - 2;
    lim->quadra_col_ini = 1;
    lim->quadra_col_fim = tela->colunas - 2;

    lim->arena_lin_min = lim->quadra_lin_ini + 1;
    lim->arena_lin_max = lim->quadra_lin_fim - 1;
    lim->arena_col_min = lim->quadra_col_ini + 1;
    lim->arena_col_max = lim->quadra_col_fim - 1;

    lim->meio_col = (lim->quadra_col_ini + lim->quadra_col_fim) / 2;
    lim->meio_lin = (lim->arena_lin_min + lim->arena_lin_max) / 2;

    lim->raquete_j1_x = lim->arena_col_min + 1;
    lim->raquete_j2_x = lim->arena_col_max - 1;
    lim->raquete_altura = (tela->linhas >= 28) ? 5 : 4;
}

/*
 * Limpa o historico de rastro da bola.
 */
static void limpar_rastro_bola(Bola *bola) {
    int i;

    bola->rastro_qtd = 0;
    for (i = 0; i < RASTRO_MAX; i++) {
        bola->rastro_x[i] = (int)(bola->x + 0.5);
        bola->rastro_y[i] = (int)(bola->y + 0.5);
    }
}

/*
 * Registra a posicao inteira atual da bola no rastro quando ela muda de celula.
 */
static void registrar_rastro_bola(Bola *bola, int pos_x, int pos_y) {
    int i;

    if (bola->rastro_qtd > 0 &&
        bola->rastro_x[0] == pos_x &&
        bola->rastro_y[0] == pos_y) {
        return;
    }

    for (i = RASTRO_MAX - 1; i > 0; i--) {
        bola->rastro_x[i] = bola->rastro_x[i - 1];
        bola->rastro_y[i] = bola->rastro_y[i - 1];
    }
    bola->rastro_x[0] = pos_x;
    bola->rastro_y[0] = pos_y;

    if (bola->rastro_qtd < RASTRO_MAX) {
        bola->rastro_qtd++;
    }
}

/*
 * Reposiciona a bola no centro da quadra e define velocidade continua nos dois
 * eixos (em celulas/segundo), compensando a proporcao dos caracteres.
 */
static void lancar_bola(Bola *bola, const LimitesQuadra *lim, int direcao_horizontal) {
    double angulo;
    int sinal_vertical;

    bola->x = (double)lim->meio_col;
    bola->y = (double)lim->meio_lin;
    bola->fator_velocidade = 1.0;

    /* Angulo visual entre 20 e 40 graus para diagonais naturais */
    angulo = ((double)(20 + (rand() % 21))) * 3.14159265 / 180.0;
    sinal_vertical = (rand() % 2 == 0) ? 1 : -1;

    bola->vx = (double)direcao_horizontal * VELOCIDADE_BOLA_SEG * cos(angulo);
    bola->vy = (double)sinal_vertical * VELOCIDADE_BOLA_SEG * sin(angulo) * ASPECTO_TERMINAL;

    limpar_rastro_bola(bola);
}

/*
 * Inicializa todos os dados de uma nova partida conforme o modo e tamanho da tela.
 */
static void inicializar_partida(const Tela *tela, EstadoPartida *estado, ModoJogo modo) {
    int y_inicial;

    calcular_limites_quadra(tela, &estado->lim);

    estado->modo = modo;
    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->maior_velocidade_pct = 100;
    estado->tempo_ia = 0.0;
    estado->flash_borda_sup = 0.0;
    estado->flash_borda_inf = 0.0;

    y_inicial = estado->lim.meio_lin - (estado->lim.raquete_altura / 2);
    tela_inicializar_raquete(&estado->raquete_j1,
                             estado->lim.raquete_j1_x,
                             y_inicial,
                             estado->lim.raquete_altura,
                             COR_RAQUETE_1,
                             '#');
    tela_inicializar_raquete(&estado->raquete_j2,
                             estado->lim.raquete_j2_x,
                             y_inicial,
                             estado->lim.raquete_altura,
                             COR_RAQUETE_2,
                             '#');

    estado->y_j1_continuo = (double)y_inicial;
    estado->y_j2_continuo = (double)y_inicial;

    lancar_bola(&estado->bola, &estado->lim, (rand() % 2 == 0) ? 1 : -1);
}

/*
 * Retorna o nome exibido para o segundo participante conforme o modo.
 */
static const char *obter_nome_j2(ModoJogo modo) {
    if (modo == MODO_CPU_FACIL) {
        return "CPU (FACIL)";
    }
    if (modo == MODO_CPU_MEDIO) {
        return "CPU (MEDIO)";
    }
    if (modo == MODO_CPU_DIFICIL) {
        return "CPU (DIFIC)";
    }
    return "JOGADOR 2";
}

/*
 * Arredonda a posicao continua da bola apenas no momento de desenhar na matriz.
 */
static void desenhar_bola_com_rastro(Tela *tela, const Bola *bola) {
    int i;
    int bx;
    int by;
    char ch_rastro;

    for (i = bola->rastro_qtd - 1; i >= 1; i--) {
        ch_rastro = (i == 1) ? '*' : '.';
        tela_definir_caractere(tela,
                               bola->rastro_y[i],
                               bola->rastro_x[i],
                               ch_rastro,
                               COR_REDE);
    }

    bx = (int)(bola->x + 0.5);
    by = (int)(bola->y + 0.5);
    tela_definir_caractere(tela, by, bx, 'O', COR_BOLA);
}

/*
 * Renderiza toda a cena da partida na matriz logica da bibtela.
 */
static void desenhar_cena_completa(Tela *tela,
                                   const EstadoPartida *estado,
                                   int cor_placar,
                                   int cor_info,
                                   int mostrar_bola) {
    int c;
    int velocidade_pct;

    tela_limpar_matriz(tela);

    velocidade_pct = (int)(estado->bola.fator_velocidade * 100.0 + 0.5);
    tela_desenhar_placar_destaque(tela,
                                  estado->pontos_j1,
                                  estado->pontos_j2,
                                  "JOGADOR 1",
                                  obter_nome_j2(estado->modo),
                                  velocidade_pct,
                                  estado->rally_atual,
                                  META_PONTOS,
                                  cor_placar,
                                  cor_info);

    /* Quadra principal */
    tela_desenhar_retangulo(tela,
                            estado->lim.quadra_lin_ini,
                            estado->lim.quadra_col_ini,
                            estado->lim.quadra_lin_fim,
                            estado->lim.quadra_col_fim,
                            '-',
                            '|',
                            '+',
                            COR_BORDA);

    /* Efeito visual breve ao quicar nas bordas superior ou inferior */
    if (estado->flash_borda_sup > 0.0) {
        for (c = estado->lim.quadra_col_ini + 1; c < estado->lim.quadra_col_fim; c++) {
            tela_definir_caractere(tela, estado->lim.quadra_lin_ini, c, '=', COR_PLACAR);
        }
    }
    if (estado->flash_borda_inf > 0.0) {
        for (c = estado->lim.quadra_col_ini + 1; c < estado->lim.quadra_col_fim; c++) {
            tela_definir_caractere(tela, estado->lim.quadra_lin_fim, c, '=', COR_PLACAR);
        }
    }

    /* Rede central */
    tela_desenhar_linha_vertical_pontilhada(tela,
                                            estado->lim.arena_lin_min,
                                            estado->lim.arena_lin_max,
                                            estado->lim.meio_col,
                                            ':',
                                            COR_REDE);

    /* Raquetes e bola */
    tela_desenhar_raquete(tela, &estado->raquete_j1);
    tela_desenhar_raquete(tela, &estado->raquete_j2);
    if (mostrar_bola) {
        desenhar_bola_com_rastro(tela, &estado->bola);
    }

    /* Barra de instrucoes rapidas na ultima linha */
    if (estado->modo == MODO_2_JOGADORES) {
        tela_escrever_centralizado(
            tela,
            tela->linhas - 1,
            "[W/S] J1   [Setas] J2   [P] Pausar   [ESC/Q] Menu",
            COR_TITULO);
    } else {
        tela_escrever_centralizado(
            tela,
            tela->linhas - 1,
            "[W/S ou Setas] Mover Raquete   [P] Pausar   [ESC/Q] Menu",
            COR_TITULO);
    }
}

static void desenhar_cena_partida(Tela *tela, const EstadoPartida *estado) {
    desenhar_cena_completa(tela, estado, COR_PLACAR, COR_TITULO, 1);
}

/*
 * Sincroniza uma posicao continua (double) com a raquete inteira, utilizando
 * tela_mover_raquete para garantir que ela nunca ultrapasse os limites.
 */
static void mover_raquete_continuo(Raquete *raquete,
                                   double *y_continuo,
                                   int direcao,
                                   double velocidade_seg,
                                   double dt,
                                   int lin_min,
                                   int lin_max) {
    int y_maximo;
    int alvo_y;
    int delta;

    if (direcao == 0) {
        return;
    }

    y_maximo = lin_max - raquete->altura + 1;
    *y_continuo += (double)direcao * velocidade_seg * dt;

    if (*y_continuo < (double)lin_min) {
        *y_continuo = (double)lin_min;
    } else if (*y_continuo > (double)y_maximo) {
        *y_continuo = (double)y_maximo;
    }

    alvo_y = (int)(*y_continuo + 0.5);
    delta = alvo_y - raquete->y;
    if (delta != 0) {
        tela_mover_raquete(raquete, delta, lin_min, lin_max);
    }
}

/*
 * Aplica rebote na raquete com variacao de angulo conforme o ponto de impacto,
 * compensacao de proporcao do terminal e aceleracao gradual.
 */
static void aplicar_rebote_raquete(EstadoPartida *estado,
                                   const Raquete *raquete,
                                   int nova_direcao_x) {
    double centro_raquete;
    double metade_altura;
    double impacto_rel;
    double angulo;
    int velocidade_pct;

    centro_raquete = (double)raquete->y + ((double)(raquete->altura - 1) / 2.0);
    metade_altura = (double)raquete->altura / 2.0;
    impacto_rel = (estado->bola.y - centro_raquete) / metade_altura;

    if (impacto_rel < -1.0) {
        impacto_rel = -1.0;
    } else if (impacto_rel > 1.0) {
        impacto_rel = 1.0;
    }

    /* Evita rebotes 100% horizontais monotonos mantendo um leve desvio */
    if (fabs(impacto_rel) < 0.08) {
        impacto_rel = (estado->bola.vy >= 0.0) ? 0.14 : -0.14;
    }

    angulo = impacto_rel * ANGULO_MAX_RAD;
    estado->bola.vx = (double)nova_direcao_x * VELOCIDADE_BOLA_SEG * cos(angulo);
    estado->bola.vy = VELOCIDADE_BOLA_SEG * sin(angulo) * ASPECTO_TERMINAL;

    if (estado->bola.fator_velocidade < FATOR_VELOCIDADE_MAX) {
        estado->bola.fator_velocidade += INCREMENTO_VELOCIDADE;
        if (estado->bola.fator_velocidade > FATOR_VELOCIDADE_MAX) {
            estado->bola.fator_velocidade = FATOR_VELOCIDADE_MAX;
        }
    }

    estado->rally_atual++;
    if (estado->rally_atual > estado->maior_rally) {
        estado->maior_rally = estado->rally_atual;
    }

    velocidade_pct = (int)(estado->bola.fator_velocidade * 100.0 + 0.5);
    if (velocidade_pct > estado->maior_velocidade_pct) {
        estado->maior_velocidade_pct = velocidade_pct;
    }
}

/*
 * Controla a movimentacao continua da CPU em tempo real (delta time).
 */
static void atualizar_cpu(EstadoPartida *estado, double dt) {
    double centro_cpu;
    double alvo_y;
    double vel_cpu;
    int coluna_ativacao;
    int dir_cpu;

    estado->tempo_ia += dt;

    if (estado->modo == MODO_CPU_FACIL) {
        vel_cpu = VELOCIDADE_CPU_FACIL_SEG;
        coluna_ativacao = estado->lim.meio_col + 4;
    } else if (estado->modo == MODO_CPU_MEDIO) {
        vel_cpu = VELOCIDADE_CPU_MEDIO_SEG;
        coluna_ativacao = estado->lim.meio_col - 12;
    } else {
        vel_cpu = VELOCIDADE_CPU_DIFICIL_SEG;
        coluna_ativacao = estado->lim.arena_col_min;
    }

    centro_cpu = estado->y_j2_continuo + ((double)(estado->raquete_j2.altura - 1) / 2.0);

    if (estado->bola.vx > 0.0 && estado->bola.x >= (double)coluna_ativacao) {
        alvo_y = estado->bola.y;
        if (estado->modo == MODO_CPU_DIFICIL) {
            alvo_y += estado->bola.vy * 0.08;
        } else if (estado->modo == MODO_CPU_FACIL) {
            alvo_y += sin(estado->tempo_ia * 3.0) * 1.2;
        }
    } else {
        alvo_y = (double)estado->lim.meio_lin;
    }

    dir_cpu = 0;
    if (alvo_y < centro_cpu - 0.35) {
        dir_cpu = -1;
    } else if (alvo_y > centro_cpu + 0.35) {
        dir_cpu = 1;
    }

    mover_raquete_continuo(&estado->raquete_j2,
                           &estado->y_j2_continuo,
                           dir_cpu,
                           vel_cpu,
                           dt,
                           estado->lim.arena_lin_min,
                           estado->lim.arena_lin_max);
}

/*
 * Executa animacao curta quando a bola marca ponto na lateral esquerda ou direita:
 * explode a bola em particulas no ponto de impacto e pisca a borda lateral + placar.
 */
static void animar_ponto_lateral(Tela *tela,
                                 const EstadoPartida *estado,
                                 int impacto_x,
                                 int impacto_y,
                                 int lateral_direita,
                                 int cor_vencedor,
                                 const char *mensagem_ponto) {
    static const int dx[8] = { -1, 1, 0, 0, -1, 1, -1, 1 };
    static const int dy[8] = { 0, 0, -1, 1, -1, -1, 1, 1 };
    int frame;
    int i;
    int l;
    int raio;
    int px;
    int py;
    int borda_col;
    int piscar_ativo;
    int cor_placar_frame;
    int cor_info_frame;
    int cor_borda_frame;
    char ch_borda;
    char ch_particula;

    borda_col = lateral_direita ? estado->lim.quadra_col_fim : estado->lim.quadra_col_ini;

    for (frame = 0; frame < 14; frame++) {
        piscar_ativo = ((frame / 2) % 2 == 0);
        cor_placar_frame = piscar_ativo ? cor_vencedor : COR_PLACAR;
        cor_info_frame = piscar_ativo ? COR_PLACAR : COR_TITULO;
        cor_borda_frame = piscar_ativo ? COR_ALERTA : cor_vencedor;
        ch_borda = piscar_ativo ? '!' : '#';

        desenhar_cena_completa(tela, estado, cor_placar_frame, cor_info_frame, 0);

        /* Pisca a borda lateral atingida */
        for (l = estado->lim.quadra_lin_ini + 1; l < estado->lim.quadra_lin_fim; l++) {
            tela_definir_caractere(tela, l, borda_col, ch_borda, cor_borda_frame);
        }

        /* Explosao progressiva de particulas no ponto de impacto */
        if (frame < 3) {
            tela_definir_caractere(tela, impacto_y, impacto_x, 'X', COR_PLACAR);
            raio = 1;
            ch_particula = '*';
        } else if (frame < 7) {
            tela_definir_caractere(tela, impacto_y, impacto_x, '+', COR_ALERTA);
            raio = 2;
            ch_particula = '*';
        } else if (frame < 11) {
            raio = 3;
            ch_particula = '+';
        } else {
            raio = 4;
            ch_particula = '.';
        }

        for (i = 0; i < 8; i++) {
            px = impacto_x + dx[i] * raio;
            py = impacto_y + dy[i] * ((raio + 1) / 2);

            if (px >= estado->lim.arena_col_min &&
                px <= estado->lim.arena_col_max &&
                py >= estado->lim.arena_lin_min &&
                py <= estado->lim.arena_lin_max) {
                tela_definir_caractere(tela,
                                       py,
                                       px,
                                       ch_particula,
                                       (i % 2 == 0) ? COR_PLACAR : cor_vencedor);
            }
        }

        if (frame >= 2) {
            tela_escrever_centralizado(tela,
                                       estado->lim.meio_lin - 1,
                                       mensagem_ponto,
                                       piscar_ativo ? cor_vencedor : COR_PLACAR);
        }

        tela_renderizar(tela);
        tela_aguardar_ms(38);
    }

    /* Limpa teclas acumuladas durante a animacao */
    while (tela_capturar_tecla() != TECLA_NENHUMA) {
    }
}

/*
 * Atualiza as posicoes continuas (x, y) da bola com delta time, tratando
 * reflexao exata nas bordas superior/inferior, intersecao continua com as
 * raquetes e pontuacao nas laterais.
 * Retorna 1 se houve pontuacao (para resetar o relogio de delta time), 0 caso contrario.
 */
static int atualizar_bola(Tela *tela, EstadoPartida *estado, double dt) {
    double x_ant;
    double y_ant;
    double lim_sup;
    double lim_inf;
    double t;
    double y_impacto;
    int impacto_y;

    if (estado->flash_borda_sup > 0.0) {
        estado->flash_borda_sup -= dt;
        if (estado->flash_borda_sup < 0.0) {
            estado->flash_borda_sup = 0.0;
        }
    }
    if (estado->flash_borda_inf > 0.0) {
        estado->flash_borda_inf -= dt;
        if (estado->flash_borda_inf < 0.0) {
            estado->flash_borda_inf = 0.0;
        }
    }

    x_ant = estado->bola.x;
    y_ant = estado->bola.y;

    /* Atualiza os dois eixos proporcionalmente no mesmo passo continuo */
    estado->bola.x += estado->bola.vx * estado->bola.fator_velocidade * dt;
    estado->bola.y += estado->bola.vy * estado->bola.fator_velocidade * dt;

    /* Reflexao continua nas bordas superior e inferior */
    lim_sup = (double)estado->lim.arena_lin_min;
    lim_inf = (double)estado->lim.arena_lin_max;

    if (estado->bola.y < lim_sup) {
        estado->bola.y = lim_sup + (lim_sup - estado->bola.y);
        estado->bola.vy = fabs(estado->bola.vy);
        estado->flash_borda_sup = 0.12;
    } else if (estado->bola.y > lim_inf) {
        estado->bola.y = lim_inf - (estado->bola.y - lim_inf);
        estado->bola.vy = -fabs(estado->bola.vy);
        estado->flash_borda_inf = 0.12;
    }

    /* Colisao continua com a raquete do Jogador 1 (esquerda) */
    if (estado->bola.vx < 0.0 &&
        x_ant >= (double)estado->raquete_j1.x &&
        estado->bola.x <= (double)estado->raquete_j1.x + 0.8) {
        t = (x_ant != estado->bola.x)
                ? (((double)estado->raquete_j1.x + 0.8 - x_ant) / (estado->bola.x - x_ant))
                : 0.0;
        if (t < 0.0) {
            t = 0.0;
        } else if (t > 1.0) {
            t = 1.0;
        }
        y_impacto = y_ant + (estado->bola.y - y_ant) * t;

        if (y_impacto >= (double)estado->raquete_j1.y - 0.65 &&
            y_impacto <= (double)(estado->raquete_j1.y + estado->raquete_j1.altura - 1) + 0.65) {
            estado->bola.x = (double)estado->raquete_j1.x + 1.0;
            estado->bola.y = y_impacto;
            aplicar_rebote_raquete(estado, &estado->raquete_j1, 1);
        }
    }

    /* Colisao continua com a raquete do Jogador 2 / CPU (direita) */
    if (estado->bola.vx > 0.0 &&
        x_ant <= (double)estado->raquete_j2.x &&
        estado->bola.x >= (double)estado->raquete_j2.x - 0.8) {
        t = (x_ant != estado->bola.x)
                ? (((double)estado->raquete_j2.x - 0.8 - x_ant) / (estado->bola.x - x_ant))
                : 0.0;
        if (t < 0.0) {
            t = 0.0;
        } else if (t > 1.0) {
            t = 1.0;
        }
        y_impacto = y_ant + (estado->bola.y - y_ant) * t;

        if (y_impacto >= (double)estado->raquete_j2.y - 0.65 &&
            y_impacto <= (double)(estado->raquete_j2.y + estado->raquete_j2.altura - 1) + 0.65) {
            estado->bola.x = (double)estado->raquete_j2.x - 1.0;
            estado->bola.y = y_impacto;
            aplicar_rebote_raquete(estado, &estado->raquete_j2, -1);
        }
    }

    /* Pontuacao na lateral esquerda (ponto do J2/CPU) */
    if (estado->bola.x <= (double)estado->lim.arena_col_min) {
        impacto_y = (int)(estado->bola.y + 0.5);
        if (impacto_y < estado->lim.arena_lin_min) {
            impacto_y = estado->lim.arena_lin_min;
        } else if (impacto_y > estado->lim.arena_lin_max) {
            impacto_y = estado->lim.arena_lin_max;
        }

        estado->pontos_j2++;
        estado->rally_atual = 0;

        animar_ponto_lateral(tela,
                             estado,
                             estado->lim.arena_col_min,
                             impacto_y,
                             0,
                             COR_RAQUETE_2,
                             (estado->modo == MODO_2_JOGADORES)
                                 ? "+1 PONTO PARA JOGADOR 2!"
                                 : "+1 PONTO PARA A CPU!");

        if (estado->pontos_j2 < META_PONTOS) {
            lancar_bola(&estado->bola, &estado->lim, -1);
        }
        return 1;
    }

    /* Pontuacao na lateral direita (ponto do J1) */
    if (estado->bola.x >= (double)estado->lim.arena_col_max) {
        impacto_y = (int)(estado->bola.y + 0.5);
        if (impacto_y < estado->lim.arena_lin_min) {
            impacto_y = estado->lim.arena_lin_min;
        } else if (impacto_y > estado->lim.arena_lin_max) {
            impacto_y = estado->lim.arena_lin_max;
        }

        estado->pontos_j1++;
        estado->rally_atual = 0;

        animar_ponto_lateral(tela,
                             estado,
                             estado->lim.arena_col_max,
                             impacto_y,
                             1,
                             COR_RAQUETE_1,
                             "+1 PONTO PARA JOGADOR 1!");

        if (estado->pontos_j1 < META_PONTOS) {
            lancar_bola(&estado->bola, &estado->lim, 1);
        }
        return 1;
    }

    registrar_rastro_bola(&estado->bola,
                          (int)(estado->bola.x + 0.5),
                          (int)(estado->bola.y + 0.5));
    return 0;
}

/*
 * Exibe a janela de pausa centralizada na quadra.
 * Retorna: 0 para continuar, 1 para reiniciar, 2 para voltar ao menu.
 */
static int exibir_pausa(Tela *tela, const EstadoPartida *estado) {
    int tecla;
    int lin_ini;
    int col_ini;
    int col_fim;

    lin_ini = estado->lim.meio_lin - 4;
    col_ini = estado->lim.meio_col - 22;
    col_fim = estado->lim.meio_col + 22;

    tela_configurar_bloqueio(35);

    while (1) {
        desenhar_cena_partida(tela, estado);
        tela_preencher_retangulo(tela, lin_ini + 1, col_ini + 1, lin_ini + 6, col_fim - 1, ' ', COR_PADRAO);
        tela_desenhar_retangulo(tela, lin_ini, col_ini, lin_ini + 7, col_fim, '=', '|', '+', COR_ALERTA);
        tela_escrever_centralizado(tela, lin_ini + 2, "JOGO PAUSADO", COR_ALERTA);
        tela_escrever_centralizado(tela, lin_ini + 4, "[P / Espaco] Continuar", COR_PLACAR);
        tela_escrever_centralizado(tela, lin_ini + 5, "[R] Reiniciar   [Q / ESC] Menu Principal", COR_PADRAO);
        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == 'p' || tecla == 'P' || tecla == TECLA_ESPACO) {
            tela_configurar_bloqueio(0);
            return 0;
        }
        if (tecla == 'r' || tecla == 'R') {
            tela_configurar_bloqueio(0);
            return 1;
        }
        if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC) {
            tela_configurar_bloqueio(0);
            return 2;
        }
    }
}

/*
 * Exibe a tela de fim de partida centralizada vertical e horizontalmente,
 * permitindo iniciar nova partida sem fechar o programa.
 */
static AcaoPosPartida exibir_fim_de_partida(Tela *tela, const EstadoPartida *estado) {
    int selecionado;
    int tecla;
    int i;
    int base_y;
    int col_ini;
    int col_fim;
    const char *opcoes[3] = {
        "Jogar Novamente (Mesmo Modo)",
        "Voltar ao Menu Principal",
        "Sair do Jogo"
    };
    char titulo_vencedor[64];
    char resumo_placar[80];
    char resumo_stats[80];
    char item[64];
    int cor_item;

    if (estado->pontos_j1 >= META_PONTOS) {
        sprintf(titulo_vencedor, "VITORIA DO JOGADOR 1!");
    } else if (estado->modo == MODO_2_JOGADORES) {
        sprintf(titulo_vencedor, "VITORIA DO JOGADOR 2!");
    } else {
        sprintf(titulo_vencedor, "VITORIA DA %s!", obter_nome_j2(estado->modo));
    }

    sprintf(resumo_placar,
            "Placar Final: JOGADOR 1 [%02d] x [%02d] %s",
            estado->pontos_j1,
            estado->pontos_j2,
            obter_nome_j2(estado->modo));
    sprintf(resumo_stats,
            "Maior Rally: %d rebatidas  |  Vel. Maxima: %d%%",
            estado->maior_rally,
            estado->maior_velocidade_pct);

    selecionado = 0;
    tela_configurar_bloqueio(35);

    while (1) {
        tela_atualizar_dimensoes(tela);
        tela_limpar_matriz(tela);

        tela_desenhar_retangulo(tela,
                                0,
                                0,
                                tela->linhas - 1,
                                tela->colunas - 1,
                                '=',
                                '|',
                                '+',
                                COR_BORDA);

        base_y = (tela->linhas - 18) / 2;
        if (base_y < 2) {
            base_y = 2;
        }
        col_ini = (tela->colunas - 60) / 2;
        if (col_ini < 3) {
            col_ini = 3;
        }
        col_fim = tela->colunas - 1 - col_ini;

        tela_escrever_centralizado(tela, base_y, "=== FIM DE PARTIDA ===", COR_TITULO);
        tela_escrever_centralizado(tela, base_y + 2, titulo_vencedor, COR_PLACAR);

        tela_desenhar_retangulo(tela, base_y + 4, col_ini, base_y + 8, col_fim, '-', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, base_y + 5, resumo_placar, COR_PADRAO);
        tela_escrever_centralizado(tela, base_y + 7, resumo_stats, COR_TITULO);

        tela_desenhar_retangulo(tela, base_y + 10, col_ini + 6, base_y + 17, col_fim - 6, '-', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, base_y + 11, "O que deseja fazer agora?", COR_PLACAR);

        for (i = 0; i < 3; i++) {
            if (i == selecionado) {
                sprintf(item, " >> %s << ", opcoes[i]);
                cor_item = COR_DESTAQUE;
            } else {
                sprintf(item, "    %s    ", opcoes[i]);
                cor_item = COR_PADRAO;
            }
            tela_escrever_centralizado(tela, base_y + 13 + i, item, cor_item);
        }

        tela_escrever_centralizado(
            tela,
            tela->linhas - 2,
            "[Setas/W/S] Selecionar   [Enter] Confirmar   [ESC] Sair",
            COR_TITULO);

        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_CIMA || tecla == 'w' || tecla == 'W') {
            selecionado = (selecionado + 2) % 3;
        } else if (tecla == TECLA_BAIXO || tecla == 's' || tecla == 'S') {
            selecionado = (selecionado + 1) % 3;
        } else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO) {
            if (selecionado == 0) {
                return ACAO_REINICIAR;
            }
            if (selecionado == 1) {
                return ACAO_MENU;
            }
            return ACAO_SAIR;
        } else if (tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q') {
            return ACAO_SAIR;
        }
    }
}

/*
 * Executa o laco principal em tempo real (~60 FPS com delta time) de uma partida.
 */
static AcaoPosPartida executar_partida(Tela *tela, ModoJogo modo) {
    EstadoPartida estado;
    int tecla;
    int lidos;
    int dir_j1;
    int dir_j2;
    int acao_pausa;
    int usa_leitura_continua;
    int marcou_ponto;
    double tempo_anterior;
    double tempo_atual;
    double dt;
    double gasto_quadro;
    int restante_ms;

    tela_atualizar_dimensoes(tela);
    inicializar_partida(tela, &estado, modo);
    tela_configurar_bloqueio(0);

    usa_leitura_continua = tela_suporta_leitura_continua();
    tempo_anterior = tela_tempo_segundos();

    while (1) {
        tempo_atual = tela_tempo_segundos();
        dt = tempo_atual - tempo_anterior;
        tempo_anterior = tempo_atual;

        if (dt < 0.0) {
            dt = 0.0;
        } else if (dt > DT_MAXIMO_SEG) {
            dt = DT_MAXIMO_SEG;
        }

        dir_j1 = 0;
        dir_j2 = 0;
        lidos = 0;

        /* Leitura de controle via getch() (pausa/menu) e fallback em sistemas Unix */
        while (lidos < 16 && (tecla = tela_capturar_tecla()) != TECLA_NENHUMA) {
            lidos++;

            if (tecla == 'p' || tecla == 'P') {
                acao_pausa = exibir_pausa(tela, &estado);
                if (acao_pausa == 1) {
                    inicializar_partida(tela, &estado, modo);
                } else if (acao_pausa == 2) {
                    return ACAO_MENU;
                }
                tempo_anterior = tela_tempo_segundos();
                break;
            } else if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC) {
                return ACAO_MENU;
            } else if (!usa_leitura_continua) {
                if (tecla == 'w' || tecla == 'W') {
                    dir_j1 = -1;
                } else if (tecla == 's' || tecla == 'S') {
                    dir_j1 = 1;
                } else if (tecla == TECLA_CIMA) {
                    if (estado.modo == MODO_2_JOGADORES) {
                        dir_j2 = -1;
                    } else {
                        dir_j1 = -1;
                    }
                } else if (tecla == TECLA_BAIXO) {
                    if (estado.modo == MODO_2_JOGADORES) {
                        dir_j2 = 1;
                    } else {
                        dir_j1 = 1;
                    }
                }
            }
        }

        /* No Windows, leitura direta em tempo real elimina atraso de repeticao do SO */
        if (usa_leitura_continua) {
            if (tela_tecla_pressionada('W')) {
                dir_j1 -= 1;
            }
            if (tela_tecla_pressionada('S')) {
                dir_j1 += 1;
            }

            if (estado.modo == MODO_2_JOGADORES) {
                if (tela_tecla_pressionada(TECLA_CIMA)) {
                    dir_j2 -= 1;
                }
                if (tela_tecla_pressionada(TECLA_BAIXO)) {
                    dir_j2 += 1;
                }
            } else {
                if (tela_tecla_pressionada(TECLA_CIMA)) {
                    dir_j1 -= 1;
                }
                if (tela_tecla_pressionada(TECLA_BAIXO)) {
                    dir_j1 += 1;
                }
                if (dir_j1 < -1) {
                    dir_j1 = -1;
                } else if (dir_j1 > 1) {
                    dir_j1 = 1;
                }
            }
        }

        mover_raquete_continuo(&estado.raquete_j1,
                               &estado.y_j1_continuo,
                               dir_j1,
                               VELOCIDADE_RAQUETE_JOGADOR_SEG,
                               dt,
                               estado.lim.arena_lin_min,
                               estado.lim.arena_lin_max);

        if (estado.modo == MODO_2_JOGADORES) {
            mover_raquete_continuo(&estado.raquete_j2,
                                   &estado.y_j2_continuo,
                                   dir_j2,
                                   VELOCIDADE_RAQUETE_JOGADOR_SEG,
                                   dt,
                                   estado.lim.arena_lin_min,
                                   estado.lim.arena_lin_max);
        } else {
            atualizar_cpu(&estado, dt);
        }

        marcou_ponto = atualizar_bola(tela, &estado, dt);
        if (marcou_ponto) {
            if (estado.pontos_j1 >= META_PONTOS || estado.pontos_j2 >= META_PONTOS) {
                return exibir_fim_de_partida(tela, &estado);
            }
            tempo_anterior = tela_tempo_segundos();
            continue;
        }

        desenhar_cena_partida(tela, &estado);
        tela_renderizar(tela);

        /* Dorme apenas o tempo restante do quadro para manter ~60 FPS constantes */
        gasto_quadro = tela_tempo_segundos() - tempo_atual;
        if (gasto_quadro < ALVO_FRAME_SEG) {
            restante_ms = (int)((ALVO_FRAME_SEG - gasto_quadro) * 1000.0);
            if (restante_ms > 0) {
                tela_aguardar_ms(restante_ms);
            }
        }
    }
}

/*
 * Tela informativa com regras, controles e mecanicas do jogo, centralizada.
 */
static void exibir_instrucoes(Tela *tela) {
    int tecla;
    int base_y;
    int col_ini;

    tela_configurar_bloqueio(35);

    while (1) {
        tela_atualizar_dimensoes(tela);
        tela_limpar_matriz(tela);
        tela_desenhar_retangulo(tela,
                                0,
                                0,
                                tela->linhas - 1,
                                tela->colunas - 1,
                                '=',
                                '|',
                                '+',
                                COR_BORDA);

        base_y = (tela->linhas - 16) / 2;
        if (base_y < 2) {
            base_y = 2;
        }
        col_ini = (tela->colunas - 64) / 2;
        if (col_ini < 4) {
            col_ini = 4;
        }

        tela_escrever_centralizado(tela, base_y, "INSTRUCOES E CONTROLES", COR_PLACAR);

        tela_escrever_texto(tela, base_y + 2, col_ini, "CONTROLES:", COR_TITULO);
        tela_escrever_texto(tela, base_y + 3, col_ini + 2, "- Jogador 1 (Esquerda) : Teclas W (sobe) e S (desce)", COR_RAQUETE_1);
        tela_escrever_texto(tela, base_y + 4, col_ini + 2, "- Jogador 2 (Direita)  : Setas Cima e Baixo (no modo 2P)", COR_RAQUETE_2);
        tela_escrever_texto(tela, base_y + 5, col_ini + 2, "- Modo 1 Jogador       : W/S ou Setas movem sua raquete", COR_PADRAO);
        tela_escrever_texto(tela, base_y + 6, col_ini + 2, "- Pausar / Sair        : Tecla P pausa | ESC ou Q sai", COR_PADRAO);

        tela_escrever_texto(tela, base_y + 8, col_ini, "REGRAS E INOVACOES:", COR_TITULO);
        tela_escrever_texto(tela, base_y + 9, col_ini + 2, "- Vence quem atingir 7 pontos primeiro.", COR_PADRAO);
        tela_escrever_texto(tela, base_y + 10, col_ini + 2, "- O ponto de impacto na raquete altera o angulo do rebote.", COR_PADRAO);
        tela_escrever_texto(tela, base_y + 11, col_ini + 2, "- A velocidade da bola aumenta gradualmente a cada rebatida.", COR_PADRAO);
        tela_escrever_texto(tela, base_y + 12, col_ini + 2, "- Explosao de particulas e piscar de borda ao marcar ponto.", COR_PADRAO);

        tela_escrever_centralizado(tela, base_y + 15, "Equipe: Samuel Moreira Alencar, Luidi e Savio", COR_PLACAR);
        tela_escrever_centralizado(tela, tela->linhas - 2, "Pressione ENTER ou ESC para voltar ao menu", COR_DESTAQUE);

        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO || tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q') {
            return;
        }
    }
}

int main(void) {
    Tela tela;
    int escolha;
    AcaoPosPartida acao;
    ModoJogo modo;
    const char *opcoes_menu[6] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "Instrucoes e Controles",
        "Sair"
    };

    srand((unsigned int)time(NULL));
    tela_inicializar(&tela, 0);

    while (1) {
        escolha = tela_exibir_menu(&tela,
                                   "PONG INTERATIVO",
                                   "Selecione o modo de jogo:",
                                   opcoes_menu,
                                   6);

        if (escolha == -1 || escolha == 5) {
            break;
        }

        if (escolha == 4) {
            exibir_instrucoes(&tela);
            continue;
        }

        if (escolha == 0) {
            modo = MODO_CPU_FACIL;
        } else if (escolha == 1) {
            modo = MODO_CPU_MEDIO;
        } else if (escolha == 2) {
            modo = MODO_CPU_DIFICIL;
        } else {
            modo = MODO_2_JOGADORES;
        }

        do {
            acao = executar_partida(&tela, modo);
        } while (acao == ACAO_REINICIAR);

        if (acao == ACAO_SAIR) {
            break;
        }
    }

    tela_encerrar();
    return 0;
}
