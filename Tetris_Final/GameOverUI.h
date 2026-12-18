#ifndef GAMEOVER_UI_H
#define GAMEOVER_UI_H

#include "BaseUI.h"
#include "ScoreUI.h"

class GameOverUI {
private:
    BaseUI& baseUI;
    ScoreUI scoreUI;

public:
    GameOverUI(BaseUI& ui);

    void desenharGameOver(const Score& score, bool pedirIniciais = false,
        const char letras[3] = nullptr, int letraSelecionada = 0) const;
};

#endif