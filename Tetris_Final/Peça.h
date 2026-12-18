#ifndef PECA_H
#define PECA_H

#include <vector>
#include "Position.h"

class Peca {
protected:
    Posicao origem;
    std::vector<Posicao> offsets;
    int cor;

public:
    Peca(const Posicao& posInicial, const std::vector<Posicao>& blocos, int corPeca);
    virtual ~Peca() = default;

    virtual void rodar();

    void moverEsquerda();
    void moverDireita();
    void descer();
    void subir();

    std::vector<Posicao> obterBlocosAbsolutos() const;
    const std::vector<Posicao>& getOffsets() const;
    Posicao getOrigem() const;
    int getCor() const;
};

#endif