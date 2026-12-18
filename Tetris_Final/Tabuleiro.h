#ifndef TABULEIRO_H
#define TABULEIRO_H

#include <vector>
#include "Position.h"

using namespace std;

class Tabuleiro {
private:
    int linhas;
    int colunas;
    vector<vector<int>> grelha;

public:
    Tabuleiro(int lin = 18, int col = 10);

    bool position_check(const vector<Posicao>& blocos) const;
    void fixar_peca(const vector<Posicao>& blocos, int cor = 1);
    vector<int> obter_linhas_cheias() const;
    int line_eraser();
    int grelha_update(const vector<Posicao>& blocos, int cor = 1);

    int getLinhas() const;
    int getColunas() const;
    int getCelula(int y, int x) const;
};

#endif