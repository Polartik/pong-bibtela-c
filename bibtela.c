/*
 * bibtela.c - Implementacao da biblioteca TUI com matriz de tela e curses
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90) - Tema Visual Laser Neon
 */

#include "bibtela.h"
#include <stdio.h>
#include <string.h>

/* Estado interno para controlar se o suporte a cores foi habilitado */
static int g_cores_ativas = 0;

/*
 * Funcao auxiliar interna: retorna os atributos do curses correspondentes ao
 * identificador de cor da bibtela, aplicando brilho intenso (A_BOLD) para o
 * aspecto laser neon e inversao (A_REVERSE) nos claroes de impacto.
 */
static chtype obter_atributo_cor(int cor) {
    chtype attr;

    if (!g_cores_ativas || cor <= COR_PADRAO) {
        if (cor == COR_DESTAQUE) {
            return A_REVERSE;
        }
        return A_NORMAL;
    }

    attr = (chtype)COLOR_PAIR(cor);

    /* Claroes de impacto recebem brilho maximo e fundo invertido */
    if (cor == COR_FLASH_BORDA || cor == COR_FLASH_RAQUETE_1 ||
        cor == COR_FLASH_RAQUETE_2) {
        attr |= (A_BOLD | A_REVERSE);
        return attr;
    }

    /* Elementos laser neon recebem alta intensidade luminosa */
    if (cor == COR_BORDA || cor == COR_PLACAR || cor == COR_RAQUETE_1 ||
        cor == COR_RAQUETE_2 || cor == COR_BOLA || cor == COR_TITULO ||
        cor == COR_ALERTA || cor == COR_REDE || cor == COR_RASTRO_1 ||
        cor == COR_RASTRO_2) {
        attr |= A_BOLD;
    }

    return attr;
}

/*
 * Funcao auxiliar interna: inicializa a paleta de cores laser sobre fundo preto.
 */
static void inicializar_cores(void) {
    if (has_colors()) {
        start_color();
        init_pair(COR_BORDA, COLOR_GREEN, COLOR_BLACK);
        init_pair(COR_PLACAR, COLOR_CYAN, COLOR_BLACK);
        init_pair(COR_RAQUETE_1, COLOR_BLUE, COLOR_BLACK);
        init_pair(COR_RAQUETE_2, COLOR_RED, COLOR_BLACK);
        init_pair(COR_BOLA, COLOR_WHITE, COLOR_BLACK);
        init_pair(COR_TITULO, COLOR_CYAN, COLOR_BLACK);
        init_pair(COR_DESTAQUE, COLOR_BLACK, COLOR_CYAN);
        init_pair(COR_ALERTA, COLOR_RED, COLOR_BLACK);
        init_pair(COR_REDE, COLOR_WHITE, COLOR_BLACK);
        init_pair(COR_RASTRO_1, COLOR_CYAN, COLOR_BLACK);
        init_pair(COR_RASTRO_2, COLOR_BLUE, COLOR_BLACK);
        init_pair(COR_FLASH_BORDA, COLOR_GREEN, COLOR_BLACK);
        init_pair(COR_FLASH_RAQUETE_1, COLOR_BLUE, COLOR_BLACK);
        init_pair(COR_FLASH_RAQUETE_2, COLOR_RED, COLOR_BLACK);
        g_cores_ativas = 1;
    } else {
        g_cores_ativas = 0;
    }
}

void tela_inicializar(Tela *tela, int atraso_ms) {
    if (tela == NULL) {
        return;
    }

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    inicializar_cores();
    tela_configurar_bloqueio(atraso_ms);

    tela->linhas = TELA_LINHAS;
    tela->colunas = TELA_COLUNAS;
    tela_limpar_matriz(tela);
    clear();
    refresh();
}

void tela_encerrar(void) {
    nocbreak();
    echo();
    curs_set(1);
    endwin();
}

void tela_configurar_bloqueio(int atraso_ms) {
    if (atraso_ms == 0) {
        nodelay(stdscr, TRUE);
    } else if (atraso_ms > 0) {
        nodelay(stdscr, FALSE);
        timeout(atraso_ms);
    } else {
        nodelay(stdscr, FALSE);
        timeout(-1);
    }
}

int tela_capturar_tecla(void) {
    int ch;

    ch = getch();
    if (ch == ERR) {
        return TECLA_NENHUMA;
    }

    if (ch == '\r' || ch == '\n' || ch == KEY_ENTER) {
        return TECLA_ENTER;
    }

    return ch;
}

void tela_aguardar_ms(int ms) {
    if (ms > 0) {
        napms(ms);
    }
}

void tela_limpar_matriz(Tela *tela) {
    int l;
    int c;

    if (tela == NULL) {
        return;
    }

    for (l = 0; l < tela->linhas; l++) {
        for (c = 0; c < tela->colunas; c++) {
            tela->matriz[l][c] = ' ';
            tela->cores[l][c] = COR_PADRAO;
        }
    }
}

