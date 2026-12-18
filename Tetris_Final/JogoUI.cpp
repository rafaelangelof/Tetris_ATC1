#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "JogoUI.h"
#include <curses.h>

JogoUI::JogoUI(BaseUI& ui) : baseUI(ui) {}

void JogoUI::desenharCaixaControlos(int ctrlX, int origemY, int ctrlW) const {
    int ctrlH = 14;
    baseUI.desenharCaixaSolida(ctrlX, origemY, ctrlW, ctrlH);

    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(origemY + 2, ctrlX + 7, "CONTROLOS");
    attroff(A_BOLD);
    mvprintw(origemY + 4, ctrlX + 3, "[A / D]  Mover");
    mvprintw(origemY + 5, ctrlX + 3, "[W]      Rodar");
    mvprintw(origemY + 6, ctrlX + 3, "[S]      Soft Drop");
    mvprintw(origemY + 7, ctrlX + 3, "[ESPACO] Hard Drop");
    mvprintw(origemY + 9, ctrlX + 3, "[P]      Pausa");
    mvprintw(origemY + 10, ctrlX + 3, "[M]      Mute Som");
    mvprintw(origemY + 11, ctrlX + 3, "[ESC]    Menu");
    attroff(COLOR_PAIR(8));
}

void JogoUI::desenharJogo(const Tabuleiro& tabuleiro, const Peca& pecaAtiva, const Peca& proximaPeca,
    const Score& score, const std::vector<int>& linhasAnimacao,
    int frameAnimacao, bool fazerRefresh) const {
    baseUI.verificarResize();
    erase();
    baseUI.desenharFundo();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int celW = 4;
    int celH = 2;
    int larguraTab = tabuleiro.getColunas() * celW; // 10 * 4 = 40 colunas
    int alturaTab = tabuleiro.getLinhas() * celH;   // 18 * 2 = 36 linhas

    int ctrlW = 24;
    int tabW = larguraTab + 2; // +2 para as bordas esquerda e direita
    int dirW = 22;
    int gap = 3;

    int larguraTotal = ctrlW + gap + tabW + gap + dirW;
    int inicioConjuntoX = (max_x - larguraTotal) / 2;

    int ctrlX = inicioConjuntoX;
    int origemX = ctrlX + ctrlW + gap + 1;
    int dirX = origemX + larguraTab + 1 + gap;
    int origemY = (max_y - alturaTab) / 2;

    desenharCaixaControlos(ctrlX, origemY, ctrlW);
    tabuleiroUI.desenhar(tabuleiro, origemX, origemY, linhasAnimacao, frameAnimacao);

    if (linhasAnimacao.empty()) {
        pecaUI.desenharGhostPeca(pecaAtiva, tabuleiro, origemX, origemY, celW, celH);
        pecaUI.desenharPecaAtual(pecaAtiva, origemX, origemY, celW, celH);
    }

    pecaUI.desenharProximaPeca(proximaPeca, baseUI, dirX, origemY, dirW);
    scoreUI.desenharPainelJogo(score, baseUI, dirX, origemY + 14, dirW);

    if (fazerRefresh) {
        refresh();
    }
}

void JogoUI::desenharPausa(int contagem) const {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int boxW = 38;
    int boxH = 11;
    int boxX = (max_x - boxW) / 2;
    int boxY = (max_y - boxH) / 2;

    baseUI.desenharCaixaSolida(boxX, boxY, boxW, boxH);

    if (contagem > 0) {
        attron(COLOR_PAIR(10) | A_BOLD);
        mvprintw(boxY + 2, boxX + (boxW - 15) / 2, " A RETOMAR... ");
        mvprintw(boxY + 6, boxX + (boxW - 5) / 2, "[ %d ]", contagem);
        attroff(COLOR_PAIR(10) | A_BOLD);
    }
    else {
        attron(COLOR_PAIR(10) | A_BOLD);
        mvprintw(boxY + 2, boxX + (boxW - 13) / 2, " === PAUSA === ");
        attroff(COLOR_PAIR(10) | A_BOLD);

        attron(COLOR_PAIR(8));
        mvprintw(boxY + 5, boxX + 9, "[P]    Continuar");
        mvprintw(boxY + 7, boxX + 9, "[ESC]  Voltar ao Menu");
        attroff(COLOR_PAIR(8));
    }

    refresh();
}