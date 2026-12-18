#ifndef TABULEIRO_UI_H
#define TABULEIRO_UI_H

#include <vector>
#include "Tabuleiro.h"

class TabuleiroUI {
public:
    void desenhar(const Tabuleiro& tabuleiro, int origemX, int origemY,
        const std::vector<int>& linhasAnimacao, int frameAnimacao) const;
};

#endif
