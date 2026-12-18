#ifndef SCORE_H
#define SCORE_H

#include <string>
#include <vector>

struct EntradaScore {
    std::string nome;
    int pontos;
};

class Score {
private:
    int pontos;
    int linhasTotais;
    int nivel;
    std::vector<EntradaScore> topScores;
    std::string ficheiroRecorde;

    void carregarRecorde();
    void guardarRecorde() const;

public:
    Score(const std::string& nomeFicheiro = "highscore.txt");

    void adicionarLinhas(int numLinhas);
    void adicionarPontosQueda(int casas, bool hardDrop = false);
    bool entraNoTop5() const;
    void registarPontuacaoFinal(const std::string& iniciais);
    void recarregar();
    void reiniciar();

    int getPontos() const { return pontos; }
    int getLinhas() const { return linhasTotais; }
    int getNivel() const { return nivel; }
    int getTopScore() const { return topScores.empty() ? 0 : topScores[0].pontos; }
    const std::vector<EntradaScore>& getTopScores() const { return topScores; }
};

#endif