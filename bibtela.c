/*
 * bibtela.c - Implementacao da Engine Grafica 2D Neon em Win32 GDI (ANSI C)
 */

#include "bibtela.h"
#include <stdio.h>

static HWND g_hwnd = NULL;
static HDC g_hdc_mem = NULL;
static HBITMAP g_hbm_mem = NULL;
static HBITMAP g_hbm_antigo = NULL;
static int g_tela_cheia = 0;
static RECT g_rect_janela_salvo;
static DWORD g_estilo_salvo = 0;
static int g_mouse_clicou = 0;

static void calcular_viewport(int *off_x, int *off_y, int *dest_w, int *dest_h) {
    RECT rc;
    double sx;
    double sy;
    double esc;

    if (g_hwnd == NULL || !GetClientRect(g_hwnd, &rc)) {
        *off_x = 0;
        *off_y = 0;
        *dest_w = JANELA_LARGURA;
        *dest_h = JANELA_ALTURA;
        return;
    }

    if (rc.right <= 0 || rc.bottom <= 0) {
        *off_x = 0;
        *off_y = 0;
        *dest_w = JANELA_LARGURA;
        *dest_h = JANELA_ALTURA;
        return;
    }

    sx = (double)rc.right / (double)JANELA_LARGURA;
    sy = (double)rc.bottom / (double)JANELA_ALTURA;
    esc = (sx < sy) ? sx : sy;

    *dest_w = (int)((double)JANELA_LARGURA * esc + 0.5);
    *dest_h = (int)((double)JANELA_ALTURA * esc + 0.5);
    *off_x = (rc.right - *dest_w) / 2;
    *off_y = (rc.bottom - *dest_h) / 2;
}

