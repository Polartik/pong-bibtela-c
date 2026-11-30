/*
 * main.c - Jogo Pong Interativo em TUI usando a biblioteca bibtela (ANSI C)
 *
 * Disciplina: Programacao Estruturada (Prof. Jose Eleudson Gurgel Queiroz)
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90) - Tema Visual Laser Neon
 */

#include "bibtela.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Limites da quadra dentro da matriz 24x80 */
#define QUADRA_LIN_INI 2
#define QUADRA_LIN_FIM 22
#define QUADRA_COL_INI 1
#define QUADRA_COL_FIM 78

/* Area jogavel interna (descontando os feixes horizontais superior e inferior) */
#define ARENA_LIN_MIN (QUADRA_LIN_INI + 1)
#define ARENA_LIN_MAX (QUADRA_LIN_FIM - 1)
#define ARENA_COL_MIN (QUADRA_COL_INI + 1)
#define ARENA_COL_MAX (QUADRA_COL_FIM - 1)
#define ARENA_MEIO_COL ((QUADRA_COL_INI + QUADRA_COL_FIM) / 2)
#define ARENA_MEIO_LIN ((ARENA_LIN_MIN + ARENA_LIN_MAX) / 2)

/* Configuracoes da partida */
#define RAQUETE_J1_X 3
#define RAQUETE_J2_X 76
#define RAQUETE_ALTURA 4
#define META_PONTOS 7
#define FRAME_MS 33
#define RASTRO_MAX 7

/* Parametros de fisica da bola */
#define VELOCIDADE_INICIAL 0.62
#define INCREMENTO_VELOCIDADE 0.07
#define FATOR_VELOCIDADE_MAX 1.85
#define ANGULO_MAX_RAD 0.85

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
    Raquete raquete_j1;
    Raquete raquete_j2;
    Bola bola;
    int pontos_j1;
    int pontos_j2;
    int rally_atual;
    int maior_rally;
    int maior_velocidade_pct;
    int ia_tick;
    int flash_borda_sup;
    int flash_borda_inf;
    int flash_raquete_j1;
    int flash_raquete_j2;
} EstadoPartida;

/*
 * Limpa o historico de rastro da bola (usado apos pontuacao ou reinicio).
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
 * Reposiciona a bola no centro da quadra e define uma direcao inicial
 * equilibrada com angulo aleatorio controlado.
 */
static void lancar_bola(Bola *bola, int direcao_horizontal) {
    double angulo;
    int sinal_vertical;

    bola->x = (double)ARENA_MEIO_COL;
    bola->y = (double)ARENA_MEIO_LIN;
    bola->fator_velocidade = 1.0;

    /* Angulo suave entre 12 e 32 graus convertido para radianos */
    angulo = ((double)(12 + (rand() % 21))) * 3.14159265 / 180.0;
    sinal_vertical = (rand() % 2 == 0) ? 1 : -1;

    bola->vx = (double)direcao_horizontal * VELOCIDADE_INICIAL * cos(angulo);
    /* Compensa a proporcao altura/largura do caractere no terminal */
    bola->vy = (double)sinal_vertical * VELOCIDADE_INICIAL * sin(angulo) * 0.72;

    limpar_rastro_bola(bola);
}

/*
 * Inicializa todos os dados de uma nova partida conforme o modo escolhido.
 */
