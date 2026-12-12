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

/* Configuracoes gerais do jogo (~60 FPS com passo fixo de 16 ms) */
#define PI 3.14159265
#define META_PONTOS 7
#define FRAME_MS 16
#define DT_FIXO 0.016
#define RASTRO_MAX 3

/*
 * Caracteres de terminal sao ~2x mais altos que largos.
 * Multiplicar a velocidade vertical por 0.50 deixa as diagonais naturais.
 */
#define ASPECTO_TERMINAL 0.50

/* Velocidades da bola e das raquetes (em celulas por segundo) */
#define VELOCIDADE_BOLA_SEG 44.0
#define INCREMENTO_VELOCIDADE 0.07
#define FATOR_VELOCIDADE_MAX 1.85
#define ANGULO_MAX_RAD 0.85

#define VELOCIDADE_JOGADOR_SEG 26.0
#define VELOCIDADE_CPU_FACIL_SEG 14.0
#define VELOCIDADE_CPU_MEDIO_SEG 21.0
#define VELOCIDADE_CPU_DIFICIL_SEG 30.0

typedef enum
{
    MODO_CPU_FACIL = 0,
    MODO_CPU_MEDIO = 1,
    MODO_CPU_DIFICIL = 2,
    MODO_2_JOGADORES = 3
} ModoJogo;

typedef enum
{
    FLUXO_CONTINUAR = 0,
    FLUXO_REINICIAR = 1,
    FLUXO_MENU = 2,
    FLUXO_SAIR = 3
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
    int altura_raquete;
} Quadra;

/* Posicao continua (double) para movimento suave + rastro inteiro */
typedef struct
{
    double x;
    double y;
    double vx;
    double vy;
    double fator_velocidade;
    int rastro_x[RASTRO_MAX];
    int rastro_y[RASTRO_MAX];
    int rastro_qtd;
} Bola;

/* Agrupa todo o estado de uma partida em andamento */
typedef struct
{
    ModoJogo modo;
    Quadra quadra;
    Raquete raquete_j1;
    Raquete raquete_j2;
    double y_j1_real;
    double y_j2_real;
    Bola bola;
    int pontos_j1;
    int pontos_j2;
    int rally_atual;
    int maior_rally;
    int maior_velocidade_pct;
    double tempo_ia;
    int flash_borda_sup;
    int flash_borda_inf;
} EstadoPartida;

/* Arredonda um double para o inteiro mais proximo (ANSI C nao tem round()) */
static int arredondar(double valor)
{
    return (valor >= 0.0) ? (int)(valor + 0.5) : (int)(valor - 0.5);
}

/* Calcula as bordas da quadra de acordo com o tamanho atual da Tela */
static void calcular_quadra(const Tela *tela, Quadra *q)
{
    q->topo = 2;
    q->base = tela->linhas - 2;
    q->esq = 1;
    q->dir = tela->colunas - 2;
    q->meio_x = (q->esq + q->dir) / 2;
    q->meio_y = (q->topo + q->base) / 2;
    q->altura_raquete = (tela->linhas >= 28) ? 5 : 4;
}

static void limpar_rastro_bola(Bola *bola)
{
    int i;

    bola->rastro_qtd = 0;
    for (i = 0; i < RASTRO_MAX; i++)
    {
        bola->rastro_x[i] = arredondar(bola->x);
        bola->rastro_y[i] = arredondar(bola->y);
    }
}

static void registrar_rastro_bola(Bola *bola, int pos_x, int pos_y)
{
    int i;

    if (bola->rastro_qtd > 0 &&
        bola->rastro_x[0] == pos_x &&
        bola->rastro_y[0] == pos_y)
    {
        return;
    }

    for (i = RASTRO_MAX - 1; i > 0; i--)
    {
        bola->rastro_x[i] = bola->rastro_x[i - 1];
        bola->rastro_y[i] = bola->rastro_y[i - 1];
    }
    bola->rastro_x[0] = pos_x;
    bola->rastro_y[0] = pos_y;

    if (bola->rastro_qtd < RASTRO_MAX)
    {
        bola->rastro_qtd++;
    }
}

