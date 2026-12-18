#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "GameOverUI.h"
#include <curses.h>

GameOverUI::GameOverUI(BaseUI& ui) : baseUI(ui) {}

void GameOverUI::desenharGameOver(const Score& score, bool pedirIniciais,
    const char letras[3], int letraSelecionada) const {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int larguraCaixa = 50;
    int alturaCaixa = 19;
    int startX = (max_x - larguraCaixa) / 2;
    int startY = (max_y - alturaCaixa) / 2;

    baseUI.desenharCaixaSolida(startX, startY, larguraCaixa, alturaCaixa);

    attron(COLOR_PAIR(8) | A_BOLD);
    int bannerX = startX + 3;
    int bannerY = startY + 2;

    const char* banner[5] = {
        " ###  ###  #   # ####   ###  #   # #### ### ",
        "#    #   # ## ## #     #   # #   # #    #  #",
        "# ## ##### # # # ###   #   # #   # ###  ### ",
        "#  # #   # #   # #     #   #  # #  #    #  #",
        " ### #   # #   # ####   ###    #   #### #  #"
    };

    for (int linha = 0; linha < 5; linha++) {
        for (int col = 0; banner[linha][col] != '\0'; col++) {
            if (banner[linha][col] == '#') {
                mvaddch(bannerY + linha, bannerX + col, ACS_BLOCK);
            }
            else {
                mvaddch(bannerY + linha, bannerX + col, ' ');
            }
        }
    }
    attroff(COLOR_PAIR(8) | A_BOLD);

    scoreUI.desenharResumoGameOver(score, startX + 16, startY + 8);

    if (pedirIniciais && letras != nullptr) {
        attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(startY + 13, startX + 11, "NOVO TOP 5! INSIRA INICIAIS:");
        attroff(COLOR_PAIR(8) | A_BOLD);

        for (int i = 0; i < 3; ++i) {
            if (i == letraSelecionada) {
                attron(COLOR_PAIR(8) | A_BOLD);
            }
            else {
                attron(COLOR_PAIR(9));
            }
            mvprintw(startY + 15, startX + 20 + (i * 4), "[%c]", letras[i]);
            attroff(COLOR_PAIR(1) | A_BOLD);
            attroff(COLOR_PAIR(7));
        }

        attron(COLOR_PAIR(9) | A_DIM);
        mvprintw(startY + 17, startX + 8, "[W/S] Letra  [A/D] Mover  [ENTER] OK");
        attroff(COLOR_PAIR(9) | A_DIM);
    }
    else {
        attron(COLOR_PAIR(8));
        mvprintw(startY + 13, startX + 2, "                                              ");
        mvprintw(startY + 15, startX + 2, "                                              ");
        mvprintw(startY + 17, startX + 2, "                                              ");
        attron(A_BOLD);
        mvprintw(startY + 15, startX + 8, "[ENTER] Menu    [R] Jogar de Novo");
        attroff(COLOR_PAIR(8) | A_BOLD);
    }

    refresh();
}