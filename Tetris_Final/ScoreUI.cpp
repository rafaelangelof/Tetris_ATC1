#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "ScoreUI.h"
#include <curses.h>

void ScoreUI::desenharPainelJogo(const Score& score, const BaseUI& baseUI, int dirX, int scY, int dirW) const {
    int scH = 13;
    baseUI.desenharCaixaSolida(dirX, scY, dirW, scH);

    attron(COLOR_PAIR(8));
    attron(A_BOLD);
    mvprintw(scY + 2, dirX + 3, "TOP SCORE");
    attroff(A_BOLD);
    mvprintw(scY + 3, dirX + 3, "%06d", score.getTopScore());

    attron(A_BOLD);
    mvprintw(scY + 5, dirX + 3, "SCORE");
    attroff(A_BOLD);
    mvprintw(scY + 6, dirX + 3, "%06d", score.getPontos());

    mvprintw(scY + 8, dirX + 3, "LEVEL: %d", score.getNivel());
    mvprintw(scY + 10, dirX + 3, "LINES: %d", score.getLinhas());
    attroff(COLOR_PAIR(8));
}

void ScoreUI::desenharResumoGameOver(const Score& score, int statsX, int statsY) const {
    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(statsY, statsX, "SCORE:     %06d", score.getPontos());
    mvprintw(statsY + 1, statsX, "TOP SCORE: %06d", score.getTopScore());
    mvprintw(statsY + 2, statsX, "LEVEL:     %d", score.getNivel());
    mvprintw(statsY + 3, statsX, "LINES:     %d", score.getLinhas());
    attroff(COLOR_PAIR(8) | A_BOLD);
}