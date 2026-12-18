#include "EstadoMenu.h"
#include "EstadoJogar.h"
#include "Jogo.h"
#include <curses.h>
#include "Soundtrack.h"
#include "MenuUI.h"

EstadoMenu::EstadoMenu() : opcaoSelecionada(0), ecraAtual(0) {
    opcoes = {
        "JOGAR",
        "HIGHSCORES",
        "CONTROLOS",
        "SAIR"
    };
}

void EstadoMenu::processarInput(Jogo& jogo) {
    int tecla = getch();
    if (tecla == ERR) return;

    if (ecraAtual != 0) {
        if (tecla == 10 || tecla == 13 || tecla == KEY_ENTER || tecla == 27) {
            ecraAtual = 0;
        }
        return;
    }

    switch (tecla) {
    case KEY_UP:
    case 'w':
    case 'W':
        opcaoSelecionada--;
        if (opcaoSelecionada < 0) {
            opcaoSelecionada = (int)opcoes.size() - 1;
        }
        jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        break;

    case KEY_DOWN:
    case 's':
    case 'S':
        opcaoSelecionada++;
        if (opcaoSelecionada >= (int)opcoes.size()) {
            opcaoSelecionada = 0;
        }
        jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        break;

    case 10:
    case 13:
    case KEY_ENTER:
        if (opcaoSelecionada == 0) {
            jogo.mudarEstado(new EstadoJogar());
        }
        else {
            jogo.getMusica().tocarEfeito("Soundtrack/rotate.wav");
            if (opcaoSelecionada == 1) {
                scoreRef.recarregar();
                ecraAtual = 1;
                jogo.getMusica().tocarMusica("Soundtrack/ranking.mp3", true);
            }
            else if (opcaoSelecionada == 2) {
                ecraAtual = 2;
            }
            else if (opcaoSelecionada == 3) {
                jogo.terminar();
            }
        }
        break;
    }
}

void EstadoMenu::atualizar(Jogo& jogo) {
    if (ecraAtual == 0) {
        jogo.getMusica().tocarMusica("Soundtrack/title.mp3", true);
    }
}

void EstadoMenu::desenhar(Jogo& jogo) {
    MenuUI ui(jogo.getBaseUI());
    if (ecraAtual == 0) {
        ui.desenharMenu(opcoes, opcaoSelecionada);
    }
    else if (ecraAtual == 1) {
        ui.desenharMenuHighscores(scoreRef);
    }
    else if (ecraAtual == 2) {
        ui.desenharMenuControlos();
    }
}