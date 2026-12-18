#ifndef PECA_UI_H
#define PECA_UI_H

#include "Peça.h"
#include "Tabuleiro.h"
#include "BaseUI.h"

class PecaUI {
public:
    void desenharPecaAtual(const Peca& peca, int origemX, int origemY, int celW, int celH) const;
    void desenharGhostPeca(const Peca& pecaAtual, const Tabuleiro& tabuleiro, int origemX, int origemY, int celW, int celH) const;
    void desenharProximaPeca(const Peca& proximaPeca, const BaseUI& baseUI, int dirX, int origemY, int dirW) const;
};

#endif