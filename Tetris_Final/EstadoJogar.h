#ifndef ESTADO_A_JOGAR_H
#define ESTADO_A_JOGAR_H

#include "Estado.h"
#include "Score.h"
#include "Tabuleiro.h"
#include "Peça.h"
#include <vector>
#include <random>


class Jogo;

class EstadoJogar : public Estado {
private:
    Tabuleiro tabuleiro;
    Peca* pecaAtual;
    Peca* proximaPeca;
    Score score;
    int contadorFrames;
    const int FRAMES_PARA_DESCER = 30;
    std::vector<int> sacoPecas;
    std::mt19937 geradorAleat;
    bool espacoPressionado = true;
    std::vector<int> linhasAnimacao;
    int framesAnimacao = 0;
    bool pausado = false;
    int framesContagemPausa = 0;
    bool foiHardDrop = false;

    Peca* gerarNovaPeca();

public:
    EstadoJogar();
    ~EstadoJogar();

    void processarInput(Jogo& jogo) override;
    void atualizar(Jogo& jogo) override;
    void desenhar(Jogo& jogo) override;
};

#endif