#ifndef PECA_Z_H
#define PECA_Z_H

#include "Peça.h"

using namespace std;

class PecaZ : public Peca {
public:
    PecaZ(const Posicao& posInicial = Posicao(4, 0)) : Peca(posInicial, { Posicao(0, 0), Posicao(1, 0), Posicao(1, 1), Posicao(2, 1) }, 6) {
    }
};

#endif
