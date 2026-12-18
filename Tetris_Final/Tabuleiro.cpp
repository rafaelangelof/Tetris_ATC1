#include "Tabuleiro.h"
#include <iostream>
#include<vector>

using namespace std;

Tabuleiro::Tabuleiro(int lin, int col) :linhas(lin), colunas(col) {
	grelha.resize(linhas, vector<int>(colunas, 0));
}

bool Tabuleiro::position_check(const vector<Posicao>& blocos) { //se o bloco que estiver a descer pode mover para a direita ou esquerda ou rodar por frame 

    for (int i = 0; i < blocos.size(); i++) { //vai linha a linha buscar o bloco
        int x = blocos[i].getX();
        int y = blocos[i].getY();


        if (x < 0 || x >= colunas || y >= linhas) { //compara se já bateu no chao ou se bate em algum dos blocos colocados na grelha 
            return false;
        }

        if (y >= 0 && grelha[y][x] != 0) { //Verifica se está a bater nas laterais  
            return false;
        }
    }

    //Só devolve true DEPOIS de testar todos os 4 blocos sem bater em nada!
    return true;
}
int Tabuleiro::line_eraser() {
    int eliminadas = 0;

    for (int y = linhas - 1; y >= 0; y--) {
        bool linhaCheia = true;

        for (int x = 0; x < colunas; x++) {
            if (grelha[y][x] == 0) {
                linhaCheia = false;
                break; // Basta um 0 para a linha não estar cheia
            }
        }

        if (linhaCheia) {
            grelha.erase(grelha.begin() + y); // Apaga a linha cheia
            grelha.insert(grelha.begin(), vector<int>(colunas, 0)); // Mete linha nova de zeros no topo
            eliminadas++;
            y++; // Volta a verificar o mesmo índice y, porque as linhas de cima desceram
        }
    }

    return eliminadas;
}// Confirma se existe alguma linha que foi eliminada 
int Tabuleiro::grelha_update(const vector<Posicao>& blocos, int cor) {

     for (int i = 0; i < blocos.size(); i++) {
         int x = blocos[i].getX();
         int y = blocos[i].getY();

         if (y >= 0 && y < linhas && x >= 0 && x < colunas) {
             grelha[y][x] = cor; // Carimba a peça na matriz
         }
     }
     return line_eraser(); // Chama logo a limpeza de linhas
 }

int Tabuleiro::getLinhas() const { return linhas; } //N º de linhas

int Tabuleiro::getColunas() const { return colunas; }// Nº de colunas

int Tabuleiro::getCelula(int y, int x) const {
    if (y >= 0 && y < linhas && x >= 0 && x < colunas) {
        return grelha[y][x];
    }
    return -1;
}