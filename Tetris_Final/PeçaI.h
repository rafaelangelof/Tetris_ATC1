#ifndef PECA_I_H
#define PECA_I_H

#include "Peça.h"

class PecaI : public Peca {
public:
    PecaI(const Posicao& posInicial = Posicao(3, 0))
        : Peca(posInicial, { Posicao(0, 1), Posicao(1, 1), Posicao(2, 1), Posicao(3, 1) }, 1) {
    }

    void rodar() override {
        for (size_t i = 0; i < offsets.size(); ++i) {
            int antigoX = offsets[i].getX();
            int antigoY = offsets[i].getY();
            offsets[i] = Posicao(3 - antigoY, antigoX);
        }
    }
};

#endif