static void inicializar_partida(EstadoPartida *estado, ModoJogo modo) {
    int y_inicial;

    estado->modo = modo;
    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->maior_velocidade_pct = 100;
    estado->ia_tick = 0;
    estado->flash_borda_sup = 0;
    estado->flash_borda_inf = 0;
    estado->flash_raquete_j1 = 0;
    estado->flash_raquete_j2 = 0;

    y_inicial = ARENA_MEIO_LIN - (RAQUETE_ALTURA / 2);
    tela_inicializar_raquete(&estado->raquete_j1,
                             RAQUETE_J1_X,
                             y_inicial,
                             RAQUETE_ALTURA,
                             COR_RAQUETE_1,
                             '|');
    tela_inicializar_raquete(&estado->raquete_j2,
                             RAQUETE_J2_X,
                             y_inicial,
                             RAQUETE_ALTURA,
                             COR_RAQUETE_2,
                             '|');

    lancar_bola(&estado->bola, (rand() % 2 == 0) ? 1 : -1);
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
 * Desenha o rastro luminoso em degrade (ciano -> azul) e a bola branca
 * intensa na matriz da tela.
 */
static void desenhar_bola_com_rastro(Tela *tela, const Bola *bola) {
    int i;
    int bx;
    int by;
    char ch_rastro;
    int cor_rastro;

    for (i = bola->rastro_qtd - 1; i >= 1; i--) {
        if (i == 1) {
            ch_rastro = '@';
            cor_rastro = COR_RASTRO_1;
        } else if (i == 2) {
            ch_rastro = '*';
            cor_rastro = COR_RASTRO_1;
        } else if (i == 3) {
            ch_rastro = '+';
            cor_rastro = COR_RASTRO_2;
        } else if (i == 4) {
            ch_rastro = ':';
            cor_rastro = COR_RASTRO_2;
        } else {
            ch_rastro = '.';
            cor_rastro = COR_RASTRO_2;
        }

        tela_definir_caractere(tela,
                               bola->rastro_y[i],
                               bola->rastro_x[i],
                               ch_rastro,
                               cor_rastro);
    }

    bx = (int)(bola->x + 0.5);
    by = (int)(bola->y + 0.5);
    tela_definir_caractere(tela, by, bx, 'O', COR_BOLA);
}

/*
 * Renderiza toda a cena da partida com aspecto laser neon: placar no topo,
 * feixes horizontais verdes, feixe central branco, bola com rastro e raquetes.
 */
static void desenhar_cena_partida(Tela *tela, const EstadoPartida *estado) {
    int velocidade_pct;
    int cor_borda_sup;
    int cor_borda_inf;
    int cor_raq_1;
    int cor_raq_2;

    tela_limpar_matriz(tela);

    velocidade_pct = (int)(estado->bola.fator_velocidade * 100.0 + 0.5);
    tela_desenhar_placar(tela,
                         estado->pontos_j1,
                         estado->pontos_j2,
                         "JOGADOR 1",
                         obter_nome_j2(estado->modo),
                         velocidade_pct,
                         estado->rally_atual,
                         META_PONTOS);

    /* Feixes horizontais superior e inferior em verde neon (com clarao no impacto) */
    cor_borda_sup = (estado->flash_borda_sup > 0) ? COR_FLASH_BORDA : COR_BORDA;
    cor_borda_inf = (estado->flash_borda_inf > 0) ? COR_FLASH_BORDA : COR_BORDA;

    tela_desenhar_feixe_horizontal(tela,
                                   QUADRA_LIN_INI,
                                   QUADRA_COL_INI,
                                   QUADRA_COL_FIM,
                                   '=',
                                   cor_borda_sup);
    tela_desenhar_feixe_horizontal(tela,
                                   QUADRA_LIN_FIM,
                                   QUADRA_COL_INI,
                                   QUADRA_COL_FIM,
                                   '=',
                                   cor_borda_inf);

    /* Feixe central vertical continuo branco */
    tela_desenhar_feixe_vertical(tela,
                                 ARENA_LIN_MIN + 1,
                                 ARENA_LIN_MAX - 1,
                                 ARENA_MEIO_COL,
                                 '|',
                                 COR_REDE);

    /* Bola e rastro desenhados antes das raquetes para nao sobrepo-las */
    desenhar_bola_com_rastro(tela, &estado->bola);

    /* Raquetes laser (azul esquerda, vermelha direita) com clarao na rebatida */
    cor_raq_1 = (estado->flash_raquete_j1 > 0) ? COR_FLASH_RAQUETE_1 : COR_RAQUETE_1;
    cor_raq_2 = (estado->flash_raquete_j2 > 0) ? COR_FLASH_RAQUETE_2 : COR_RAQUETE_2;

    tela_desenhar_raquete_efeito(tela, &estado->raquete_j1, cor_raq_1);
    tela_desenhar_raquete_efeito(tela, &estado->raquete_j2, cor_raq_2);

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

/*
 * Aplica rebote na raquete com variacao de angulo conforme o ponto de impacto
 * e incremento gradual da velocidade da bola.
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

    angulo = impacto_rel * ANGULO_MAX_RAD;
    estado->bola.vx = (double)nova_direcao_x * VELOCIDADE_INICIAL * cos(angulo);
    estado->bola.vy = VELOCIDADE_INICIAL * sin(angulo) * 0.78;

    /* Aumenta gradualmente a velocidade a cada rebatida */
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
 * Controla a movimentacao automatica da CPU de acordo com a dificuldade.
 */
static void atualizar_cpu(EstadoPartida *estado) {
    double centro_cpu;
    double alvo_y;
    int intervalo_frames;
    int coluna_ativacao;
    int margem_erro;

    estado->ia_tick++;

    if (estado->modo == MODO_CPU_FACIL) {
        intervalo_frames = 3;
        coluna_ativacao = ARENA_MEIO_COL + 4;
        margem_erro = 1;
    } else if (estado->modo == MODO_CPU_MEDIO) {
        intervalo_frames = 2;
        coluna_ativacao = ARENA_MEIO_COL - 12;
        margem_erro = 0;
    } else {
        intervalo_frames = 1;
        coluna_ativacao = ARENA_COL_MIN;
        margem_erro = 0;
    }

    if (estado->ia_tick % intervalo_frames != 0) {
        return;
    }

    centro_cpu = (double)estado->raquete_j2.y + ((double)(estado->raquete_j2.altura - 1) / 2.0);

    if (estado->bola.vx > 0.0 && estado->bola.x >= (double)coluna_ativacao) {
        alvo_y = estado->bola.y;
        if (estado->modo == MODO_CPU_DIFICIL) {
            /* Antecipacao leve da trajetoria no modo dificil */
            alvo_y += estado->bola.vy * 2.5;
        }
        if (margem_erro > 0) {
            alvo_y += ((estado->ia_tick / 9) % 2 == 0) ? 0.8 : -0.8;
        }
    } else {
        /* Retorna suavemente ao centro quando a bola esta do outro lado */
        alvo_y = (double)ARENA_MEIO_LIN;
    }

    if (alvo_y < centro_cpu - 0.55) {
        tela_mover_raquete(&estado->raquete_j2, -1, ARENA_LIN_MIN, ARENA_LIN_MAX);
    } else if (alvo_y > centro_cpu + 0.55) {
        tela_mover_raquete(&estado->raquete_j2, 1, ARENA_LIN_MIN, ARENA_LIN_MAX);
    }
}

/*
 * Exibe uma breve mensagem centralizada na quadra ao marcar um ponto.
 */
static void exibir_aviso_ponto(Tela *tela, const EstadoPartida *estado, const char *mensagem) {
    desenhar_cena_partida(tela, estado);
    tela_desenhar_retangulo(tela, 9, 20, 14, 59, '=', '|', '+', COR_PLACAR);
    tela_escrever_centralizado(tela, 11, mensagem, COR_PLACAR);
    tela_escrever_centralizado(tela, 12, "Preparando proximo saque...", COR_PADRAO);
    tela_renderizar(tela);
    tela_aguardar_ms(700);
}

/*
 * Atualiza a fisica da bola com subpassos para evitar atravessamento em altas
 * velocidades, tratando colisoes com bordas, raquetes e pontuacao lateral.
 */
static void atualizar_bola(Tela *tela, EstadoPartida *estado) {
    int passo;
    double sub_vx;
    double sub_vy;
    int col_bola;
    int lin_bola;
    int r1_topo;
    int r1_base;
    int r2_topo;
    int r2_base;

    if (estado->flash_borda_sup > 0) {
        estado->flash_borda_sup--;
    }
    if (estado->flash_borda_inf > 0) {
        estado->flash_borda_inf--;
    }
    if (estado->flash_raquete_j1 > 0) {
        estado->flash_raquete_j1--;
    }
    if (estado->flash_raquete_j2 > 0) {
        estado->flash_raquete_j2--;
    }

    sub_vx = (estado->bola.vx * estado->bola.fator_velocidade) * 0.5;
    sub_vy = (estado->bola.vy * estado->bola.fator_velocidade) * 0.5;

    for (passo = 0; passo < 2; passo++) {
        estado->bola.x += sub_vx;
        estado->bola.y += sub_vy;

        /* Colisao com borda superior e inferior */
        if (estado->bola.y <= (double)ARENA_LIN_MIN) {
            estado->bola.y = (double)ARENA_LIN_MIN;
            estado->bola.vy = fabs(estado->bola.vy);
            sub_vy = fabs(sub_vy);
            estado->flash_borda_sup = 3;
        } else if (estado->bola.y >= (double)ARENA_LIN_MAX) {
            estado->bola.y = (double)ARENA_LIN_MAX;
            estado->bola.vy = -fabs(estado->bola.vy);
            sub_vy = -fabs(sub_vy);
            estado->flash_borda_inf = 3;
        }

        col_bola = (int)(estado->bola.x + 0.5);
        lin_bola = (int)(estado->bola.y + 0.5);

        /* Colisao com a raquete do Jogador 1 (esquerda) */
        r1_topo = estado->raquete_j1.y;
        r1_base = estado->raquete_j1.y + estado->raquete_j1.altura - 1;
        if (estado->bola.vx < 0.0 &&
            col_bola <= estado->raquete_j1.x + 1 &&
            col_bola >= estado->raquete_j1.x &&
            lin_bola >= r1_topo - 1 &&
            lin_bola <= r1_base + 1) {
            estado->bola.x = (double)(estado->raquete_j1.x + 1);
            estado->flash_raquete_j1 = 3;
            aplicar_rebote_raquete(estado, &estado->raquete_j1, 1);
            break;
        }

        /* Colisao com a raquete do Jogador 2 / CPU (direita) */
        r2_topo = estado->raquete_j2.y;
        r2_base = estado->raquete_j2.y + estado->raquete_j2.altura - 1;
        if (estado->bola.vx > 0.0 &&
            col_bola >= estado->raquete_j2.x - 1 &&
            col_bola <= estado->raquete_j2.x &&
            lin_bola >= r2_topo - 1 &&
            lin_bola <= r2_base + 1) {
            estado->bola.x = (double)(estado->raquete_j2.x - 1);
            estado->flash_raquete_j2 = 3;
            aplicar_rebote_raquete(estado, &estado->raquete_j2, -1);
            break;
        }

        /* Pontuacao nas laterais */
        if (estado->bola.x <= (double)ARENA_COL_MIN) {
            estado->pontos_j2++;
            estado->rally_atual = 0;
            if (estado->pontos_j2 < META_PONTOS) {
                exibir_aviso_ponto(tela,
                                   estado,
                                   (estado->modo == MODO_2_JOGADORES)
                                       ? "PONTO DO JOGADOR 2!"
                                       : "PONTO DA CPU!");
                lancar_bola(&estado->bola, -1);
            }
            return;
        }

        if (estado->bola.x >= (double)ARENA_COL_MAX) {
            estado->pontos_j1++;
            estado->rally_atual = 0;
            if (estado->pontos_j1 < META_PONTOS) {
                exibir_aviso_ponto(tela, estado, "PONTO DO JOGADOR 1!");
                lancar_bola(&estado->bola, 1);
            }
            return;
        }
    }

    registrar_rastro_bola(&estado->bola,
                          (int)(estado->bola.x + 0.5),
                          (int)(estado->bola.y + 0.5));
}

/*
 * Exibe a janela de pausa durante a partida.
 * Retorna: 0 para continuar, 1 para reiniciar, 2 para voltar ao menu.
 */
static int exibir_pausa(Tela *tela, const EstadoPartida *estado) {
    int tecla;

    tela_configurar_bloqueio(50);

    while (1) {
        desenhar_cena_partida(tela, estado);
        tela_desenhar_retangulo(tela, 8, 18, 15, 61, '=', '|', '+', COR_ALERTA);
        tela_escrever_centralizado(tela, 10, "JOGO PAUSADO", COR_ALERTA);
        tela_escrever_centralizado(tela, 12, "[P / Espaco] Continuar", COR_PLACAR);
        tela_escrever_centralizado(tela, 13, "[R] Reiniciar   [Q / ESC] Menu Principal", COR_PADRAO);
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
 * Exibe a tela de fim de partida com estatisticas e menu interativo
 * para iniciar uma nova partida sem fechar o programa.
 */
static AcaoPosPartida exibir_fim_de_partida(Tela *tela, const EstadoPartida *estado) {
    int selecionado;
    int tecla;
    int i;
    const char *opcoes[3] = {
        "Jogar Novamente (Mesmo Modo)",
        "Voltar ao Menu Principal",
        "Sair do Jogo"
    };
    char titulo_vencedor[64];
    char resumo_placar[64];
    char resumo_stats[64];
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
    tela_configurar_bloqueio(50);

    while (1) {
        tela_limpar_matriz(tela);
        tela_desenhar_retangulo(tela, 0, 0, tela->linhas - 1, tela->colunas - 1, '=', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, 2, "=== FIM DE PARTIDA ===", COR_TITULO);
        tela_escrever_centralizado(tela, 4, titulo_vencedor, COR_PLACAR);

        tela_desenhar_retangulo(tela, 6, 10, 10, 69, '-', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, 7, resumo_placar, COR_PADRAO);
        tela_escrever_centralizado(tela, 9, resumo_stats, COR_TITULO);

        tela_desenhar_retangulo(tela, 12, 16, 19, 63, '-', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, 13, "O que deseja fazer agora?", COR_PLACAR);

        for (i = 0; i < 3; i++) {
            if (i == selecionado) {
                sprintf(item, " >> %s << ", opcoes[i]);
                cor_item = COR_DESTAQUE;
            } else {
                sprintf(item, "    %s    ", opcoes[i]);
                cor_item = COR_PADRAO;
            }
            tela_escrever_centralizado(tela, 15 + i, item, cor_item);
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
 * Executa o laco principal de uma partida interativa de Pong.
 */
static AcaoPosPartida executar_partida(Tela *tela, ModoJogo modo) {
    EstadoPartida estado;
    int tecla;
    int lidos;
    int dir_j1;
    int dir_j2;
    int acao_pausa;

    inicializar_partida(&estado, modo);
    tela_configurar_bloqueio(0);

    while (1) {
        dir_j1 = 0;
        dir_j2 = 0;
        lidos = 0;

        /* Drena teclas pendentes para movimentar ambas as raquetes no mesmo quadro */
        while (lidos < 10 && (tecla = tela_capturar_tecla()) != TECLA_NENHUMA) {
            lidos++;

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
            } else if (tecla == 'p' || tecla == 'P') {
                acao_pausa = exibir_pausa(tela, &estado);
                if (acao_pausa == 1) {
                    inicializar_partida(&estado, modo);
                    break;
                } else if (acao_pausa == 2) {
                    return ACAO_MENU;
                }
            } else if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC) {
                return ACAO_MENU;
            }
        }

        if (dir_j1 != 0) {
            tela_mover_raquete(&estado.raquete_j1, dir_j1, ARENA_LIN_MIN, ARENA_LIN_MAX);
        }

        if (estado.modo == MODO_2_JOGADORES) {
            if (dir_j2 != 0) {
                tela_mover_raquete(&estado.raquete_j2, dir_j2, ARENA_LIN_MIN, ARENA_LIN_MAX);
            }
        } else {
            atualizar_cpu(&estado);
        }

        atualizar_bola(tela, &estado);

        if (estado.pontos_j1 >= META_PONTOS || estado.pontos_j2 >= META_PONTOS) {
            return exibir_fim_de_partida(tela, &estado);
        }

        desenhar_cena_partida(tela, &estado);
        tela_renderizar(tela);
        tela_aguardar_ms(FRAME_MS);
    }
}

/*
 * Tela informativa com regras, controles e mecanicas do jogo.
 */
static void exibir_instrucoes(Tela *tela) {
    int tecla;

    tela_configurar_bloqueio(50);

    while (1) {
        tela_limpar_matriz(tela);
        tela_desenhar_retangulo(tela, 0, 0, tela->linhas - 1, tela->colunas - 1, '=', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, 2, "INSTRUCOES E CONTROLES", COR_PLACAR);

        tela_escrever_texto(tela, 5, 8, "CONTROLES:", COR_TITULO);
        tela_escrever_texto(tela, 6, 10, "- Jogador 1 (Esquerda) : Teclas W (sobe) e S (desce)", COR_RAQUETE_1);
        tela_escrever_texto(tela, 7, 10, "- Jogador 2 (Direita)  : Setas Cima e Baixo (no modo 2P)", COR_RAQUETE_2);
        tela_escrever_texto(tela, 8, 10, "- Modo 1 Jogador       : W/S ou Setas movem sua raquete", COR_PADRAO);
        tela_escrever_texto(tela, 9, 10, "- Pausar / Sair        : Tecla P pausa | ESC ou Q sai", COR_PADRAO);

        tela_escrever_texto(tela, 11, 8, "REGRAS E INOVACOES:", COR_TITULO);
        tela_escrever_texto(tela, 12, 10, "- Vence quem atingir 7 pontos primeiro.", COR_PADRAO);
        tela_escrever_texto(tela, 13, 10, "- O ponto de impacto na raquete altera o angulo do rebote.", COR_PADRAO);
        tela_escrever_texto(tela, 14, 10, "- A velocidade da bola aumenta gradualmente a cada rebatida.", COR_PADRAO);
        tela_escrever_texto(tela, 15, 10, "- Visual Laser Neon com feixes continuos e rastro luminoso.", COR_PADRAO);

        tela_escrever_centralizado(tela, 18, "Equipe: Samuel Moreira Alencar, Luidi e Savio", COR_PLACAR);
        tela_escrever_centralizado(tela, 21, "Pressione ENTER ou ESC para voltar ao menu", COR_DESTAQUE);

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
                                   "PONG LASER",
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