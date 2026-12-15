/*
 * bibtela.c - Implementacao da biblioteca TUI com matriz de tela e curses
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90)
 */

#include "bibtela.h"
#include <stdio.h>
#include <string.h>

#if defined(_WIN32) || defined(__MINGW32__)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

/*
 * Buffer sombra: guarda o que foi desenhado no quadro anterior.
 * Assim, tela_renderizar() so envia ao terminal as celulas que mudaram,
 * evitando lentidao no Windows Terminal.
 */
static int g_cores_ativas = 0;
static char g_ultimo_char[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
static int g_ultima_cor[TELA_MAX_LINHAS][TELA_MAX_COLUNAS];
static int g_ultimo_offset_y = -1;
static int g_ultimo_offset_x = -1;
static int g_ultimas_linhas = -1;
static int g_ultimas_colunas = -1;
static int g_render_inicializado = 0;

/* Converte o codigo de cor da bibtela para o atributo do curses */
static chtype obter_atributo_cor(int cor)
{
    chtype attr;

    if (!g_cores_ativas || cor <= COR_PADRAO)
    {
        return (cor == COR_DESTAQUE) ? A_REVERSE : A_NORMAL;
    }

    attr = (chtype)COLOR_PAIR(cor);

    if (cor == COR_BORDA || cor == COR_PLACAR || cor == COR_RAQUETE_1 ||
        cor == COR_RAQUETE_2 || cor == COR_BOLA || cor == COR_TITULO ||
        cor == COR_ALERTA)
    {
        attr |= A_BOLD;
    }

    return attr;
}

/* Inicializa os 9 pares de cores do jogo caso o terminal suporte cores */
static void inicializar_cores(void)
{
    if (has_colors())
    {
        start_color();
        init_pair(COR_BORDA, COLOR_CYAN, COLOR_BLACK);
        init_pair(COR_PLACAR, COLOR_YELLOW, COLOR_BLACK);
        init_pair(COR_RAQUETE_1, COLOR_GREEN, COLOR_BLACK);
        init_pair(COR_RAQUETE_2, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(COR_BOLA, COLOR_WHITE, COLOR_BLACK);
        init_pair(COR_TITULO, COLOR_CYAN, COLOR_BLACK);
        init_pair(COR_DESTAQUE, COLOR_BLACK, COLOR_CYAN);
        init_pair(COR_ALERTA, COLOR_RED, COLOR_BLACK);
        init_pair(COR_REDE, COLOR_BLUE, COLOR_BLACK);
        g_cores_ativas = 1;
    }
    else
    {
        g_cores_ativas = 0;
    }
}

/* Alinha o buffer sombra com o estado limpo apos erase() */
static void resetar_buffer_sombra(void)
{
    int l;
    int c;

    for (l = 0; l < TELA_MAX_LINHAS; l++)
    {
        for (c = 0; c < TELA_MAX_COLUNAS; c++)
        {
            g_ultimo_char[l][c] = ' ';
            g_ultima_cor[l][c] = COR_PADRAO;
        }
    }
}

void tela_invalidar_render(void)
{
    g_render_inicializado = 0;
}

void tela_atualizar_dimensoes(Tela *tela)
{
    int max_y;
    int max_x;

    if (tela == NULL)
    {
        return;
    }

    getmaxyx(stdscr, max_y, max_x);

    if (max_y < TELA_LINHAS)
    {
        tela->linhas = TELA_LINHAS;
    }
    else if (max_y > TELA_MAX_LINHAS)
    {
        tela->linhas = TELA_MAX_LINHAS;
    }
    else
    {
        tela->linhas = max_y;
    }

    if (max_x < TELA_COLUNAS)
    {
        tela->colunas = TELA_COLUNAS;
    }
    else if (max_x > TELA_MAX_COLUNAS)
    {
        tela->colunas = TELA_MAX_COLUNAS;
    }
    else
    {
        tela->colunas = max_x;
    }
}

void tela_inicializar(Tela *tela, int atraso_ms)
{
    if (tela == NULL)
    {
        return;
    }

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    leaveok(stdscr, TRUE);
    curs_set(0);

    inicializar_cores();
    tela_configurar_bloqueio(atraso_ms);
    tela_atualizar_dimensoes(tela);
    tela_limpar_matriz(tela);
    tela_invalidar_render();

    clear();
    refresh();
}

void tela_encerrar(void)
{
    nocbreak();
    echo();
    curs_set(1);
    endwin();
}

/*
 * Configura o comportamento de espera do getch():
 * - atraso_ms == 0 : modo nao bloqueante (zera timeout antes do nodelay,
 *                    essencial no PDCurses 3.4 para nao manter atraso antigo).
 * - atraso_ms > 0  : aguarda ate atraso_ms ms (ideal para menus/pausa).
 * - atraso_ms < 0  : bloqueia indefinidamente ate uma tecla ser pressionada.
 */
void tela_configurar_bloqueio(int atraso_ms)
{
    if (atraso_ms == 0)
    {
        timeout(0);
        nodelay(stdscr, TRUE);
    }
    else if (atraso_ms > 0)
    {
        nodelay(stdscr, FALSE);
        timeout(atraso_ms);
    }
    else
    {
        nodelay(stdscr, FALSE);
        timeout(-1);
    }
}

int tela_capturar_tecla(void)
{
    int ch;

    ch = getch();
    if (ch == ERR || ch == KEY_RESIZE)
    {
        return TECLA_NENHUMA;
    }

    if (ch == '\r' || ch == '\n' || ch == KEY_ENTER)
    {
        return TECLA_ENTER;
    }

    return ch;
}

int tela_suporta_leitura_continua(void)
{
#if defined(_WIN32) || defined(__MINGW32__)
    return 1;
#else
    return 0;
#endif
}

/*
 * No Windows, GetAsyncKeyState le diretamente se a tecla esta pressionada
 * agora, permitindo que os dois jogadores movam as raquetes juntos sem
 * atraso de repeticao do sistema operacional.
 */
int tela_tecla_pressionada(int codigo_tecla)
{
#if defined(_WIN32) || defined(__MINGW32__)
    int vk;

    if (codigo_tecla == TECLA_CIMA)
    {
        vk = VK_UP;
    }
    else if (codigo_tecla == TECLA_BAIXO)
    {
        vk = VK_DOWN;
    }
    else if (codigo_tecla == TECLA_ESQUERDA)
    {
        vk = VK_LEFT;
    }
    else if (codigo_tecla == TECLA_DIREITA)
    {
        vk = VK_RIGHT;
    }
    else if (codigo_tecla == TECLA_ESC)
    {
        vk = VK_ESCAPE;
    }
    else if (codigo_tecla == TECLA_ESPACO)
    {
        vk = VK_SPACE;
    }
    else if (codigo_tecla == TECLA_ENTER)
    {
        vk = VK_RETURN;
    }
    else if (codigo_tecla >= 'a' && codigo_tecla <= 'z')
    {
        vk = codigo_tecla - ('a' - 'A');
    }
    else
    {
        vk = codigo_tecla;
    }

    return ((GetAsyncKeyState(vk) & 0x8000) != 0) ? 1 : 0;
#else
    (void)codigo_tecla;
    return 0;
#endif
}

int tela_suporta_relogio_ms(void)
{
#if defined(_WIN32) || defined(__MINGW32__)
    return 1;
#else
    return 0;
#endif
}

/* Retorna o tempo decorrido em milissegundos usando API leve do Windows */
unsigned long tela_tempo_ms(void)
{
#if defined(_WIN32) || defined(__MINGW32__)
    return (unsigned long)GetTickCount();
#else
    return 0UL;
#endif
}

void tela_aguardar_ms(int ms)
{
    if (ms > 0)
    {
#if defined(_WIN32) || defined(__MINGW32__)
        Sleep((DWORD)ms);
#else
        napms(ms);
#endif
    }
}

void tela_limpar_matriz(Tela *tela)
{
    int l;
    int c;

    if (tela == NULL)
    {
        return;
    }

    for (l = 0; l < TELA_MAX_LINHAS; l++)
    {
        for (c = 0; c < TELA_MAX_COLUNAS; c++)
        {
            tela->matriz[l][c] = ' ';
            tela->cores[l][c] = COR_PADRAO;
        }
    }
}

void tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor)
{
    if (tela == NULL)
    {
        return;
    }

    if (linha < 0 || linha >= tela->linhas || coluna < 0 || coluna >= tela->colunas)
    {
        return;
    }

    tela->matriz[linha][coluna] = ch;
    tela->cores[linha][coluna] = cor;
}

void tela_escrever_texto(Tela *tela, int linha, int coluna, const char *texto, int cor)
{
    int i;

    if (tela == NULL || texto == NULL)
    {
        return;
    }

    for (i = 0; texto[i] != '\0'; i++)
    {
        tela_definir_caractere(tela, linha, coluna + i, texto[i], cor);
    }
}

void tela_escrever_centralizado(Tela *tela, int linha, const char *texto, int cor)
{
    int col_ini;

    if (tela == NULL || texto == NULL)
    {
        return;
    }

    col_ini = (tela->colunas - (int)strlen(texto)) / 2;
    if (col_ini < 0)
    {
        col_ini = 0;
    }

    tela_escrever_texto(tela, linha, col_ini, texto, cor);
}

void tela_preencher_retangulo(Tela *tela,
                              int lin_ini,
                              int col_ini,
                              int lin_fim,
                              int col_fim,
                              char ch,
                              int cor)
{
    int l;
    int c;

    if (tela == NULL)
    {
        return;
    }

    for (l = lin_ini; l <= lin_fim; l++)
    {
        for (c = col_ini; c <= col_fim; c++)
        {
            tela_definir_caractere(tela, l, c, ch, cor);
        }
    }
}

void tela_desenhar_retangulo(Tela *tela,
                             int lin_ini,
                             int col_ini,
                             int lin_fim,
                             int col_fim,
                             char borda_h,
                             char borda_v,
                             char canto,
                             int cor)
{
    int l;
    int c;

    if (tela == NULL)
    {
        return;
    }

    for (c = col_ini; c <= col_fim; c++)
    {
        tela_definir_caractere(tela, lin_ini, c, borda_h, cor);
        tela_definir_caractere(tela, lin_fim, c, borda_h, cor);
    }

    for (l = lin_ini + 1; l < lin_fim; l++)
    {
        tela_definir_caractere(tela, l, col_ini, borda_v, cor);
        tela_definir_caractere(tela, l, col_fim, borda_v, cor);
    }

    tela_definir_caractere(tela, lin_ini, col_ini, canto, cor);
    tela_definir_caractere(tela, lin_ini, col_fim, canto, cor);
    tela_definir_caractere(tela, lin_fim, col_ini, canto, cor);
    tela_definir_caractere(tela, lin_fim, col_fim, canto, cor);
}

void tela_desenhar_linha_vertical_pontilhada(Tela *tela,
                                             int lin_ini,
                                             int lin_fim,
                                             int coluna,
                                             char simbolo,
                                             int cor)
{
    int l;

    if (tela == NULL)
    {
        return;
    }

    for (l = lin_ini; l <= lin_fim; l++)
    {
        if ((l - lin_ini) % 2 == 0)
        {
            tela_definir_caractere(tela, l, coluna, simbolo, cor);
        }
    }
}

void tela_renderizar(const Tela *tela)
{
    int l;
    int c;
    int max_y;
    int max_x;
    int offset_y;
    int offset_x;
    int lim_linhas;
    int lim_colunas;
    int cor_atual;
    int cor_ativa;
    int mudou_algo;
    char ch_atual;

    if (tela == NULL)
    {
        return;
    }

    getmaxyx(stdscr, max_y, max_x);

    /* Centraliza a matriz na janela real do terminal */
    offset_y = (max_y > tela->linhas) ? (max_y - tela->linhas) / 2 : 0;
    offset_x = (max_x > tela->colunas) ? (max_x - tela->colunas) / 2 : 0;
    lim_linhas = (tela->linhas < max_y) ? tela->linhas : max_y;
    lim_colunas = (tela->colunas < max_x) ? tela->colunas : max_x;

    mudou_algo = 0;

    /* Limpa a tela fisica apenas na primeira vez ou se o terminal mudar de tamanho */
    if (!g_render_inicializado ||
        offset_y != g_ultimo_offset_y ||
        offset_x != g_ultimo_offset_x ||
        lim_linhas != g_ultimas_linhas ||
        lim_colunas != g_ultimas_colunas)
    {
        erase();
        resetar_buffer_sombra();
        g_ultimo_offset_y = offset_y;
        g_ultimo_offset_x = offset_x;
        g_ultimas_linhas = lim_linhas;
        g_ultimas_colunas = lim_colunas;
        g_render_inicializado = 1;
        mudou_algo = 1;
    }

    cor_ativa = -1;

    /* Desenha no terminal apenas as celulas diferentes do quadro anterior */
    for (l = 0; l < lim_linhas; l++)
    {
        for (c = 0; c < lim_colunas; c++)
        {
            ch_atual = tela->matriz[l][c];
            cor_atual = tela->cores[l][c];

            if (ch_atual != g_ultimo_char[l][c] || cor_atual != g_ultima_cor[l][c])
            {
                if (cor_atual != cor_ativa)
                {
                    attrset(obter_atributo_cor(cor_atual));
                    cor_ativa = cor_atual;
                }
                mvaddch(offset_y + l, offset_x + c, (chtype)(unsigned char)ch_atual);
                g_ultimo_char[l][c] = ch_atual;
                g_ultima_cor[l][c] = cor_atual;
                mudou_algo = 1;
            }
        }
    }

    if (cor_ativa != -1)
    {
        attrset(A_NORMAL);
    }

    if (mudou_algo)
    {
        refresh();
    }
}

void tela_inicializar_raquete(Raquete *raquete,
                              int x,
                              int y,
                              int altura,
                              int cor,
                              char simbolo)
{
    if (raquete == NULL)
    {
        return;
    }

    raquete->x = x;
    raquete->y = y;
    raquete->altura = (altura > 0) ? altura : 1;
    raquete->cor = cor;
    raquete->simbolo = simbolo;
}

void tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max)
{
    int novo_y;
    int y_maximo;

    if (raquete == NULL)
    {
        return;
    }

    y_maximo = lin_max - raquete->altura + 1;
    if (y_maximo < lin_min)
    {
        y_maximo = lin_min;
    }

    novo_y = raquete->y + delta_y;
    if (novo_y < lin_min)
    {
        novo_y = lin_min;
    }
    else if (novo_y > y_maximo)
    {
        novo_y = y_maximo;
    }

    raquete->y = novo_y;
}

