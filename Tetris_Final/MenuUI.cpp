#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "MenuUI.h"
#include <curses.h>

MenuUI::MenuUI(BaseUI& ui) : baseUI(ui) {}

void MenuUI::desenharMenu(const std::vector<std::string>& opcoes, int opcaoSelecionada) const {
    baseUI.verificarResize();
    erase();
    baseUI.desenharFundo();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int boxW = 54;
    int boxH = 22;
    int boxX = (max_x - boxW) / 2;
    int boxY = (max_y - boxH) / 2;

    baseUI.desenharCaixaSolida(boxX, boxY, boxW, boxH);
    baseUI.desenharLogoTetris(boxX + (boxW - 35) / 2, boxY + 2);

    attron(COLOR_PAIR(9) | A_DIM);
    for (int x = boxX + 4; x < boxX + boxW - 4; ++x) {
        mvaddch(boxY + 8, x, ACS_HLINE);
    }
    attroff(COLOR_PAIR(9) | A_DIM);

    for (size_t i = 0; i < opcoes.size(); ++i) {
        int y = boxY + 10 + (int)i * 2;
        int x = boxX + (boxW - (int)opcoes[i].size()) / 2;

        if ((int)i == opcaoSelecionada) {
            attron(COLOR_PAIR(6) | A_BOLD);
            mvprintw(y, x - 4, " >> %s << ", opcoes[i].c_str());
            attroff(COLOR_PAIR(6) | A_BOLD);
        }
        else {
            attron(COLOR_PAIR(8));
            mvprintw(y, x, "%s", opcoes[i].c_str());
            attroff(COLOR_PAIR(8));
        }
    }

    attron(COLOR_PAIR(9) | A_DIM);
    mvprintw(boxY + boxH - 2, boxX + 9, "[W/S] Navegar    [ENTER] Selecionar");
    attroff(COLOR_PAIR(9) | A_DIM);

    refresh();
}

void MenuUI::desenharMenuHighscores(const Score& score) const {
    baseUI.verificarResize();
    erase();
    baseUI.desenharFundo();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int boxW = 54;
    int boxH = 20;
    int boxX = (max_x - boxW) / 2;
    int boxY = (max_y - boxH) / 2;

    baseUI.desenharCaixaSolida(boxX, boxY, boxW, boxH);

    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(boxY + 2, boxX + (boxW - 14) / 2, "=== RECORDES ===");
    attroff(COLOR_PAIR(8) | A_BOLD);

    const std::vector<EntradaScore>& ranking = score.getTopScores();
    for (size_t i = 0; i < ranking.size(); ++i) {
        if (i == 0 && ranking[i].pontos > 0) {
            attron(COLOR_PAIR(10) | A_BOLD);
        }
        else if (ranking[i].pontos > 0) {
            attron(COLOR_PAIR(8));
        }
        else {
            attron(COLOR_PAIR(9) | A_DIM);
        }

        mvprintw(boxY + 6 + (int)i * 2, boxX + 18, "#%d   %-3s   %06d",
            (int)i + 1, ranking[i].nome.c_str(), ranking[i].pontos);

        attroff(COLOR_PAIR(10) | A_BOLD);
        attroff(COLOR_PAIR(8));
        attroff(COLOR_PAIR(9) | A_DIM);
    }

    attron(COLOR_PAIR(9) | A_DIM);
    mvprintw(boxY + boxH - 2, boxX + 17, "[ENTER / ESC] Voltar");
    attroff(COLOR_PAIR(9) | A_DIM);

    refresh();
}

void MenuUI::desenharMenuControlos() const {
    baseUI.verificarResize();
    erase();
    baseUI.desenharFundo();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int boxW = 54;
    int boxH = 21;
    int boxX = (max_x - boxW) / 2;
    int boxY = (max_y - boxH) / 2;

    baseUI.desenharCaixaSolida(boxX, boxY, boxW, boxH);

    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(boxY + 2, boxX + (boxW - 15) / 2, "=== CONTROLOS ===");
    attroff(COLOR_PAIR(8) | A_BOLD);

    attron(COLOR_PAIR(8));
    mvprintw(boxY + 5, boxX + 10, "[A / D] ou Setas   Mover Peca");
    mvprintw(boxY + 7, boxX + 10, "[W] ou Seta Cima   Rodar Peca");
    mvprintw(boxY + 9, boxX + 10, "[S] ou Seta Baixo  Soft Drop (+1 pt)");
    mvprintw(boxY + 11, boxX + 10, "[ESPACO]           Hard Drop (+2 pts)");
    mvprintw(boxY + 13, boxX + 10, "[P]                Pausar Jogo");
    mvprintw(boxY + 15, boxX + 10, "[M]                Ligar/Desligar Som");
    mvprintw(boxY + 17, boxX + 10, "[ESC]              Sair da Partida");
    attroff(COLOR_PAIR(8));

    attron(COLOR_PAIR(9) | A_DIM);
    mvprintw(boxY + boxH - 2, boxX + 17, "[ENTER / ESC] Voltar");
    attroff(COLOR_PAIR(9) | A_DIM);

    refresh();
}