/* Coloca a bola no centro e sorteia um angulo diagonal inicial (20 a 40 graus) */
static void lancar_bola(Bola *bola, const Quadra *q, int direcao_x)
{
    double angulo;
    int sinal_y;

    bola->x = (double)q->meio_x;
    bola->y = (double)q->meio_y;
    bola->fator_velocidade = 1.0;

    angulo = (double)(20 + (rand() % 21)) * PI / 180.0;
    sinal_y = (rand() % 2 == 0) ? 1 : -1;

    bola->vx = (double)direcao_x * VELOCIDADE_BOLA_SEG * cos(angulo);
    bola->vy = (double)sinal_y * VELOCIDADE_BOLA_SEG * sin(angulo) * ASPECTO_TERMINAL;

    limpar_rastro_bola(bola);
}

/* Zera placar, posiciona raquetes nas laterais e faz o primeiro saque */
static void inicializar_partida(const Tela *tela, EstadoPartida *estado, ModoJogo modo)
{
    int y_inicial;

    calcular_quadra(tela, &estado->quadra);

    estado->modo = modo;
    estado->pontos_j1 = 0;
    estado->pontos_j2 = 0;
    estado->rally_atual = 0;
    estado->maior_rally = 0;
    estado->maior_velocidade_pct = 100;
    estado->tempo_ia = 0.0;
    estado->flash_borda_sup = 0;
    estado->flash_borda_inf = 0;

    y_inicial = estado->quadra.meio_y - (estado->quadra.altura_raquete / 2);

    tela_inicializar_raquete(&estado->raquete_j1,
                             estado->quadra.esq + 2,
                             y_inicial,
                             estado->quadra.altura_raquete,
                             COR_RAQUETE_1,
                             '#');
    tela_inicializar_raquete(&estado->raquete_j2,
                             estado->quadra.dir - 2,
                             y_inicial,
                             estado->quadra.altura_raquete,
                             COR_RAQUETE_2,
                             '#');

    estado->y_j1_real = (double)y_inicial;
    estado->y_j2_real = (double)y_inicial;

    lancar_bola(&estado->bola, &estado->quadra, (rand() % 2 == 0) ? 1 : -1);
}

static const char *obter_nome_j2(ModoJogo modo)
{
    if (modo == MODO_CPU_FACIL)
    {
        return "CPU (FACIL)";
    }
    if (modo == MODO_CPU_MEDIO)
    {
        return "CPU (MEDIO)";
    }
    if (modo == MODO_CPU_DIFICIL)
    {
        return "CPU (DIFIC)";
    }
    return "JOGADOR 2";
}

static void desenhar_bola_com_rastro(Tela *tela, const Bola *bola)
{
    int i;
    char ch_rastro;

    for (i = bola->rastro_qtd - 1; i >= 1; i--)
    {
        ch_rastro = (i == 1) ? '*' : '.';
        tela_definir_caractere(tela, bola->rastro_y[i], bola->rastro_x[i], ch_rastro, COR_REDE);
    }

    tela_definir_caractere(tela,
                           arredondar(bola->y),
                           arredondar(bola->x),
                           'O',
                           COR_BOLA);
}

