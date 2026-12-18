#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef MOUSE_MOVED
#include "EstadoJogar.h"
#include "EstadoMenu.h"
#include "EstadoGameOver.h"
#include <algorithm>
#include <cmath>
#include "Jogo.h"
#include "PeçaI.h"
#include "PeçaO.h"
#include "PeçaT.h"
#include "PeçaS.h"
#include "PeçaZ.h"
#include "PeçaJ.h"
#include "PeçaL.h"
#include <curses.h>
#include "Score.h"
#include "BaseUI.h"
#include "JogoUI.h"

EstadoJogar::EstadoJogar() : tabuleiro(18, 10), contadorFrames(0), geradorAleat(std::random_device{}()) {
    pecaAtual = gerarNovaPeca();
    proximaPeca = gerarNovaPeca();
}

EstadoJogar::~EstadoJogar() {
    delete pecaAtual;
    delete proximaPeca;
}

Peca* EstadoJogar::gerarNovaPeca() {
    if (sacoPecas.empty()) {
        sacoPecas = { 0, 1, 2, 3, 4, 5, 6 };
        std::shuffle(sacoPecas.begin(), sacoPecas.end(), geradorAleat);
    }

    int tipo = sacoPecas.back();
    sacoPecas.pop_back();

    switch (tipo) {
    case 0: return new PecaI();
    case 1: return new PecaO();
    case 2: return new PecaT();
    case 3: return new PecaS();
    case 4: return new PecaZ();
    case 5: return new PecaJ();
    case 6: return new PecaL();
    default: return new PecaO();
    }
}

void EstadoJogar::processarInput(Jogo& jogo) {
    int tecla = getch();

    // Se está na contagem decrescente 3..2..1, ignora inputs (exceto ESC para sair)
    if (framesContagemPausa > 0) {
        if (tecla == 27) jogo.mudarEstado(new EstadoMenu());
        return;
    }

    // Menu de Pausa ativo
    if (pausado) {
        if (tecla == 'p' || tecla == 'P') {
            pausado = false;
            framesContagemPausa = 135; // 3 fases de 45 frames (~0.75s cada)
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        }
        else if (tecla == 27) {
            jogo.mudarEstado(new EstadoMenu());
        }
        return;
    }

    if (tecla == 'p' || tecla == 'P') {
        pausado = true;
        jogo.getMusica().alternarMute(); // Pausa a música
        return;
    }

    // Durante a animação de limpar linhas, só permite ESC e M
    if (framesAnimacao > 0) {
        if (tecla == 27) jogo.mudarEstado(new EstadoMenu());
        else if (tecla == 'm' || tecla == 'M') jogo.getMusica().alternarMute();
        return;
    }

    switch (tecla) {
    case KEY_LEFT:
    case 'a':
    case 'A':
        pecaAtual->moverEsquerda();
        if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
            pecaAtual->moverDireita();
        }
        else {
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        }
        break;

    case KEY_RIGHT:
    case 'd':
    case 'D':
        pecaAtual->moverDireita();
        if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
            pecaAtual->moverEsquerda();
        }
        else {
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        }
        break;

    case KEY_DOWN:
    case 's':
    case 'S':
        pecaAtual->descer();
        if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
            pecaAtual->subir();
        }
        else {
            score.adicionarPontosQueda(1, false);
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        }
        break;

    case KEY_UP:
    case 'w':
    case 'W': {
        std::vector<Posicao> antes = pecaAtual->obterBlocosAbsolutos();
        pecaAtual->rodar();

        // Ignora se a peça não muda ao rodar (ex: Peça O)
        bool mudou = false;
        std::vector<Posicao> depois = pecaAtual->obterBlocosAbsolutos();
        for (size_t i = 0; i < antes.size(); ++i) {
            if (antes[i].getX() != depois[i].getX() || antes[i].getY() != depois[i].getY()) {
                mudou = true;
                break;
            }
        }
        if (!mudou) break;

        int kicks[6][2] = {
            {  0,  0 },
            { -1,  0 },
            {  1,  0 },
            {  0, -1 },
            { -1, -1 },
            {  1, -1 }
        };

        bool rodou = false;

        for (int k = 0; k < 6; ++k) {
            int dx = kicks[k][0];
            int dy = kicks[k][1];

            if (dx < 0) pecaAtual->moverDireita();
            else if (dx > 0) pecaAtual->moverEsquerda();
            if (dy < 0) pecaAtual->subir();

            if (tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
                rodou = true;
                break;
            }

            if (dx < 0) pecaAtual->moverDireita();
            else if (dx > 0) pecaAtual->moverEsquerda();
            if (dy < 0) pecaAtual->descer();
        }

        if (!rodou) {
            for (int i = 0; i < 3; ++i) {
                pecaAtual->rodar();
            }
        }
        else {
            jogo.getMusica().tocarEfeito("Soundtrack/rotate.wav");
        }
        break;
    }

    case 27:
        jogo.mudarEstado(new EstadoMenu());
        return;

    case 'm':
    case 'M':
        jogo.getMusica().alternarMute();
        break;
    }

    bool espacoAgora = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
    if (espacoAgora && !espacoPressionado) {
        int casasDescidas = 0;
        while (tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
            pecaAtual->descer();
            casasDescidas++;
        }
        pecaAtual->subir();
        if (casasDescidas > 1) {
            score.adicionarPontosQueda(casasDescidas - 1, true);
        }
        foiHardDrop = true;
        jogo.getMusica().tocarEfeito("Soundtrack/bigfall.wav");
        contadorFrames = FRAMES_PARA_DESCER;
    }
    espacoPressionado = espacoAgora;
}

