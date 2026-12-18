#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <mfplay.h>
#include <algorithm>
#include <string>
#include "Soundtrack.h"

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "mfplay.lib")
#pragma comment(lib, "ole32.lib")

namespace {
    IMFPMediaPlayer* g_player = nullptr;
    bool g_repetir = false;
    bool g_deveTocarAoCarregar = true;

    class PlayerCallback : public IMFPMediaPlayerCallback {
    public:
        STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IMFPMediaPlayerCallback)) {
                *ppv = static_cast<IMFPMediaPlayerCallback*>(this);
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        STDMETHODIMP_(ULONG) AddRef() override { return 1; }
        STDMETHODIMP_(ULONG) Release() override { return 1; }

        void STDMETHODCALLTYPE OnMediaPlayerEvent(MFP_EVENT_HEADER* pEventHeader) override {
            if (!g_player) return;
            if (pEventHeader->eEventType == MFP_EVENT_TYPE_MEDIAITEM_SET) {
                if (g_deveTocarAoCarregar) {
                    g_player->Play();
                }
            }
            else if (pEventHeader->eEventType == MFP_EVENT_TYPE_PLAYBACK_ENDED && g_repetir) {
                PROPVARIANT pos;
                PropVariantInit(&pos);
                pos.vt = VT_I8;
                pos.hVal.QuadPart = 0;
                g_player->SetPosition(MFP_POSITIONTYPE_100NS, &pos);
                if (g_deveTocarAoCarregar) {
                    g_player->Play();
                }
            }
        }
    } g_callback;
}

Soundtrack::Soundtrack()
    : faixaAtual(""), mutado(false), pausado(false), musicaAtiva(true), sfxAtivos(true) {
    (void)CoInitializeEx(nullptr, COINIT_MULTITHREADED);
}

Soundtrack::~Soundtrack() {
    parar();
    CoUninitialize();
}

void Soundtrack::tocarMusica(const std::string& caminho, bool repetir) {
    // Se já é a mesma faixa carregada, não destrói o player (mantém o estado Pause/Play)
    if (faixaAtual == caminho) return;

    parar();
    faixaAtual = caminho;
    g_repetir = repetir;
    g_deveTocarAoCarregar = (!mutado && !pausado && musicaAtiva);

    std::string caminhoWin = caminho;
    std::replace(caminhoWin.begin(), caminhoWin.end(), '/', '\\');

    char fullPath[MAX_PATH] = { 0 };
    GetFullPathNameA(caminhoWin.c_str(), MAX_PATH, fullPath, nullptr);

    wchar_t wPath[MAX_PATH] = { 0 };
    MultiByteToWideChar(CP_ACP, 0, fullPath, -1, wPath, MAX_PATH);

    HRESULT hr = MFPCreateMediaPlayer(
        wPath,
        g_deveTocarAoCarregar ? TRUE : FALSE,
        MFP_OPTION_FREE_THREADED_CALLBACK,
        &g_callback,
        nullptr,
        &g_player
    );

    if (FAILED(hr) && g_player) {
        g_player->Shutdown();
        g_player->Release();
        g_player = nullptr;
    }
}

void Soundtrack::tocarEfeito(const std::string& caminhoWav) {
    if (mutado || !sfxAtivos) return;

    std::string caminhoWin = caminhoWav;
    std::replace(caminhoWin.begin(), caminhoWin.end(), '/', '\\');
    PlaySoundA(caminhoWin.c_str(), nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
}

void Soundtrack::parar() {
    if (g_player) {
        g_player->Stop();
        g_player->Shutdown();
        g_player->Release();
        g_player = nullptr;
    }
    faixaAtual = "";
}

void Soundtrack::alternarMute() {
    mutado = !mutado;
    g_deveTocarAoCarregar = (!mutado && !pausado && musicaAtiva);

    if (!g_player) return;

    if (mutado) {
        g_player->Pause();
    }
    else if (!pausado && musicaAtiva) {
        g_player->Play();
    }
}

void Soundtrack::pausar() {
    pausado = true;
    g_deveTocarAoCarregar = false;
    if (g_player) {
        g_player->Pause();
    }
}

void Soundtrack::retomar() {
    pausado = false;
    g_deveTocarAoCarregar = (!mutado && musicaAtiva);
    if (g_player && !mutado && musicaAtiva) {
        g_player->Play();
    }
}

void Soundtrack::alternarMusica() {
    musicaAtiva = !musicaAtiva;
    g_deveTocarAoCarregar = (!mutado && !pausado && musicaAtiva);

    if (!g_player) return;

    if (!musicaAtiva) {
        g_player->Pause();
    }
    else if (!mutado && !pausado) {
        g_player->Play();
    }
}

void Soundtrack::alternarSFX() {
    sfxAtivos = !sfxAtivos;
}