#ifndef SCORE_UI_H
#define SCORE_UI_H

#include "Score.h"
#include "BaseUI.h"

class ScoreUI {
public:
    void desenharPainelJogo(const Score& score, const BaseUI& baseUI, int dirX, int scY, int dirW) const;
    void desenharResumoGameOver(const Score& score, int statsX, int statsY) const;
};

#endif