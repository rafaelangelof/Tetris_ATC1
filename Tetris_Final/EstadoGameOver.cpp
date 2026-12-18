#include "EstadoGameOver.h"
#include "EstadoMenu.h"
#include "EstadoJogar.h"
#include "Jogo.h"
#include <curses.h>
#include "GameOverUI.h"

EstadoGameOver::EstadoGameOver(const Score& score)
    : scoreFinal(score), letraSelecionada(0), registado(false), framesGameOver(0) {
    letras[0] = 'A';
    letras[1] = 'A';
    letras[2] = 'A';
    entrouNoTop5Inicial = scoreFinal.entraNoTop5();
}

void EstadoGameOver::processarInput(Jogo& jogo) {
    int tecla = getch();
    if (tecla == ERR) return;

    if (scoreFinal.entraNoTop5() && !registado) {
        switch (tecla) {
        case KEY_LEFT:
        case 'a':
        case 'A':
            letraSelecionada = (letraSelecionada + 2) % 3;
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
            break;
        case KEY_RIGHT:
        case 'd':
        case 'D':
            letraSelecionada = (letraSelecionada + 1) % 3;
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
            break;
        case KEY_UP:
        case 'w':
        case 'W':
            letras[letraSelecionada] = (letras[letraSelecionada] == 'Z') ? 'A' : letras[letraSelecionada] + 1;
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
            break;
        case KEY_DOWN:
        case 's':
        case 'S':
            letras[letraSelecionada] = (letras[letraSelecionada] == 'A') ? 'Z' : letras[letraSelecionada] - 1;
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
            break;
        case 10:
        case 13:
        case KEY_ENTER: {
            std::string iniciais(letras, 3);
            scoreFinal.registarPontuacaoFinal(iniciais);
            registado = true;
            jogo.getMusica().tocarEfeito("Soundtrack/rotate.wav");
            break;
        }
        }
        return;
    }

    switch (tecla) {
    case 10:
    case 13:
    case KEY_ENTER:
        jogo.mudarEstado(new EstadoMenu());
        break;

    case 'r':
    case 'R':
        jogo.mudarEstado(new EstadoJogar());
        break;
    }
}

void EstadoGameOver::atualizar(Jogo& jogo) {
    if (framesGameOver < 70) {
        jogo.getMusica().tocarMusica("Soundtrack/game_over.mp3", false);
        framesGameOver++;
    }
    else if (entrouNoTop5Inicial) {
        jogo.getMusica().tocarMusica("Soundtrack/ranking.mp3", true);
    }
}

void EstadoGameOver::desenhar(Jogo& jogo) {
    GameOverUI ui(jogo.getBaseUI());
    bool pedirIniciais = scoreFinal.entraNoTop5() && !registado;
    ui.desenharGameOver(scoreFinal, pedirIniciais, letras, letraSelecionada);
}