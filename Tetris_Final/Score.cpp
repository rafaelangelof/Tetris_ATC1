#include "Score.h"
#include <fstream>
#include <algorithm>

Score::Score(const std::string& nomeFicheiro)
    : pontos(0), linhasTotais(0), nivel(1), ficheiroRecorde(nomeFicheiro) {
    carregarRecorde();
}

void Score::carregarRecorde() {
    topScores.clear();
    std::ifstream ficheiro(ficheiroRecorde);
    if (ficheiro.is_open()) {
        std::string nome;
        int valor;
        while (ficheiro >> nome >> valor) {
            if (nome.size() > 3) nome = nome.substr(0, 3);
            topScores.push_back({ nome, valor });
        }
    }

    std::sort(topScores.begin(), topScores.end(), [](const EntradaScore& a, const EntradaScore& b) {
        return a.pontos > b.pontos;
        });

    while (topScores.size() < 5) {
        topScores.push_back({ "---", 0 });
    }
    if (topScores.size() > 5) {
        topScores.resize(5);
    }
}

void Score::guardarRecorde() const {
    std::ofstream ficheiro(ficheiroRecorde);
    if (ficheiro.is_open()) {
        for (size_t i = 0; i < topScores.size(); ++i) {
            ficheiro << topScores[i].nome << " " << topScores[i].pontos << "\n";
        }
    }
}

void Score::recarregar() {
    carregarRecorde();
}

bool Score::entraNoTop5() const {
    if (pontos <= 0) return false;
    if (topScores.size() < 5) return true;
    return pontos > topScores[4].pontos;
}

void Score::registarPontuacaoFinal(const std::string& iniciais) {
    if (!entraNoTop5()) return;

    std::string nomeFinal = iniciais.empty() ? "AAA" : iniciais.substr(0, 3);
    topScores.push_back({ nomeFinal, pontos });

    std::sort(topScores.begin(), topScores.end(), [](const EntradaScore& a, const EntradaScore& b) {
        return a.pontos > b.pontos;
        });

    if (topScores.size() > 5) {
        topScores.resize(5);
    }
    guardarRecorde();
}

void Score::adicionarLinhas(int numLinhas) {
    if (numLinhas <= 0) return;

    int pontosBase = 0;
    switch (numLinhas) {
    case 1: pontosBase = 100; break;
    case 2: pontosBase = 300; break;
    case 3: pontosBase = 500; break;
    case 4: pontosBase = 800; break;
    default: pontosBase = numLinhas * 200; break;
    }

    pontos += pontosBase * nivel;
    linhasTotais += numLinhas;
    nivel = 1 + (linhasTotais / 10);
}

void Score::adicionarPontosQueda(int casas, bool hardDrop) {
    if (casas <= 0) return;
    pontos += hardDrop ? (casas * 2) : casas;
}

void Score::reiniciar() {
    pontos = 0;
    linhasTotais = 0;
    nivel = 1;
    carregarRecorde();
}