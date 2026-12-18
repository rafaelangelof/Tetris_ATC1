#ifndef ESTADO_H
#define ESTADO_H

class Jogo;

class Estado {//mudar o nome "Processo"
public:
    virtual ~Estado() {}
    virtual void processarInput(Jogo& jogo) = 0;
    virtual void atualizar(Jogo& jogo) = 0;
    virtual void desenhar(Jogo& jogo) = 0;
};

#endif