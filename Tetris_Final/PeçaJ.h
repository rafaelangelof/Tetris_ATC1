#ifndef PECA_J_H
#define PECA_J_H

#include "Peça.h"

class PecaJ : public Peca {
public:
    
    PecaJ(const Posicao& posInicial = Posicao(2, 0))
        : Peca(posInicial, { Posicao(1, 0), Posicao(1, 1), Posicao(1, 2), Posicao(0, 2) }, 7) {
    }
};

#endif