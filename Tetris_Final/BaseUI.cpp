#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "BaseUI.h"
#include <curses.h>

BaseUI::BaseUI() {
    HWND consola = GetForegroundWindow();
    if (consola != NULL) {
        ShowWindow(consola, SW_MAXIMIZE);
    }

    initscr();
    resize_term(0, 0);
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_BLACK, COLOR_CYAN);    // Peça I
        init_pair(2, COLOR_BLACK, COLOR_YELLOW);  // Peça O
        init_pair(3, COLOR_BLACK, COLOR_MAGENTA); // Peça T
        init_pair(4, COLOR_BLACK, COLOR_GREEN);   // Peça S
        init_pair(5, COLOR_BLACK, COLOR_RED);     // Peça Z
        init_pair(6, COLOR_WHITE, COLOR_BLUE);    // Peça J e destaque
        init_pair(7, COLOR_BLACK, COLOR_WHITE);   // Peça L
        init_pair(8, COLOR_WHITE, COLOR_BLACK);   // Molduras e texto normal
        init_pair(9, COLOR_WHITE, COLOR_BLACK);   // Grelha, Ghost Piece e tijolos
        init_pair(10, COLOR_YELLOW, COLOR_BLACK); // 1º Lugar Highscores
    }
}

BaseUI::~BaseUI() {
    endwin();
}

int BaseUI::lerTecla() const {
    return getch();
}

void BaseUI::verificarResize() const {
    if (is_termresized()) {
        resize_term(0, 0);
    }
}

void BaseUI::desenharFundo() const {
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);

    attron(COLOR_PAIR(9) | A_DIM);
    for (int y = 0; y < maxY; ++y) {
        for (int x = 0; x < maxX; ++x) {
            if (y % 2 == 0) {
                mvaddch(y, x, ACS_HLINE);
            }
            else {
                int offset = ((y / 2) % 2 == 0) ? 0 : 4;
                if ((x + offset) % 8 == 0) {
                    mvaddch(y, x, ACS_VLINE);
                }
                else {
                    mvaddch(y, x, ACS_CKBOARD);
                }
            }
        }
    }
    attroff(COLOR_PAIR(9) | A_DIM);
}

void BaseUI::desenharCaixaSolida(int x, int y, int largura, int altura) const {
    attron(COLOR_PAIR(8));
    for (int row = 0; row < altura; ++row) {
        for (int col = 0; col < largura; ++col) {
            mvaddch(y + row, x + col, ' ');
        }
    }
    for (int col = 0; col < largura; ++col) {
        mvaddch(y, x + col, ACS_BLOCK);
        mvaddch(y + altura - 1, x + col, ACS_BLOCK);
    }
    for (int row = 0; row < altura; ++row) {
        mvaddch(y + row, x, ACS_BLOCK);
        mvaddch(y + row, x + largura - 1, ACS_BLOCK);
    }
    attroff(COLOR_PAIR(8));
}

void BaseUI::desenharLogoTetris(int startX, int startY) const {
    const char* logo[5] = {
        "##### ##### ##### ####  #####  ####",
        "  #   #       #   #   #   #   #    ",
        "  #   ####    #   ####    #    ### ",
        "  #   #       #   #  #    #       #",
        "  #   #####   #   #   # ##### #### "
    };

    int coresLetras[6] = { 5, 2, 4, 1, 3, 6 };

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; logo[r][c] != '\0'; ++c) {
            int indiceLetra = c / 6;
            if (indiceLetra > 5) indiceLetra = 5;

            if (logo[r][c] == '#') {
                attron(COLOR_PAIR(coresLetras[indiceLetra]) | A_REVERSE);
                mvaddch(startY + r, startX + c, ACS_BLOCK);
                attroff(COLOR_PAIR(coresLetras[indiceLetra]) | A_REVERSE);
            }
            else {
                attron(COLOR_PAIR(8));
                mvaddch(startY + r, startX + c, ' ');
                attroff(COLOR_PAIR(8));
            }
        }
    }
}