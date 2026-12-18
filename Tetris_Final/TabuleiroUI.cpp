#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "TabuleiroUI.h"
#include <curses.h>
#include <algorithm>
#include <cmath>

void TabuleiroUI::desenhar(const Tabuleiro& tabuleiro, int origemX, int origemY,
    const std::vector<int>& linhasAnimacao, int frameAnimacao) const {
    int largura = tabuleiro.getColunas(); // 10 células -> 40 colunas
    int altura = tabuleiro.getLinhas();   // 18 células -> 36 linhas
    int celW = 4;
    int celH = 2;

    // Moldura exterior
    attron(COLOR_PAIR(8));
    for (int y = 0; y < altura * celH; ++y) {
        mvaddch(origemY + y, origemX - 1, ACS_BLOCK);
        mvaddch(origemY + y, origemX + (largura * celW), ACS_BLOCK);
    }
    for (int x = 0; x <= largura * celW + 1; ++x) {
        mvaddch(origemY + (altura * celH), origemX - 1 + x, ACS_BLOCK);
    }
    attroff(COLOR_PAIR(8));

    // Guias centradas, blocos fixados e animação de limpeza
    for (int y = 0; y < altura; ++y) {
        bool emAnimacao = std::find(linhasAnimacao.begin(), linhasAnimacao.end(), y) != linhasAnimacao.end();

        for (int x = 0; x < largura; ++x) {
            int celula = tabuleiro.getCelula(y, x);
            int px = origemX + (x * celW);
            int py = origemY + (y * celH);

            bool desenharGuiaVazia = false;

            if (emAnimacao) {
                if (frameAnimacao > 10) {
                    if ((frameAnimacao / 3) % 2 == 0) {
                        attron(COLOR_PAIR(7) | A_BOLD);
                        mvprintw(py, px, "[==]");
                        mvprintw(py + 1, px, "[==]");
                        attroff(COLOR_PAIR(7) | A_BOLD);
                    }
                    else {
                        attron(COLOR_PAIR(celula));
                        mvprintw(py, px, "[  ]");
                        mvprintw(py + 1, px, "[  ]");
                        attroff(COLOR_PAIR(celula));
                    }
                }
                else {
                    int distCentro = std::abs(x - (largura / 2));
                    int raioAberto = (10 - frameAnimacao) / 2;
                    if (distCentro <= raioAberto) {
                        desenharGuiaVazia = true;
                    }
                    else {
                        attron(COLOR_PAIR(7) | A_BOLD);
                        mvprintw(py, px, "[**]");
                        mvprintw(py + 1, px, "[**]");
                        attroff(COLOR_PAIR(7) | A_BOLD);
                    }
                }
            }
            else if (celula > 0) {
                attron(COLOR_PAIR(celula));
                mvprintw(py, px, "[  ]");
                mvprintw(py + 1, px, "[  ]");
                attroff(COLOR_PAIR(celula));
            }
            else {
                desenharGuiaVazia = true;
            }

            if (desenharGuiaVazia) {
                attron(COLOR_PAIR(9) | A_DIM);
                mvprintw(py, px, "    ");
                mvaddch(py, px + 1, ACS_BULLET);
                mvaddch(py, px + 2, ACS_BULLET);
                mvprintw(py + 1, px, "    ");
                attroff(COLOR_PAIR(9) | A_DIM);
            }
        }
    }
}