void tela_desenhar_raquete(Tela *tela, const Raquete *raquete)
{
    int i;

    if (tela == NULL || raquete == NULL)
    {
        return;
    }

    for (i = 0; i < raquete->altura; i++)
    {
        tela_definir_caractere(tela,
                               raquete->y + i,
                               raquete->x,
                               raquete->simbolo,
                               raquete->cor);
    }
}

void tela_desenhar_placar_destaque(Tela *tela,
                                   int pontos_j1,
                                   int pontos_j2,
                                   const char *nome_j1,
                                   const char *nome_j2,
                                   int velocidade_pct,
                                   int rally,
                                   int meta_pontos,
                                   int cor_placar,
                                   int cor_info)
{
    char linha_placar[256];
    char linha_info[256];
    const char *n1;
    const char *n2;

    if (tela == NULL)
    {
        return;
    }

    n1 = (nome_j1 != NULL) ? nome_j1 : "JOGADOR 1";
    n2 = (nome_j2 != NULL) ? nome_j2 : "JOGADOR 2";

    sprintf(linha_placar, "%-12s [%02d]   x   [%02d] %12s", n1, pontos_j1, pontos_j2, n2);
    sprintf(linha_info,
            "PONG INTERATIVO  |  META: %d PTS  |  VELOCIDADE: %3d%%  |  RALLY: %02d",
            meta_pontos,
            velocidade_pct,
            rally);

    tela_escrever_centralizado(tela, 0, linha_placar, cor_placar);
    tela_escrever_centralizado(tela, 1, linha_info, cor_info);
}