/* Monta toda a cena da partida na matriz logica da bibtela */
static void desenhar_cena_completa(Tela *tela,
                                   const EstadoPartida *estado,
                                   int cor_placar,
                                   int cor_info,
                                   int mostrar_bola)
{
    int c;
    int velocidade_pct;

    tela_limpar_matriz(tela);

    velocidade_pct = arredondar(estado->bola.fator_velocidade * 100.0);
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
                            estado->quadra.topo,
                            estado->quadra.esq,
                            estado->quadra.base,
                            estado->quadra.dir,
                            '-',
                            '|',
                            '+',
                            COR_BORDA);

    /* Destaque breve no teto/chao quando a bola quica */
    if (estado->flash_borda_sup > 0)
    {
        for (c = estado->quadra.esq + 1; c < estado->quadra.dir; c++)
        {
            tela_definir_caractere(tela, estado->quadra.topo, c, '=', COR_PLACAR);
        }
    }
    if (estado->flash_borda_inf > 0)
    {
        for (c = estado->quadra.esq + 1; c < estado->quadra.dir; c++)
        {
            tela_definir_caractere(tela, estado->quadra.base, c, '=', COR_PLACAR);
        }
    }

    /* Rede central */
    tela_desenhar_linha_vertical_pontilhada(tela,
                                            estado->quadra.topo + 1,
                                            estado->quadra.base - 1,
                                            estado->quadra.meio_x,
                                            ':',
                                            COR_REDE);

    /* Raquetes e bola */
    tela_desenhar_raquete(tela, &estado->raquete_j1);
    tela_desenhar_raquete(tela, &estado->raquete_j2);
    if (mostrar_bola)
    {
        desenhar_bola_com_rastro(tela, &estado->bola);
    }

    /* Rodape de controles */
    if (estado->modo == MODO_2_JOGADORES)
    {
        tela_escrever_centralizado(
            tela,
            tela->linhas - 1,
            "[W/S] J1   [Setas] J2   [P] Pausar   [ESC/Q] Menu",
            COR_TITULO);
    }
    else
    {
        tela_escrever_centralizado(
            tela,
            tela->linhas - 1,
            "[W/S ou Setas] Mover Raquete   [P] Pausar   [ESC/Q] Menu",
            COR_TITULO);
    }
}

static void desenhar_cena_partida(Tela *tela, const EstadoPartida *estado)
{
    desenhar_cena_completa(tela, estado, COR_PLACAR, COR_TITULO, 1);
}

/* Atualiza a posicao continua da raquete e aplica o movimento via bibtela */
static void mover_raquete_suave(Raquete *raq,
                                double *y_real,
                                int direcao,
                                double velocidade_seg,
                                int lin_min,
                                int lin_max)
{
    int y_maximo;
    int delta;

    if (direcao == 0)
    {
        return;
    }

    y_maximo = lin_max - raq->altura + 1;
    *y_real += (double)direcao * velocidade_seg * DT_FIXO;

    if (*y_real < (double)lin_min)
    {
        *y_real = (double)lin_min;
    }
    else if (*y_real > (double)y_maximo)
    {
        *y_real = (double)y_maximo;
    }

    delta = arredondar(*y_real) - raq->y;
    if (delta != 0)
    {
        tela_mover_raquete(raq, delta, lin_min, lin_max);
    }
}

/*
 * Calcula o rebote conforme o ponto onde a bola atingiu a raquete:
 * centro -> tiro mais reto; extremidades -> angulo aberto.
 * Tambem acelera a bola gradualmente a cada rebatida.
 */
static void aplicar_rebote_raquete(EstadoPartida *estado,
                                   const Raquete *raq,
                                   int nova_direcao_x)
{
    double centro_raq;
    double impacto_rel;
    double angulo;
    int velocidade_pct;

    centro_raq = (double)raq->y + ((double)(raq->altura - 1) / 2.0);
    impacto_rel = (estado->bola.y - centro_raq) / ((double)raq->altura / 2.0);

    if (impacto_rel < -1.0)
    {
        impacto_rel = -1.0;
    }
    else if (impacto_rel > 1.0)
    {
        impacto_rel = 1.0;
    }

    /* Evita rebotes 100% retos mantendo uma leve inclinacao */
    if (fabs(impacto_rel) < 0.08)
    {
        impacto_rel = (estado->bola.vy >= 0.0) ? 0.14 : -0.14;
    }

    angulo = impacto_rel * ANGULO_MAX_RAD;
    estado->bola.vx = (double)nova_direcao_x * VELOCIDADE_BOLA_SEG * cos(angulo);
    estado->bola.vy = VELOCIDADE_BOLA_SEG * sin(angulo) * ASPECTO_TERMINAL;

    if (estado->bola.fator_velocidade < FATOR_VELOCIDADE_MAX)
    {
        estado->bola.fator_velocidade += INCREMENTO_VELOCIDADE;
        if (estado->bola.fator_velocidade > FATOR_VELOCIDADE_MAX)
        {
            estado->bola.fator_velocidade = FATOR_VELOCIDADE_MAX;
        }
    }

    estado->rally_atual++;
    if (estado->rally_atual > estado->maior_rally)
    {
        estado->maior_rally = estado->rally_atual;
    }

    velocidade_pct = arredondar(estado->bola.fator_velocidade * 100.0);
    if (velocidade_pct > estado->maior_velocidade_pct)
    {
        estado->maior_velocidade_pct = velocidade_pct;
    }
}

