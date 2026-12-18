#ifndef JOGO_UI_H
#define JOGO_UI_H

#include <vector>
#include "BaseUI.h"
#include "TabuleiroUI.h"
#include "ScoreUI.h"
#include "PecaUI.h"

class JogoUI {
private:
    BaseUI& baseUI;
    TabuleiroUI tabuleiroUI;
    ScoreUI scoreUI;
    PecaUI pecaUI;

    void desenharCaixaControlos(int ctrlX, int origemY, int ctrlW) const;

public:
    JogoUI(BaseUI& ui);

    void desenharJogo(const Tabuleiro& tabuleiro, const Peca& pecaAtiva, const Peca& proximaPeca,
        const Score& score, const std::vector<int>& linhasAnimacao = {},
        int frameAnimacao = 0, bool fazerRefresh = true) const;
    void desenharPausa(int contagem = 0) const;
};

#endif