void tela_desenhar_placar(Tela *tela,
                          int pontos_j1,
                          int pontos_j2,
                          const char *nome_j1,
                          const char *nome_j2,
                          int velocidade_pct,
                          int rally,
                          int meta_pontos)
{
    tela_desenhar_placar_destaque(tela,
                                  pontos_j1,
                                  pontos_j2,
                                  nome_j1,
                                  nome_j2,
                                  velocidade_pct,
                                  rally,
                                  meta_pontos,
                                  COR_PLACAR,
                                  COR_TITULO);
}

int tela_exibir_menu(Tela *tela,
                     const char *titulo,
                     const char *subtitulo,
                     const char *opcoes[],
                     int num_opcoes)
{
    int selecionado;
    int tecla;
    int i;
    int altura_caixa;
    int lin_ini;
    int lin_fim;
    int col_ini;
    int col_fim;
    int cor_item;
    char buffer[256];

    if (tela == NULL || opcoes == NULL || num_opcoes <= 0)
    {
        return -1;
    }

    selecionado = 0;
    flushinp();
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
        tela_escrever_centralizado(tela,
                                   2,
                                   "PROJETO PONG - BIBTELA TUI (ANSI C)",
                                   COR_TITULO);
        tela_escrever_centralizado(tela,
                                   3,
                                   "Programacao Estruturada | Samuel, Luidi e Savio",
                                   COR_REDE);

        altura_caixa = num_opcoes + 7;
        lin_ini = 5 + ((tela->linhas - 8) - altura_caixa) / 2;
        if (lin_ini < 5)
        {
            lin_ini = 5;
        }
        lin_fim = lin_ini + altura_caixa - 1;
        if (lin_fim > tela->linhas - 4)
        {
            lin_fim = tela->linhas - 4;
        }

        col_ini = (tela->colunas - 64) / 2;
        if (col_ini < 3)
        {
            col_ini = 3;
        }
        col_fim = tela->colunas - 1 - col_ini;

        tela_desenhar_retangulo(tela, lin_ini, col_ini, lin_fim, col_fim, '-', '|', '+', COR_BORDA);

        if (titulo != NULL)
        {
            tela_escrever_centralizado(tela, lin_ini + 2, titulo, COR_PLACAR);
        }
        if (subtitulo != NULL)
        {
            tela_escrever_centralizado(tela, lin_ini + 3, subtitulo, COR_PADRAO);
        }

        for (i = 0; i < num_opcoes; i++)
        {
            if (i == selecionado)
            {
                sprintf(buffer, " >> %s << ", opcoes[i]);
                cor_item = COR_DESTAQUE;
            }
            else
            {
                sprintf(buffer, "    %s    ", opcoes[i]);
                cor_item = COR_PADRAO;
            }
            tela_escrever_centralizado(tela, lin_ini + 5 + i, buffer, cor_item);
        }

        tela_escrever_centralizado(tela,
                                   tela->linhas - 2,
                                   "[Setas/W/S] Navegar   [Enter] Confirmar   [ESC] Sair",
                                   COR_TITULO);

        tela_renderizar(tela);

        tecla = tela_capturar_tecla();
        if (tecla == TECLA_CIMA || tecla == 'w' || tecla == 'W')
        {
            selecionado = (selecionado - 1 + num_opcoes) % num_opcoes;
        }
        else if (tecla == TECLA_BAIXO || tecla == 's' || tecla == 'S')
        {
            selecionado = (selecionado + 1) % num_opcoes;
        }
        else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO)
        {
            return selecionado;
        }
        else if (tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q')
        {
            return -1;
        }
    }
}