/* Controla a raquete direita no modo 1 Jogador conforme a dificuldade */
static void atualizar_cpu(EstadoPartida *estado)
{
    double centro_cpu;
    double alvo_y;
    double vel_cpu;
    int coluna_ativacao;
    int direcao;

    estado->tempo_ia += DT_FIXO;

    if (estado->modo == MODO_CPU_FACIL)
    {
        vel_cpu = VELOCIDADE_CPU_FACIL_SEG;
        coluna_ativacao = estado->quadra.meio_x + 4;
    }
    else if (estado->modo == MODO_CPU_MEDIO)
    {
        vel_cpu = VELOCIDADE_CPU_MEDIO_SEG;
        coluna_ativacao = estado->quadra.meio_x - 12;
    }
    else
    {
        vel_cpu = VELOCIDADE_CPU_DIFICIL_SEG;
        coluna_ativacao = estado->quadra.esq + 1;
    }

    centro_cpu = estado->y_j2_real + ((double)(estado->raquete_j2.altura - 1) / 2.0);

    if (estado->bola.vx > 0.0 && estado->bola.x >= (double)coluna_ativacao)
    {
        alvo_y = estado->bola.y;
        if (estado->modo == MODO_CPU_DIFICIL)
        {
            alvo_y += estado->bola.vy * 0.08;
        }
        else if (estado->modo == MODO_CPU_FACIL)
        {
            alvo_y += sin(estado->tempo_ia * 3.0) * 1.2;
        }
    }
    else
    {
        alvo_y = (double)estado->quadra.meio_y;
    }

    direcao = 0;
    if (alvo_y < centro_cpu - 0.35)
    {
        direcao = -1;
    }
    else if (alvo_y > centro_cpu + 0.35)
    {
        direcao = 1;
    }

    mover_raquete_suave(&estado->raquete_j2,
                        &estado->y_j2_real,
                        direcao,
                        vel_cpu,
                        estado->quadra.topo + 1,
                        estado->quadra.base - 1);
}

/*
 * Animacao curta ao marcar ponto: explode particulas em 8 direcoes no local
 * do impacto e pisca a borda lateral atingida junto com o placar.
 */
static void animar_ponto_lateral(Tela *tela,
                                 const EstadoPartida *estado,
                                 int impacto_x,
                                 int impacto_y,
                                 int lateral_direita,
                                 int cor_vencedor,
                                 const char *mensagem_ponto)
{
    static const int dx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
    static const int dy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
    int frame;
    int i;
    int l;
    int raio;
    int px;
    int py;
    int borda_col;
    int piscar;
    char ch_particula;

    borda_col = lateral_direita ? estado->quadra.dir : estado->quadra.esq;

    for (frame = 0; frame < 14; frame++)
    {
        piscar = ((frame / 2) % 2 == 0);

        desenhar_cena_completa(tela,
                               estado,
                               piscar ? cor_vencedor : COR_PLACAR,
                               piscar ? COR_PLACAR : COR_TITULO,
                               0);

        for (l = estado->quadra.topo + 1; l < estado->quadra.base; l++)
        {
            tela_definir_caractere(tela,
                                   l,
                                   borda_col,
                                   piscar ? '!' : '#',
                                   piscar ? COR_ALERTA : cor_vencedor);
        }

        if (frame < 3)
        {
            tela_definir_caractere(tela, impacto_y, impacto_x, 'X', COR_PLACAR);
            raio = 1;
            ch_particula = '*';
        }
        else if (frame < 7)
        {
            tela_definir_caractere(tela, impacto_y, impacto_x, '+', COR_ALERTA);
            raio = 2;
            ch_particula = '*';
        }
        else if (frame < 11)
        {
            raio = 3;
            ch_particula = '+';
        }
        else
        {
            raio = 4;
            ch_particula = '.';
        }

        for (i = 0; i < 8; i++)
        {
            px = impacto_x + dx[i] * raio;
            py = impacto_y + dy[i] * ((raio + 1) / 2);

            if (px > estado->quadra.esq && px < estado->quadra.dir &&
                py > estado->quadra.topo && py < estado->quadra.base)
            {
                tela_definir_caractere(tela,
                                       py,
                                       px,
                                       ch_particula,
                                       (i % 2 == 0) ? COR_PLACAR : cor_vencedor);
            }
        }

        if (frame >= 2)
        {
            tela_escrever_centralizado(tela,
                                       estado->quadra.meio_y - 1,
                                       mensagem_ponto,
                                       piscar ? cor_vencedor : COR_PLACAR);
        }

        tela_renderizar(tela);
        tela_aguardar_ms(38);
    }

    /* Descarta teclas acumuladas durante a animacao */
    while (tela_capturar_tecla() != TECLA_NENHUMA)
    {
    }
}