void EstadoJogar::atualizar(Jogo& jogo) {
    if (pausado) return;

    // Contagem decrescente 3 -> 2 -> 1 após sair da Pausa
    if (framesContagemPausa > 0) {
        int numeroAntes = (framesContagemPausa + 44) / 45;
        framesContagemPausa--;
        int numeroDepois = (framesContagemPausa + 44) / 45;

        if (framesContagemPausa == 0) {
            jogo.getMusica().alternarMute(); // Apenas retoma a música, sem som de rodar
        }
        else if (numeroDepois < numeroAntes) {
            jogo.getMusica().tocarEfeito("Soundtrack/move.wav");
        }
        return;
    }

    int framesLimite = (std::max)(3, FRAMES_PARA_DESCER - (score.getNivel() - 1) * 3);
    jogo.getMusica().tocarMusica("Soundtrack/tetris.mp3", true);

    if (framesAnimacao > 0) {
        framesAnimacao--;
        if (framesAnimacao == 0) {
            int nivelAntes = score.getNivel();
            int linhasApagadas = tabuleiro.line_eraser();
            if (linhasApagadas > 0) {
                score.adicionarLinhas(linhasApagadas);
                if (score.getNivel() > nivelAntes) {
                    jogo.getMusica().tocarEfeito("Soundtrack/levelup.wav");
                }
            }
            linhasAnimacao.clear();

            delete pecaAtual;
            pecaAtual = proximaPeca;
            proximaPeca = gerarNovaPeca();

            if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
                jogo.mudarEstado(new EstadoGameOver(score));
                return;
            }
        }
        return;
    }

    contadorFrames++;
    if (contadorFrames >= framesLimite) {
        pecaAtual->descer();

        if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
            pecaAtual->subir();
            tabuleiro.fixar_peca(pecaAtual->obterBlocosAbsolutos(), pecaAtual->getCor());

            linhasAnimacao = tabuleiro.obter_linhas_cheias();
            if (!linhasAnimacao.empty()) {
                if (linhasAnimacao.size() == 4) {
                    jogo.getMusica().tocarEfeito("Soundtrack/4row.wav");
                }
                else {
                    jogo.getMusica().tocarEfeito("Soundtrack/singlerow.wav");
                }
                foiHardDrop = false;
                framesAnimacao = 24;
                contadorFrames = 0;
                return;
            }
            else if (!foiHardDrop) {
                // Só toca fall.wav na queda normal para não cortar o bigfall.wav do Hard Drop
                jogo.getMusica().tocarEfeito("Soundtrack/fall.wav");
            }
            foiHardDrop = false;

            delete pecaAtual;
            pecaAtual = proximaPeca;
            proximaPeca = gerarNovaPeca();

            if (!tabuleiro.position_check(pecaAtual->obterBlocosAbsolutos())) {
                jogo.mudarEstado(new EstadoGameOver(score));
                return;
            }
        }
        contadorFrames = 0;
    }
}

void EstadoJogar::desenhar(Jogo& jogo) {
    JogoUI ui(jogo.getBaseUI());
    bool emPausaOuContagem = pausado || (framesContagemPausa > 0);
    ui.desenharJogo(tabuleiro, *pecaAtual, *proximaPeca, score, linhasAnimacao, framesAnimacao, !emPausaOuContagem);

    if (pausado) {
        ui.desenharPausa(0);
    }
    else if (framesContagemPausa > 0) {
        int numero = (framesContagemPausa + 44) / 45;
        ui.desenharPausa(numero);
    }
}

