#ifndef PECA_S_H
#define PECA_S_H

#include "Peça.h"

using namespace std;

class PecaS : public Peca {
public:
    PecaS(const Posicao& posInicial = Posicao(4, 0)) : Peca(posInicial, { Posicao(0, 1), Posicao(1, 0), Posicao(1, 1), Posicao(2, 0) }, 4) {
    }
};

#endif