/*
 * Move a bola, trata colisoes com teto/chao/raquetes e verifica pontuacao.
 * Retorna 1 se houve ponto, 0 caso contrario.
 */
static int atualizar_bola(Tela *tela, EstadoPartida *estado)
{
    double x_ant;
    double lim_sup;
    double lim_inf;
    int impacto_y;

    if (estado->flash_borda_sup > 0)
    {
        estado->flash_borda_sup--;
    }
    if (estado->flash_borda_inf > 0)
    {
        estado->flash_borda_inf--;
    }

    x_ant = estado->bola.x;

    /* Move nos dois eixos no mesmo passo */
    estado->bola.x += estado->bola.vx * estado->bola.fator_velocidade * DT_FIXO;
    estado->bola.y += estado->bola.vy * estado->bola.fator_velocidade * DT_FIXO;

    /* Colisao com borda superior e inferior */
    lim_sup = (double)(estado->quadra.topo + 1);
    lim_inf = (double)(estado->quadra.base - 1);

    if (estado->bola.y < lim_sup)
    {
        estado->bola.y = lim_sup;
        estado->bola.vy = fabs(estado->bola.vy);
        estado->flash_borda_sup = 8;
    }
    else if (estado->bola.y > lim_inf)
    {
        estado->bola.y = lim_inf;
        estado->bola.vy = -fabs(estado->bola.vy);
        estado->flash_borda_inf = 8;
    }

    /* Colisao com a raquete esquerda (Jogador 1) */
    if (estado->bola.vx < 0.0 &&
        x_ant >= (double)estado->raquete_j1.x &&
        estado->bola.x <= (double)estado->raquete_j1.x + 1.0 &&
        estado->bola.y >= (double)estado->raquete_j1.y - 0.6 &&
        estado->bola.y <= (double)(estado->raquete_j1.y + estado->raquete_j1.altura - 1) + 0.6)
    {
        estado->bola.x = (double)estado->raquete_j1.x + 1.0;
        aplicar_rebote_raquete(estado, &estado->raquete_j1, 1);
    }

    /* Colisao com a raquete direita (Jogador 2 ou CPU) */
    if (estado->bola.vx > 0.0 &&
        x_ant <= (double)estado->raquete_j2.x &&
        estado->bola.x >= (double)estado->raquete_j2.x - 1.0 &&
        estado->bola.y >= (double)estado->raquete_j2.y - 0.6 &&
        estado->bola.y <= (double)(estado->raquete_j2.y + estado->raquete_j2.altura - 1) + 0.6)
    {
        estado->bola.x = (double)estado->raquete_j2.x - 1.0;
        aplicar_rebote_raquete(estado, &estado->raquete_j2, -1);
    }

    /* Ponto na lateral esquerda (ponto do J2 / CPU) */
    if (estado->bola.x <= (double)(estado->quadra.esq + 1))
    {
        impacto_y = arredondar(estado->bola.y);
        if (impacto_y < estado->quadra.topo + 1)
        {
            impacto_y = estado->quadra.topo + 1;
        }
        else if (impacto_y > estado->quadra.base - 1)
        {
            impacto_y = estado->quadra.base - 1;
        }

        estado->pontos_j2++;
        estado->rally_atual = 0;

        animar_ponto_lateral(tela,
                             estado,
                             estado->quadra.esq + 1,
                             impacto_y,
                             0,
                             COR_RAQUETE_2,
                             (estado->modo == MODO_2_JOGADORES)
                                 ? "+1 PONTO PARA JOGADOR 2!"
                                 : "+1 PONTO PARA A CPU!");

        if (estado->pontos_j2 < META_PONTOS)
        {
            lancar_bola(&estado->bola, &estado->quadra, -1);
        }
        return 1;
    }

    /* Ponto na lateral direita (ponto do J1) */
    if (estado->bola.x >= (double)(estado->quadra.dir - 1))
    {
        impacto_y = arredondar(estado->bola.y);
        if (impacto_y < estado->quadra.topo + 1)
        {
            impacto_y = estado->quadra.topo + 1;
        }
        else if (impacto_y > estado->quadra.base - 1)
        {
            impacto_y = estado->quadra.base - 1;
        }

        estado->pontos_j1++;
        estado->rally_atual = 0;

        animar_ponto_lateral(tela,
                             estado,
                             estado->quadra.dir - 1,
                             impacto_y,
                             1,
                             COR_RAQUETE_1,
                             "+1 PONTO PARA JOGADOR 1!");

        if (estado->pontos_j1 < META_PONTOS)
        {
            lancar_bola(&estado->bola, &estado->quadra, 1);
        }
        return 1;
    }

    registrar_rastro_bola(&estado->bola,
                          arredondar(estado->bola.x),
                          arredondar(estado->bola.y));
    return 0;
}

