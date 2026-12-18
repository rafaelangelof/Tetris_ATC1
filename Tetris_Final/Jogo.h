#ifndef JOGO_H
#define JOGO_H

#include "Estado.h"
#include "BaseUI.h"
#include "Soundtrack.h"

class Jogo {
private:
    Estado* estadoAtual;
    bool a_correr;
    BaseUI baseUI;
    Soundtrack musica;

public:
    Jogo();
    ~Jogo();

    void correr();
    void mudarEstado(Estado* novoEstado);
    void terminar();

    BaseUI& getBaseUI();
    Soundtrack& getMusica();
};

#endif