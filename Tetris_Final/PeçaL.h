#ifndef PECA_L_H
#define PECA_L_H

#include "Peça.h"

class PecaL : public Peca {
public:
    
    PecaL(const Posicao& posInicial = Posicao(2, 0))
        : Peca(posInicial, { Posicao(1, 0), Posicao(1, 1), Posicao(1, 2), Posicao(2, 2) }, 3) {
    }
};

#endif