/* Janela de pausa centralizada com fundo limpo */
static EstadoFluxo exibir_pausa(Tela *tela, const EstadoPartida *estado)
{
    int tecla;
    int lin_ini;
    int col_ini;
    int col_fim;

    lin_ini = estado->quadra.meio_y - 4;
    col_ini = estado->quadra.meio_x - 22;
    col_fim = estado->quadra.meio_x + 22;

    tela_configurar_bloqueio(35);

    while (1)
    {
        desenhar_cena_partida(tela, estado);
        tela_preencher_retangulo(tela, lin_ini + 1, col_ini + 1, lin_ini + 6, col_fim - 1, ' ', COR_PADRAO);
        tela_desenhar_retangulo(tela, lin_ini, col_ini, lin_ini + 7, col_fim, '=', '|', '+', COR_ALERTA);
        tela_escrever_centralizado(tela, lin_ini + 2, "JOGO PAUSADO", COR_ALERTA);
        tela_escrever_centralizado(tela, lin_ini + 4, "[P / Espaco] Continuar", COR_PLACAR);
        tela_escrever_centralizado(tela, lin_ini + 5, "[R] Reiniciar   [Q / ESC] Menu Principal", COR_PADRAO);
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

/*
 * Le teclas de controle (P, Q, ESC) via getch() e movimenta as raquetes:
 * - No Windows: usa leitura continua (GetAsyncKeyState) para fluidez em 2P.
 * - No Linux: move 1 celula por evento do getch().
 */
static EstadoFluxo ler_entradas_partida(Tela *tela, EstadoPartida *estado)
{
    int tecla;
    int lidos;
    int dir_j1;
    int dir_j2;
    int lin_min;
    int lin_max;
    int usa_leitura_continua;
    EstadoFluxo acao_pausa;

    lin_min = estado->quadra.topo + 1;
    lin_max = estado->quadra.base - 1;
    usa_leitura_continua = tela_suporta_leitura_continua();

    lidos = 0;
    while (lidos < 16 && (tecla = tela_capturar_tecla()) != TECLA_NENHUMA)
    {
        lidos++;

        if (tecla == 'p' || tecla == 'P')
        {
            acao_pausa = exibir_pausa(tela, estado);
            if (acao_pausa != FLUXO_CONTINUAR)
            {
                return acao_pausa;
            }
            break;
        }

        if (tecla == 'q' || tecla == 'Q' || tecla == TECLA_ESC)
        {
            return FLUXO_MENU;
        }

        /* Fallback para Linux (onde nao ha GetAsyncKeyState) */
        if (!usa_leitura_continua)
        {
            if (tecla == 'w' || tecla == 'W')
            {
                tela_mover_raquete(&estado->raquete_j1, -1, lin_min, lin_max);
                estado->y_j1_real = (double)estado->raquete_j1.y;
            }
            else if (tecla == 's' || tecla == 'S')
            {
                tela_mover_raquete(&estado->raquete_j1, 1, lin_min, lin_max);
                estado->y_j1_real = (double)estado->raquete_j1.y;
            }
            else if (tecla == TECLA_CIMA)
            {
                if (estado->modo == MODO_2_JOGADORES)
                {
                    tela_mover_raquete(&estado->raquete_j2, -1, lin_min, lin_max);
                    estado->y_j2_real = (double)estado->raquete_j2.y;
                }
                else
                {
                    tela_mover_raquete(&estado->raquete_j1, -1, lin_min, lin_max);
                    estado->y_j1_real = (double)estado->raquete_j1.y;
                }
            }
            else if (tecla == TECLA_BAIXO)
            {
                if (estado->modo == MODO_2_JOGADORES)
                {
                    tela_mover_raquete(&estado->raquete_j2, 1, lin_min, lin_max);
                    estado->y_j2_real = (double)estado->raquete_j2.y;
                }
                else
                {
                    tela_mover_raquete(&estado->raquete_j1, 1, lin_min, lin_max);
                    estado->y_j1_real = (double)estado->raquete_j1.y;
                }
            }
        }
    }

    if (usa_leitura_continua)
    {
        dir_j1 = 0;
        dir_j2 = 0;

        if (tela_tecla_pressionada('W'))
        {
            dir_j1 -= 1;
        }
        if (tela_tecla_pressionada('S'))
        {
            dir_j1 += 1;
        }

        if (estado->modo == MODO_2_JOGADORES)
        {
            if (tela_tecla_pressionada(TECLA_CIMA))
            {
                dir_j2 -= 1;
            }
            if (tela_tecla_pressionada(TECLA_BAIXO))
            {
                dir_j2 += 1;
            }
        }
        else
        {
            if (tela_tecla_pressionada(TECLA_CIMA))
            {
                dir_j1 -= 1;
            }
            if (tela_tecla_pressionada(TECLA_BAIXO))
            {
                dir_j1 += 1;
            }
            if (dir_j1 < -1)
            {
                dir_j1 = -1;
            }
            else if (dir_j1 > 1)
            {
                dir_j1 = 1;
            }
        }

        mover_raquete_suave(&estado->raquete_j1,
                            &estado->y_j1_real,
                            dir_j1,
                            VELOCIDADE_JOGADOR_SEG,
                            lin_min,
                            lin_max);

        if (estado->modo == MODO_2_JOGADORES)
        {
            mover_raquete_suave(&estado->raquete_j2,
                                &estado->y_j2_real,
                                dir_j2,
                                VELOCIDADE_JOGADOR_SEG,
                                lin_min,
                                lin_max);
        }
    }

    return FLUXO_CONTINUAR;
}

/* Tela de fim de partida com resumo e opcao de jogar novamente */
static EstadoFluxo exibir_fim_de_partida(Tela *tela, const EstadoPartida *estado)
{
    static const char *opcoes[3] = {
        "Jogar Novamente (Mesmo Modo)",
        "Voltar ao Menu Principal",
        "Sair do Jogo"};
    int selecionado;
    int tecla;
    int i;
    int base_y;
    int col_ini;
    int col_fim;
    int cor_item;
    char titulo_vencedor[64];
    char resumo_placar[128];
    char resumo_stats[128];
    char item[128];

    if (estado->pontos_j1 >= META_PONTOS)
    {
        sprintf(titulo_vencedor, "VITORIA DO JOGADOR 1!");
    }
    else if (estado->modo == MODO_2_JOGADORES)
    {
        sprintf(titulo_vencedor, "VITORIA DO JOGADOR 2!");
    }
    else
    {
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

    while (1)
    {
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
        if (base_y < 2)
        {
            base_y = 2;
        }
        col_ini = (tela->colunas - 60) / 2;
        if (col_ini < 3)
        {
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

        for (i = 0; i < 3; i++)
        {
            if (i == selecionado)
            {
                sprintf(item, " >> %s << ", opcoes[i]);
                cor_item = COR_DESTAQUE;
            }
            else
            {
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
        if (tecla == TECLA_CIMA || tecla == 'w' || tecla == 'W')
        {
            selecionado = (selecionado + 2) % 3;
        }
        else if (tecla == TECLA_BAIXO || tecla == 's' || tecla == 'S')
        {
            selecionado = (selecionado + 1) % 3;
        }
        else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO)
        {
            if (selecionado == 0)
            {
                return FLUXO_REINICIAR;
            }
            if (selecionado == 1)
            {
                return FLUXO_MENU;
            }
            return FLUXO_SAIR;
        }
        else if (tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q')
        {
            return FLUXO_SAIR;
        }
    }
}

/* Laco principal da partida: le teclado, atualiza fisica, desenha e aguarda 16 ms */
static EstadoFluxo executar_partida(Tela *tela, ModoJogo modo)
{
    EstadoPartida estado;
    EstadoFluxo fluxo;

    tela_atualizar_dimensoes(tela);
    inicializar_partida(tela, &estado, modo);
    tela_configurar_bloqueio(0);

    while (1)
    {
        fluxo = ler_entradas_partida(tela, &estado);
        if (fluxo == FLUXO_MENU)
        {
            return FLUXO_MENU;
        }
        if (fluxo == FLUXO_REINICIAR)
        {
            inicializar_partida(tela, &estado, modo);
            continue;
        }

        if (estado.modo != MODO_2_JOGADORES)
        {
            atualizar_cpu(&estado);
        }

        if (atualizar_bola(tela, &estado))
        {
            if (estado.pontos_j1 >= META_PONTOS || estado.pontos_j2 >= META_PONTOS)
            {
                return exibir_fim_de_partida(tela, &estado);
            }
            continue;
        }

        desenhar_cena_partida(tela, &estado);
        tela_renderizar(tela);
        tela_aguardar_ms(FRAME_MS);
    }
}

static void exibir_instrucoes(Tela *tela)
{
    int tecla;
    int base_y;
    int col_ini;

    tela_configurar_bloqueio(35);

    while (1)
    {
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
        if (base_y < 2)
        {
            base_y = 2;
        }
        col_ini = (tela->colunas - 64) / 2;
        if (col_ini < 4)
        {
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
        if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO ||
            tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q')
        {
            return;
        }
    }
}

int main(void)
{
    static const char *opcoes_menu[6] = {
        "1 Jogador - vs CPU (Facil)",
        "1 Jogador - vs CPU (Medio)",
        "1 Jogador - vs CPU (Dificil)",
        "2 Jogadores - Local (W/S vs Setas)",
        "Instrucoes e Controles",
        "Sair"};
    Tela tela;
    int escolha;
    EstadoFluxo fluxo;
    ModoJogo modo;

    srand((unsigned int)time(NULL));
    tela_inicializar(&tela, 0);

    while (1)
    {
        escolha = tela_exibir_menu(&tela,
                                   "PONG INTERATIVO",
                                   "Selecione o modo de jogo:",
                                   opcoes_menu,
                                   6);

        if (escolha == -1 || escolha == 5)
        {
            break;
        }

        if (escolha == 4)
        {
            exibir_instrucoes(&tela);
            continue;
        }

        if (escolha == 0)
        {
            modo = MODO_CPU_FACIL;
        }
        else if (escolha == 1)
        {
            modo = MODO_CPU_MEDIO;
        }
        else if (escolha == 2)
        {
            modo = MODO_CPU_DIFICIL;
        }
        else
        {
            modo = MODO_2_JOGADORES;
        }

        do
        {
            fluxo = executar_partida(&tela, modo);
        } while (fluxo == FLUXO_REINICIAR);

        if (fluxo == FLUXO_SAIR)
        {
            break;
        }
    }

    tela_encerrar();
    return 0;
}