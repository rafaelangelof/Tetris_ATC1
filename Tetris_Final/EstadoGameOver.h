#ifndef ESTADOGAMEOVER_H
#define ESTADOGAMEOVER_H

#include "Estado.h"
#include "EstadoJogar.h"
#include "Score.h"

class EstadoGameOver : public Estado {
private:
    Score scoreFinal;
    char letras[3] = { 'A', 'A', 'A' };
    int letraSelecionada = 0;
    bool registado = false;
    int framesGameOver = 0;
    bool entrouNoTop5Inicial = false;

public:
    EstadoGameOver(const Score& score);

    void processarInput(Jogo& jogo) override;
    void atualizar(Jogo& jogo) override;
    void desenhar(Jogo& jogo) override;
};

#endif