void tela_alternar_tela_cheia(void) {
    int larg_tela;
    int alt_tela;

    if (g_hwnd == NULL) {
        return;
    }

    if (!g_tela_cheia) {
        g_estilo_salvo = (DWORD)GetWindowLong(g_hwnd, GWL_STYLE);
        GetWindowRect(g_hwnd, &g_rect_janela_salvo);

        larg_tela = GetSystemMetrics(SM_CXSCREEN);
        alt_tela = GetSystemMetrics(SM_CYSCREEN);

        SetWindowLong(g_hwnd, GWL_STYLE, (LONG)(g_estilo_salvo & ~WS_OVERLAPPEDWINDOW));
        SetWindowPos(g_hwnd,
                     HWND_TOP,
                     0,
                     0,
                     larg_tela,
                     alt_tela,
                     SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_tela_cheia = 1;
    } else {
        SetWindowLong(g_hwnd, GWL_STYLE, (LONG)g_estilo_salvo);
        SetWindowPos(g_hwnd,
                     NULL,
                     g_rect_janela_salvo.left,
                     g_rect_janela_salvo.top,
                     g_rect_janela_salvo.right - g_rect_janela_salvo.left,
                     g_rect_janela_salvo.bottom - g_rect_janela_salvo.top,
                     SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_tela_cheia = 0;
    }
}

int tela_esta_tela_cheia(void) {
    return g_tela_cheia;
}

static LRESULT CALLBACK janela_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (msg == WM_LBUTTONDOWN) {
        g_mouse_clicou = 1;
        return 0;
    }
    if (msg == WM_KEYDOWN && wparam == VK_F11) {
        tela_alternar_tela_cheia();
        return 0;
    }
    return DefWindowProc(hwnd, msg, wparam, lparam);
}

int tela_inicializar(Tela *tela, const char *titulo) {
    WNDCLASSA wc;
    RECT rc;
    HDC hdc_tela;
    int larg_janela;
    int alt_janela;
    int pos_x;
    int pos_y;

    ZeroMemory(&wc, sizeof(wc));
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = janela_proc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = "PongNeonWindowClass";

    RegisterClassA(&wc);

    rc.left = 0;
    rc.top = 0;
    rc.right = JANELA_LARGURA;
    rc.bottom = JANELA_ALTURA;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

    larg_janela = rc.right - rc.left;
    alt_janela = rc.bottom - rc.top;
    pos_x = (GetSystemMetrics(SM_CXSCREEN) - larg_janela) / 2;
    pos_y = (GetSystemMetrics(SM_CYSCREEN) - alt_janela) / 2;
    if (pos_x < 0) {
        pos_x = 0;
    }
    if (pos_y < 0) {
        pos_y = 0;
    }

    g_hwnd = CreateWindowA("PongNeonWindowClass",
                           titulo,
                           WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                           pos_x,
                           pos_y,
                           larg_janela,
                           alt_janela,
                           NULL,
                           NULL,
                           GetModuleHandle(NULL),
                           NULL);
    if (g_hwnd == NULL) {
        tela->aberta = 0;
        tela->hwnd = NULL;
        return 0;
    }

    hdc_tela = GetDC(g_hwnd);
    g_hdc_mem = CreateCompatibleDC(hdc_tela);
    g_hbm_mem = CreateCompatibleBitmap(hdc_tela, JANELA_LARGURA, JANELA_ALTURA);
    g_hbm_antigo = (HBITMAP)SelectObject(g_hdc_mem, g_hbm_mem);
    ReleaseDC(g_hwnd, hdc_tela);

    SetBkMode(g_hdc_mem, TRANSPARENT);
    g_tela_cheia = 0;
    g_mouse_clicou = 0;

    tela->aberta = 1;
    tela->hwnd = g_hwnd;
    return 1;
}

void tela_encerrar(void) {
    if (g_hdc_mem != NULL) {
        if (g_hbm_antigo != NULL) {
            SelectObject(g_hdc_mem, g_hbm_antigo);
            g_hbm_antigo = NULL;
        }
        if (g_hbm_mem != NULL) {
            DeleteObject(g_hbm_mem);
            g_hbm_mem = NULL;
        }
        DeleteDC(g_hdc_mem);
        g_hdc_mem = NULL;
    }
    if (g_hwnd != NULL) {
        DestroyWindow(g_hwnd);
        g_hwnd = NULL;
    }
}

int tela_processar_eventos(Tela *tela) {
    MSG msg;

    g_mouse_clicou = 0;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            tela->aberta = 0;
            return 0;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (g_hwnd == NULL || !IsWindow(g_hwnd)) {
        tela->aberta = 0;
        return 0;
    }

    return tela->aberta;
}

void tela_limpar(CorRGB cor) {
    RECT rc;
    HBRUSH pincel;

    if (g_hdc_mem == NULL) {
        return;
    }

    rc.left = 0;
    rc.top = 0;
    rc.right = JANELA_LARGURA;
    rc.bottom = JANELA_ALTURA;
    pincel = CreateSolidBrush(cor);
    FillRect(g_hdc_mem, &rc, pincel);
    DeleteObject(pincel);
}

void tela_renderizar(void) {
    HDC hdc_janela;
    RECT rc_cliente;
    HBRUSH pincel_preto;
    RECT r_esq;
    RECT r_dir;
    RECT r_top;
    RECT r_bot;
    int off_x;
    int off_y;
    int dest_w;
    int dest_h;

    if (g_hwnd == NULL || g_hdc_mem == NULL) {
        return;
    }

    hdc_janela = GetDC(g_hwnd);
    GetClientRect(g_hwnd, &rc_cliente);
    calcular_viewport(&off_x, &off_y, &dest_w, &dest_h);

    if (off_x == 0 && off_y == 0 && dest_w == JANELA_LARGURA && dest_h == JANELA_ALTURA) {
        BitBlt(hdc_janela, 0, 0, JANELA_LARGURA, JANELA_ALTURA, g_hdc_mem, 0, 0, SRCCOPY);
    } else {
        pincel_preto = (HBRUSH)GetStockObject(BLACK_BRUSH);
        if (off_x > 0) {
            r_esq.left = 0;
            r_esq.top = 0;
            r_esq.right = off_x;
            r_esq.bottom = rc_cliente.bottom;

            r_dir.left = off_x + dest_w;
            r_dir.top = 0;
            r_dir.right = rc_cliente.right;
            r_dir.bottom = rc_cliente.bottom;

            FillRect(hdc_janela, &r_esq, pincel_preto);
            FillRect(hdc_janela, &r_dir, pincel_preto);
        }
        if (off_y > 0) {
            r_top.left = 0;
            r_top.top = 0;
            r_top.right = rc_cliente.right;
            r_top.bottom = off_y;

            r_bot.left = 0;
            r_bot.top = off_y + dest_h;
            r_bot.right = rc_cliente.right;
            r_bot.bottom = rc_cliente.bottom;

            FillRect(hdc_janela, &r_top, pincel_preto);
            FillRect(hdc_janela, &r_bot, pincel_preto);
        }
        SetStretchBltMode(hdc_janela, COLORONCOLOR);
        StretchBlt(hdc_janela,
                   off_x,
                   off_y,
                   dest_w,
                   dest_h,
                   g_hdc_mem,
                   0,
                   0,
                   JANELA_LARGURA,
                   JANELA_ALTURA,
                   SRCCOPY);
    }

    ReleaseDC(g_hwnd, hdc_janela);
}

void tela_aguardar_ms(int ms) {
    if (ms > 0) {
        Sleep((DWORD)ms);
    }
}

unsigned long tela_tempo_ms(void) {
    return (unsigned long)GetTickCount();
}

int tela_tecla_pressionada(int vk) {
    if (g_hwnd == NULL || GetForegroundWindow() != g_hwnd) {
        return 0;
    }
    return (GetAsyncKeyState(vk) & 0x8000) ? 1 : 0;
}

int tela_mouse_x(void) {
    POINT pt;
    int off_x;
    int off_y;
    int dest_w;
    int dest_h;
    int vx;

    if (g_hwnd == NULL) {
        return -1;
    }

    GetCursorPos(&pt);
    ScreenToClient(g_hwnd, &pt);
    calcular_viewport(&off_x, &off_y, &dest_w, &dest_h);

    if (dest_w <= 0) {
        return -1;
    }

    vx = (int)(((double)(pt.x - off_x) / (double)dest_w) * (double)JANELA_LARGURA);
    return vx;
}

int tela_mouse_y(void) {
    POINT pt;
    int off_x;
    int off_y;
    int dest_w;
    int dest_h;
    int vy;

    if (g_hwnd == NULL) {
        return -1;
    }

    GetCursorPos(&pt);
    ScreenToClient(g_hwnd, &pt);
    calcular_viewport(&off_x, &off_y, &dest_w, &dest_h);

    if (dest_h <= 0) {
        return -1;
    }

    vy = (int)(((double)(pt.y - off_y) / (double)dest_h) * (double)JANELA_ALTURA);
    return vy;
}

int tela_mouse_pressionado(void) {
    if (g_hwnd == NULL || GetForegroundWindow() != g_hwnd) {
        return 0;
    }
    return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) ? 1 : 0;
}