void tela_definir_caractere(Tela *tela, int linha, int coluna, char ch, int cor) {
    if (tela == NULL) {
        return;
    }

    if (linha < 0 || linha >= tela->linhas || coluna < 0 || coluna >= tela->colunas) {
        return;
    }

    tela->matriz[linha][coluna] = ch;
    tela->cores[linha][coluna] = cor;
}

void tela_escrever_texto(Tela *tela, int linha, int coluna, const char *texto, int cor) {
    int i;
    int col_atual;

    if (tela == NULL || texto == NULL) {
        return;
    }

    if (linha < 0 || linha >= tela->linhas) {
        return;
    }

    i = 0;
    col_atual = coluna;
    while (texto[i] != '\0') {
        if (col_atual >= 0 && col_atual < tela->colunas) {
            tela->matriz[linha][col_atual] = texto[i];
            tela->cores[linha][col_atual] = cor;
        }
        i++;
        col_atual++;
    }
}

void tela_escrever_centralizado(Tela *tela, int linha, const char *texto, int cor) {
    int tamanho;
    int col_ini;

    if (tela == NULL || texto == NULL) {
        return;
    }

    tamanho = (int)strlen(texto);
    col_ini = (tela->colunas - tamanho) / 2;
    if (col_ini < 0) {
        col_ini = 0;
    }

    tela_escrever_texto(tela, linha, col_ini, texto, cor);
}

void tela_desenhar_retangulo(Tela *tela,
                             int lin_ini,
                             int col_ini,
                             int lin_fim,
                             int col_fim,
                             char borda_h,
                             char borda_v,
                             char canto,
                             int cor) {
    int l;
    int c;

    if (tela == NULL) {
        return;
    }

    for (c = col_ini; c <= col_fim; c++) {
        tela_definir_caractere(tela, lin_ini, c, borda_h, cor);
        tela_definir_caractere(tela, lin_fim, c, borda_h, cor);
    }

    for (l = lin_ini + 1; l < lin_fim; l++) {
        tela_definir_caractere(tela, l, col_ini, borda_v, cor);
        tela_definir_caractere(tela, l, col_fim, borda_v, cor);
    }

    tela_definir_caractere(tela, lin_ini, col_ini, canto, cor);
    tela_definir_caractere(tela, lin_ini, col_fim, canto, cor);
    tela_definir_caractere(tela, lin_fim, col_ini, canto, cor);
    tela_definir_caractere(tela, lin_fim, col_fim, canto, cor);
}

void tela_desenhar_feixe_horizontal(Tela *tela,
                                    int linha,
                                    int col_ini,
                                    int col_fim,
                                    char simbolo,
                                    int cor) {
    int c;

    if (tela == NULL) {
        return;
    }

    for (c = col_ini; c <= col_fim; c++) {
        tela_definir_caractere(tela, linha, c, simbolo, cor);
    }
}

void tela_desenhar_feixe_vertical(Tela *tela,
                                  int lin_ini,
                                  int lin_fim,
                                  int coluna,
                                  char simbolo,
                                  int cor) {
    int l;

    if (tela == NULL) {
        return;
    }

    for (l = lin_ini; l <= lin_fim; l++) {
        tela_definir_caractere(tela, l, coluna, simbolo, cor);
    }
}

void tela_desenhar_linha_vertical_pontilhada(Tela *tela,
                                             int lin_ini,
                                             int lin_fim,
                                             int coluna,
                                             char simbolo,
                                             int cor) {
    int l;

    if (tela == NULL) {
        return;
    }

    for (l = lin_ini; l <= lin_fim; l++) {
        if ((l - lin_ini) % 2 == 0) {
            tela_definir_caractere(tela, l, coluna, simbolo, cor);
        }
    }
}

void tela_renderizar(const Tela *tela) {
    int l;
    int c;
    int max_y;
    int max_x;
    int cor_atual;
    chtype attr;

    if (tela == NULL) {
        return;
    }

    getmaxyx(stdscr, max_y, max_x);
    erase();

    /* Desenha apenas dentro das dimensoes visiveis do terminal */
    for (l = 0; l < tela->linhas && l < max_y; l++) {
        for (c = 0; c < tela->colunas && c < max_x; c++) {
            cor_atual = tela->cores[l][c];
            attr = obter_atributo_cor(cor_atual);
            attron(attr);
            mvaddch(l, c, (chtype)(unsigned char)tela->matriz[l][c]);
            attroff(attr);
        }
    }

    refresh();
}

void tela_inicializar_raquete(Raquete *raquete,
                              int x,
                              int y,
                              int altura,
                              int cor,
                              char simbolo) {
    if (raquete == NULL) {
        return;
    }

    raquete->x = x;
    raquete->y = y;
    raquete->altura = (altura > 0) ? altura : 1;
    raquete->cor = cor;
    raquete->simbolo = simbolo;
}

