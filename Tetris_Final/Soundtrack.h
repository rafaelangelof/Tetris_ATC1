#ifndef SOUNDTRACK_H
#define SOUNDTRACK_H

#include <string>

class Soundtrack {
private:
    std::string faixaAtual;
    bool mutado;
    bool pausado;
    bool musicaAtiva;
    bool sfxAtivos;

public:
    Soundtrack();
    ~Soundtrack();

    void tocarMusica(const std::string& caminho, bool repetir = true);
    void tocarEfeito(const std::string& caminhoWav);
    void parar();

    void alternarMute();
    void pausar();
    void retomar();

    void alternarMusica();
    void alternarSFX();

    bool estaMutado() const { return mutado; }
    bool isMusicaAtiva() const { return musicaAtiva && !mutado; }
    bool isSfxAtivos() const { return sfxAtivos && !mutado; }
};

#endif