int tela_mouse_clicou(void) {
    int c;
    if (g_hwnd == NULL || GetForegroundWindow() != g_hwnd) {
        g_mouse_clicou = 0;
        return 0;
    }
    c = g_mouse_clicou;
    g_mouse_clicou = 0;
    return c;
}

void tela_desenhar_retangulo_px(int x, int y, int largura, int altura, CorRGB cor) {
    RECT rc;
    HBRUSH pincel;

    if (g_hdc_mem == NULL) {
        return;
    }

    rc.left = x;
    rc.top = y;
    rc.right = x + largura;
    rc.bottom = y + altura;
    pincel = CreateSolidBrush(cor);
    FillRect(g_hdc_mem, &rc, pincel);
    DeleteObject(pincel);
}

void tela_desenhar_bloco_brilho(int x,
                                int y,
                                int largura,
                                int altura,
                                CorRGB cor_nucleo,
                                CorRGB cor_brilho,
                                int raio_brilho) {
    if (raio_brilho > 0) {
        tela_desenhar_retangulo_px(x - raio_brilho,
                                   y - raio_brilho,
                                   largura + (raio_brilho * 2),
                                   altura + (raio_brilho * 2),
                                   cor_brilho);
    }
    tela_desenhar_retangulo_px(x, y, largura, altura, cor_nucleo);
}

