#include "Jogo.h"
#include "EstadoMenu.h"
#include <thread>
#include <chrono>

Jogo::Jogo() : a_correr(true) {
    estadoAtual = new EstadoMenu();
}

Jogo::~Jogo() {
    delete estadoAtual;
    musica.parar();
}

void Jogo::mudarEstado(Estado* novoEstado) {
    delete estadoAtual;
    estadoAtual = novoEstado;
}

void Jogo::terminar() {
    a_correr = false;
}

BaseUI& Jogo::getBaseUI() {
    return baseUI;
}

Soundtrack& Jogo::getMusica() {
    return musica;
}

void Jogo::correr() {
    while (a_correr) {
        estadoAtual->processarInput(*this);
        estadoAtual->atualizar(*this);
        estadoAtual->desenhar(*this);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / 60));
    }
}