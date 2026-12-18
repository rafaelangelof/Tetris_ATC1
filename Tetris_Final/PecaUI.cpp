#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "PecaUI.h"
#include <curses.h>

void PecaUI::desenharPecaAtual(const Peca& peca, int origemX, int origemY, int celW, int celH) const {
    attron(COLOR_PAIR(peca.getCor()));
    for (const auto& bloco : peca.obterBlocosAbsolutos()) {
        if (bloco.getY() >= 0) {
            int px = origemX + (bloco.getX() * celW);
            int py = origemY + (bloco.getY() * celH);
            mvprintw(py, px, (celW == 3) ? "[ ]" : "[  ]");
            mvprintw(py + 1, px, (celW == 3) ? "[ ]" : "[  ]");
        }
    }
    attroff(COLOR_PAIR(peca.getCor()));
}

void PecaUI::desenharGhostPeca(const Peca& pecaAtual, const Tabuleiro& tabuleiro, int origemX, int origemY, int celW, int celH) const {
    Peca ghost = pecaAtual;
    while (tabuleiro.position_check(ghost.obterBlocosAbsolutos())) {
        ghost.descer();
    }
    ghost.subir();

    attron(COLOR_PAIR(9) | A_DIM);
    for (const auto& bloco : ghost.obterBlocosAbsolutos()) {
        if (bloco.getY() >= 0) {
            int px = origemX + (bloco.getX() * celW);
            int py = origemY + (bloco.getY() * celH);
            mvprintw(py, px, (celW == 3) ? "[ ]" : "[  ]");
            mvprintw(py + 1, px, (celW == 3) ? "[ ]" : "[  ]");
        }
    }
    attroff(COLOR_PAIR(9) | A_DIM);
}

void PecaUI::desenharProximaPeca(const Peca& proximaPeca, const BaseUI& baseUI, int dirX, int origemY, int dirW) const {
    int celW = 4;
    int celH = 2;
    int nextH = 12;

    baseUI.desenharCaixaSolida(dirX, origemY, dirW, nextH);
    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(origemY + 1, dirX + 5, "PROXIMA PECA");
    attroff(COLOR_PAIR(8) | A_BOLD);

    std::vector<Posicao> offsetsNext = proximaPeca.getOffsets();
    if (offsetsNext.empty()) return;

    int minX = offsetsNext[0].getX(), maxX = minX;
    int minY = offsetsNext[0].getY(), maxY = minY;
    for (const auto& p : offsetsNext) {
        if (p.getX() < minX) minX = p.getX();
        if (p.getX() > maxX) maxX = p.getX();
        if (p.getY() < minY) minY = p.getY();
        if (p.getY() > maxY) maxY = p.getY();
    }

    int larguraPecaCols = (maxX - minX + 1) * celW;
    int alturaPecaLinhas = (maxY - minY + 1) * celH;

    int startX = dirX + (dirW - larguraPecaCols) / 2;
    int startY = origemY + 3 + (8 - alturaPecaLinhas) / 2;

    attron(COLOR_PAIR(proximaPeca.getCor()));
    for (const auto& p : offsetsNext) {
        int px = startX + ((p.getX() - minX) * celW);
        int py = startY + ((p.getY() - minY) * celH);
        mvprintw(py, px, "[  ]");
        mvprintw(py + 1, px, "[  ]");
    }
    attroff(COLOR_PAIR(proximaPeca.getCor()));
}