#include "Peça.h"

Peca::Peca(const Posicao& posInicial, const std::vector<Posicao>& blocos, int corPeca)
    : origem(posInicial), offsets(blocos), cor(corPeca) {
}

void Peca::rodar() {
    for (size_t i = 0; i < offsets.size(); ++i) {
        int antigoX = offsets[i].getX();
        int antigoY = offsets[i].getY();
        offsets[i] = Posicao(2 - antigoY, antigoX);
    }
}

void Peca::moverEsquerda() { origem = origem.somar(Posicao(-1, 0)); }
void Peca::moverDireita() { origem = origem.somar(Posicao(1, 0)); }
void Peca::descer() { origem = origem.somar(Posicao(0, 1)); }
void Peca::subir() { origem = origem.somar(Posicao(0, -1)); }

std::vector<Posicao> Peca::obterBlocosAbsolutos() const {
    std::vector<Posicao> absolutos;
    absolutos.reserve(offsets.size());
    for (const auto& off : offsets) {
        absolutos.push_back(origem.somar(off));
    }
    return absolutos;
}

const std::vector<Posicao>& Peca::getOffsets() const { return offsets; }
Posicao Peca::getOrigem() const { return origem; }
int Peca::getCor() const { return cor; }