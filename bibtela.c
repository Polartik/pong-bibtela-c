/*
 * bibtela.c - Implementacao do Motor Grafico 2D Win32 GDI
 *
 * Disciplina: Programacao Estruturada
 * Equipe: Samuel Moreira Alencar, Luidi (Patomer27), Savio (saviogmzzz)
 * Padrao: ANSI C (C89/C90)
 */

#include "bibtela.h"
#include <stdio.h>

static HWND g_hwnd = NULL;
static HDC g_hdc_janela = NULL;
static HDC g_hdc_buffer = NULL;
static HBITMAP g_bmp_buffer = NULL;
static HBITMAP g_bmp_antigo = NULL;
static int g_janela_ativa = 0;
static unsigned char g_tecla_pressionada[256];
static unsigned char g_estado_anterior_tecla[256];

/*
 * Procedimento de janela do Windows: trata teclado, fechamento e repintura.
 */
static LRESULT CALLBACK janela_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    PAINTSTRUCT ps;
    HDC hdc;

    (void)lParam;

    if (msg == WM_KEYDOWN) {
        if (wParam < 256) {
            g_tecla_pressionada[(unsigned int)wParam] = 1;
        }
        return 0;
    }

    if (msg == WM_KEYUP) {
        if (wParam < 256) {
            g_tecla_pressionada[(unsigned int)wParam] = 0;
        }
        return 0;
    }

    if (msg == WM_KILLFOCUS) {
        ZeroMemory(g_tecla_pressionada, sizeof(g_tecla_pressionada));
        return 0;
    }

    if (msg == WM_CLOSE || msg == WM_DESTROY) {
        g_janela_ativa = 0;
        PostQuitMessage(0);
        return 0;
    }

    if (msg == WM_PAINT) {
        hdc = BeginPaint(hwnd, &ps);
        if (g_hdc_buffer != NULL) {
            BitBlt(hdc, 0, 0, JANELA_LARGURA, JANELA_ALTURA, g_hdc_buffer, 0, 0, SRCCOPY);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int tela_inicializar(Tela *tela, const char *titulo) {
    WNDCLASSA wc;
    RECT retangulo;
    DWORD estilo;
    HINSTANCE hinst;
    int i;
    int larg_janela;
    int alt_janela;
    int pos_x;
    int pos_y;

    if (tela == NULL) {
        return 0;
    }

    hinst = GetModuleHandleA(NULL);
    ZeroMemory(&wc, sizeof(wc));
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = janela_proc;
    wc.hInstance = hinst;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = "PongNeonBibTelaClass";

    RegisterClassA(&wc);

    estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    retangulo.left = 0;
    retangulo.top = 0;
    retangulo.right = JANELA_LARGURA;
    retangulo.bottom = JANELA_ALTURA;
    AdjustWindowRect(&retangulo, estilo, FALSE);

    larg_janela = retangulo.right - retangulo.left;
    alt_janela = retangulo.bottom - retangulo.top;
    pos_x = (GetSystemMetrics(SM_CXSCREEN) - larg_janela) / 2;
    pos_y = (GetSystemMetrics(SM_CYSCREEN) - alt_janela) / 2;

    g_hwnd = CreateWindowExA(0,
                             "PongNeonBibTelaClass",
                             (titulo != NULL) ? titulo : "PONG NEON",
                             estilo,
                             pos_x,
                             pos_y,
                             larg_janela,
                             alt_janela,
                             NULL,
                             NULL,
                             hinst,
                             NULL);

    if (g_hwnd == NULL) {
        return 0;
    }

    g_hdc_janela = GetDC(g_hwnd);
    g_hdc_buffer = CreateCompatibleDC(g_hdc_janela);
    g_bmp_buffer = CreateCompatibleBitmap(g_hdc_janela, JANELA_LARGURA, JANELA_ALTURA);
    g_bmp_antigo = (HBITMAP)SelectObject(g_hdc_buffer, g_bmp_buffer);

    for (i = 0; i < 256; i++) {
        g_tecla_pressionada[i] = 0;
        g_estado_anterior_tecla[i] = 0;
    }

    g_janela_ativa = 1;
    tela->largura = JANELA_LARGURA;
    tela->altura = JANELA_ALTURA;
    tela->aberta = 1;

    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
    SetForegroundWindow(g_hwnd);

    return 1;
}

void tela_encerrar(void) {
    if (g_hdc_buffer != NULL) {
        if (g_bmp_antigo != NULL) {
            SelectObject(g_hdc_buffer, g_bmp_antigo);
        }
        if (g_bmp_buffer != NULL) {
            DeleteObject(g_bmp_buffer);
        }
        DeleteDC(g_hdc_buffer);
        g_hdc_buffer = NULL;
    }

    if (g_hwnd != NULL && g_hdc_janela != NULL) {
        ReleaseDC(g_hwnd, g_hdc_janela);
        g_hdc_janela = NULL;
    }

    if (g_hwnd != NULL) {
        DestroyWindow(g_hwnd);
        g_hwnd = NULL;
    }
}

int tela_processar_eventos(Tela *tela) {
    MSG msg;

    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            g_janela_ativa = 0;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    if (tela != NULL) {
        tela->aberta = g_janela_ativa;
    }

    return g_janela_ativa;
}

void tela_aguardar_ms(int ms) {
    if (ms > 0) {
        Sleep((DWORD)ms);
    }
}

unsigned long tela_tempo_ms(void) {
    return (unsigned long)GetTickCount();
}

int tela_tecla_pressionada(int vk_codigo) {
    if (!g_janela_ativa || g_hwnd == NULL) {
        return 0;
    }
    if (vk_codigo < 0 || vk_codigo >= 256) {
        return 0;
    }
    return g_tecla_pressionada[vk_codigo] ? 1 : 0;
}

int tela_capturar_tecla(void) {
    int candidatos[11];
    int i;
    int vk;
    int atual;

    candidatos[0] = VK_UP;
    candidatos[1] = VK_DOWN;
    candidatos[2] = 'W';
    candidatos[3] = 'S';
    candidatos[4] = VK_RETURN;
    candidatos[5] = VK_SPACE;
    candidatos[6] = VK_ESCAPE;
    candidatos[7] = 'P';
    candidatos[8] = 'R';
    candidatos[9] = 'Q';
    candidatos[10] = 'I';

    for (i = 0; i < 11; i++) {
        vk = candidatos[i];
        atual = tela_tecla_pressionada(vk);
        if (atual && !g_estado_anterior_tecla[vk]) {
            g_estado_anterior_tecla[vk] = 1;
            return vk;
        }
        g_estado_anterior_tecla[vk] = (unsigned char)atual;
    }

    return TECLA_NENHUMA;
}

void tela_limpar(CorRGB cor_fundo) {
    RECT r;
    HBRUSH pincel;

    if (g_hdc_buffer == NULL) {
        return;
    }

    r.left = 0;
    r.top = 0;
    r.right = JANELA_LARGURA;
    r.bottom = JANELA_ALTURA;

    pincel = CreateSolidBrush((COLORREF)cor_fundo);
    FillRect(g_hdc_buffer, &r, pincel);
    DeleteObject(pincel);
}

void tela_desenhar_retangulo_px(int x, int y, int largura, int altura, CorRGB cor) {
    RECT r;
    HBRUSH pincel;

    if (g_hdc_buffer == NULL || largura <= 0 || altura <= 0) {
        return;
    }

    r.left = x;
    r.top = y;
    r.right = x + largura;
    r.bottom = y + altura;

    pincel = CreateSolidBrush((COLORREF)cor);
    FillRect(g_hdc_buffer, &r, pincel);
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
                                     int traco,
                                     int espaco,
                                     CorRGB cor) {
    int y;

    y = y_ini;
    while (y < y_fim) {
        tela_desenhar_retangulo_px(x - (largura / 2), y, largura, traco, cor);
        y += (traco + espaco);
    }
}

void tela_desenhar_texto_px(int x,
                            int y,
                            int largura,
                            int altura,
                            const char *texto,
                            int tamanho_fonte,
                            int peso_fonte,
                            CorRGB cor,
                            int alinhamento) {
    HFONT fonte;
    HFONT fonte_antiga;
    RECT r;
    UINT formato;

    if (g_hdc_buffer == NULL || texto == NULL) {
        return;
    }

    fonte = CreateFontA(tamanho_fonte,
                        0,
                        0,
                        0,
                        peso_fonte,
                        FALSE,
                        FALSE,
                        FALSE,
                        DEFAULT_CHARSET,
                        OUT_DEFAULT_PRECIS,
                        CLIP_DEFAULT_PRECIS,
                        CLEARTYPE_QUALITY,
                        DEFAULT_PITCH | FF_SWISS,
                        "Segoe UI");

    fonte_antiga = (HFONT)SelectObject(g_hdc_buffer, fonte);
    SetBkMode(g_hdc_buffer, TRANSPARENT);
    SetTextColor(g_hdc_buffer, (COLORREF)cor);

    r.left = x;
    r.top = y;
    r.right = x + largura;
    r.bottom = y + altura;

    formato = DT_SINGLELINE | DT_VCENTER;
    if (alinhamento == 0) {
        formato |= DT_CENTER;
    } else if (alinhamento > 0) {
        formato |= DT_RIGHT;
    } else {
        formato |= DT_LEFT;
    }

    DrawTextA(g_hdc_buffer, texto, -1, &r, formato);

    SelectObject(g_hdc_buffer, fonte_antiga);
    DeleteObject(fonte);
}

void tela_renderizar(void) {
    if (g_hdc_janela != NULL && g_hdc_buffer != NULL) {
        BitBlt(g_hdc_janela, 0, 0, JANELA_LARGURA, JANELA_ALTURA, g_hdc_buffer, 0, 0, SRCCOPY);
    }
}

void tela_inicializar_raquete(Raquete *raquete,
                              double x,
                              double y,
                              double largura,
                              double altura,
                              CorRGB cor_nucleo,
                              CorRGB cor_brilho) {
    if (raquete == NULL) {
        return;
    }

    raquete->x = x;
    raquete->y = y;
    raquete->largura = largura;
    raquete->altura = altura;
    raquete->cor_nucleo = cor_nucleo;
    raquete->cor_brilho = cor_brilho;
}

void tela_mover_raquete(Raquete *raquete, double delta_y, double y_min, double y_max) {
    double novo_y;

    if (raquete == NULL) {
        return;
    }

    novo_y = raquete->y + delta_y;
    if (novo_y < y_min) {
        novo_y = y_min;
    } else if (novo_y + raquete->altura > y_max) {
        novo_y = y_max - raquete->altura;
    }

    raquete->y = novo_y;
}

void tela_desenhar_raquete(const Raquete *raquete) {
    if (raquete == NULL) {
        return;
    }

    tela_desenhar_bloco_brilho((int)(raquete->x + 0.5),
                               (int)(raquete->y + 0.5),
                               (int)(raquete->largura + 0.5),
                               (int)(raquete->altura + 0.5),
                               raquete->cor_nucleo,
                               raquete->cor_brilho,
                               3);
}

void tela_desenhar_placar_gigante(int pontos_j1, int pontos_j2) {
    char buf_j1[16];
    char buf_j2[16];
    int centro_x;

    centro_x = JANELA_LARGURA / 2;
    sprintf(buf_j1, "%d", pontos_j1);
    sprintf(buf_j2, "%d", pontos_j2);

    tela_desenhar_texto_px(centro_x - 130,
                           24,
                           100,
                           72,
                           buf_j1,
                           68,
                           FW_LIGHT,
                           CRIAR_COR(245, 245, 240),
                           0);

    tela_desenhar_texto_px(centro_x + 30,
                           24,
                           100,
                           72,
                           buf_j2,
                           68,
                           FW_LIGHT,
                           CRIAR_COR(245, 245, 240),
                           0);
}