void tela_desenhar_linha_tracejada_v(int x,
                                     int y_ini,
                                     int y_fim,
                                     int largura,
                                     int tam_traco,
                                     int espaco,
                                     CorRGB cor) {
    int y;
    int h;

    for (y = y_ini; y < y_fim; y += (tam_traco + espaco)) {
        h = tam_traco;
        if (y + h > y_fim) {
            h = y_fim - y;
        }
        tela_desenhar_retangulo_px(x - (largura / 2), y, largura, h, cor);
    }
}

void tela_desenhar_texto_px(int x,
                            int y,
                            int largura,
                            int altura,
                            const char *texto,
                            int tamanho_fonte,
                            int peso,
                            CorRGB cor,
                            int alinhamento) {
    HFONT fonte;
    HFONT fonte_antiga;
    RECT rc;
    UINT flags;

    if (g_hdc_mem == NULL || texto == NULL) {
        return;
    }

    fonte = CreateFontA(-tamanho_fonte,
                        0,
                        0,
                        0,
                        peso,
                        FALSE,
                        FALSE,
                        FALSE,
                        ANSI_CHARSET,
                        OUT_DEFAULT_PRECIS,
                        CLIP_DEFAULT_PRECIS,
                        CLEARTYPE_QUALITY,
                        DEFAULT_PITCH | FF_SWISS,
                        "Consolas");
    fonte_antiga = (HFONT)SelectObject(g_hdc_mem, fonte);
    SetTextColor(g_hdc_mem, cor);

    rc.left = x;
    rc.top = y;
    rc.right = x + largura;
    rc.bottom = y + altura;

    flags = DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX;
    if (alinhamento < 0) {
        flags |= DT_LEFT;
    } else if (alinhamento > 0) {
        flags |= DT_RIGHT;
    } else {
        flags |= DT_CENTER;
    }

    DrawTextA(g_hdc_mem, texto, -1, &rc, flags);

    SelectObject(g_hdc_mem, fonte_antiga);
    DeleteObject(fonte);
}

void tela_desenhar_placar_gigante(int pontos_j1, int pontos_j2) {
    char buf1[16];
    char buf2[16];

    sprintf(buf1, "%d", pontos_j1);
    sprintf(buf2, "%d", pontos_j2);

    tela_desenhar_texto_px((JANELA_LARGURA / 2) - 180,
                           18,
                           130,
                           72,
                           buf1,
                           66,
                           FW_BOLD,
                           CRIAR_COR(245, 245, 240),
                           0);
    tela_desenhar_texto_px((JANELA_LARGURA / 2) + 50,
                           18,
                           130,
                           72,
                           buf2,
                           66,
                           FW_BOLD,
                           CRIAR_COR(245, 245, 240),
                           0);
}

void tela_inicializar_raquete(Raquete *raquete,
                              double x,
                              double y,
                              double largura,
                              double altura,
                              CorRGB cor_nucleo,
                              CorRGB cor_brilho) {
    raquete->x = x;
    raquete->y = y;
    raquete->largura = largura;
    raquete->altura = altura;
    raquete->cor_nucleo = cor_nucleo;
    raquete->cor_brilho = cor_brilho;
}

void tela_mover_raquete(Raquete *raquete, double dy, double limite_sup, double limite_inf) {
    raquete->y += dy;
    if (raquete->y < limite_sup) {
        raquete->y = limite_sup;
    } else if (raquete->y + raquete->altura > limite_inf) {
        raquete->y = limite_inf - raquete->altura;
    }
}

void tela_desenhar_raquete(const Raquete *raquete) {
    tela_desenhar_bloco_brilho((int)(raquete->x + 0.5),
                               (int)(raquete->y + 0.5),
                               (int)(raquete->largura + 0.5),
                               (int)(raquete->altura + 0.5),
                               raquete->cor_nucleo,
                               raquete->cor_brilho,
                               3);
}