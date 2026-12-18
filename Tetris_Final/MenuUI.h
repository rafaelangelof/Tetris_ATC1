#ifndef MENU_UI_H
#define MENU_UI_H

#include <vector>
#include <string>
#include "BaseUI.h"
#include "Score.h"

class MenuUI {
private:
    BaseUI& baseUI;

public:
    MenuUI(BaseUI& ui);

    void desenharMenu(const std::vector<std::string>& opcoes, int opcaoSelecionada) const;
    void desenharMenuHighscores(const Score& score) const;
    void desenharMenuControlos() const;
};

#endif