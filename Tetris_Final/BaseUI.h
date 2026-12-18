#ifndef BASE_UI_H
#define BASE_UI_H

class BaseUI {
public:
    BaseUI();
    ~BaseUI();

    int lerTecla() const;
    void verificarResize() const;
    void desenharFundo() const;
    void desenharCaixaSolida(int x, int y, int largura, int altura) const;
    void desenharLogoTetris(int startX, int startY) const;
};

#endif

  
           
