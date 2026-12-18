#ifndef ESTADOMENU_H
#define ESTADOMENU_H

#include "Estado.h"
#include "Score.h"
#include <vector>
#include <string>

class EstadoMenu : public Estado {
private:
    std::vector<std::string> opcoes;
    int opcaoSelecionada;
    int ecraAtual; // 0 = Menu Principal, 1 = Highscores, 2 = Controlos
    Score scoreRef; // Para ler o Top Score atual do ficheiro

public:
    EstadoMenu();

    void processarInput(Jogo& jogo) override;
    void atualizar(Jogo& jogo) override;
    void desenhar(Jogo& jogo) override;
};

#endif