void tela_mover_raquete(Raquete *raquete, int delta_y, int lin_min, int lin_max) {
    int novo_y;
    int y_maximo;

    if (raquete == NULL) {
        return;
    }

    y_maximo = lin_max - raquete->altura + 1;
    if (y_maximo < lin_min) {
        y_maximo = lin_min;
    }

    novo_y = raquete->y + delta_y;
    if (novo_y < lin_min) {
        novo_y = lin_min;
    } else if (novo_y > y_maximo) {
        novo_y = y_maximo;
    }

    raquete->y = novo_y;
}

void tela_desenhar_raquete_efeito(Tela *tela, const Raquete *raquete, int cor_efeito) {
    int i;

    if (tela == NULL || raquete == NULL) {
        return;
    }

    for (i = 0; i < raquete->altura; i++) {
        tela_definir_caractere(tela,
                               raquete->y + i,
                               raquete->x,
                               raquete->simbolo,
                               cor_efeito);
    }
}

void tela_desenhar_raquete(Tela *tela, const Raquete *raquete) {
    if (raquete == NULL) {
        return;
    }

    tela_desenhar_raquete_efeito(tela, raquete, raquete->cor);
}

void tela_desenhar_placar(Tela *tela,
                          int pontos_j1,
                          int pontos_j2,
                          const char *nome_j1,
                          const char *nome_j2,
                          int velocidade_pct,
                          int rally,
                          int meta_pontos) {
    char linha_placar[TELA_COLUNAS + 1];
    char linha_info[TELA_COLUNAS + 1];
    const char *n1;
    const char *n2;

    if (tela == NULL) {
        return;
    }

    n1 = (nome_j1 != NULL) ? nome_j1 : "JOGADOR 1";
    n2 = (nome_j2 != NULL) ? nome_j2 : "JOGADOR 2";

    sprintf(linha_placar, "%-12s [%02d]   x   [%02d] %12s", n1, pontos_j1, pontos_j2, n2);
    sprintf(linha_info,
            "PONG LASER  |  META: %d PTS  |  VELOCIDADE: %3d%%  |  RALLY: %02d",
            meta_pontos,
            velocidade_pct,
            rally);

    tela_escrever_centralizado(tela, 0, linha_placar, COR_PLACAR);
    tela_escrever_centralizado(tela, 1, linha_info, COR_TITULO);
}

int tela_exibir_menu(Tela *tela,
                     const char *titulo,
                     const char *subtitulo,
                     const char *opcoes[],
                     int num_opcoes) {
    int selecionado;
    int tecla;
    int i;
    int lin_ini;
    int lin_fim;
    int col_ini;
    int col_fim;
    int cor_item;
    char buffer[TELA_COLUNAS + 1];

    if (tela == NULL || opcoes == NULL || num_opcoes <= 0) {
        return -1;
    }

    selecionado = 0;
    lin_ini = 3;
    lin_fim = lin_ini + num_opcoes + 7;
    if (lin_fim >= tela->linhas - 2) {
        lin_fim = tela->linhas - 2;
    }
    col_ini = 10;
    col_fim = tela->colunas - 11;

    /* Usa timeout curto no menu para responder rapido sem consumir CPU */
    tela_configurar_bloqueio(50);

    while (1) {
        tela_limpar_matriz(tela);

        /* Moldura externa decorativa do terminal */
        tela_desenhar_retangulo(tela, 0, 0, tela->linhas - 1, tela->colunas - 1, '=', '|', '+', COR_BORDA);
        tela_escrever_centralizado(tela, 1, "PROJETO PONG LASER - BIBTELA TUI (ANSI C)", COR_TITULO);

        /* Caixa do menu */
        tela_desenhar_retangulo(tela, lin_ini, col_ini, lin_fim, col_fim, '-', '|', '+', COR_BORDA);

        if (titulo != NULL) {
            tela_escrever_centralizado(tela, lin_ini + 2, titulo, COR_PLACAR);
        }
        if (subtitulo != NULL) {
            tela_escrever_centralizado(tela, lin_ini + 3, subtitulo, COR_PADRAO);
        }

        for (i = 0; i < num_opcoes; i++) {
            if (i == selecionado) {
                sprintf(buffer, " >> %s << ", opcoes[i]);
                cor_item = COR_DESTAQUE;
            } else {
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
        if (tecla == TECLA_CIMA || tecla == 'w' || tecla == 'W') {
            selecionado = (selecionado - 1 + num_opcoes) % num_opcoes;
        } else if (tecla == TECLA_BAIXO || tecla == 's' || tecla == 'S') {
            selecionado = (selecionado + 1) % num_opcoes;
        } else if (tecla == TECLA_ENTER || tecla == TECLA_ESPACO) {
            return selecionado;
        } else if (tecla == TECLA_ESC || tecla == 'q' || tecla == 'Q') {
            return -1;
        }
    }
}