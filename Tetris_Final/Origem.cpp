#include <curses.h>
#include <vector>
#include <string>

const std::vector<std::string> logoTetris = {
    " _____ _____ _____ ____  ___ ____  ",
    "|_   _| ____|_   _|  _ \\|_ _/ ___| ",
    "  | | |  _|   | | | |_) || |\\___ \\ ",
    "  | | | |___  | | |  _ < | | ___) |",
    "  |_| |_____| |_| |_| \\_\\___|____/ "
};

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);    // Logo
        init_pair(2, COLOR_BLUE, COLOR_BLACK);    // Fundo
        init_pair(3, COLOR_BLACK, COLOR_WHITE);   // Opção selecionada
        init_pair(4, COLOR_WHITE, COLOR_BLACK);   // Opção normal
    }

    std::vector<std::string> opcoes = { "Jogar", "Pontuacoes", "Sair" };
    int opcaoSelecionada = 0;
    bool noMenu = true;

    while (noMenu) {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        erase();

        // 1. Desenhar o Background
        attron(COLOR_PAIR(2));
        for (int y = 0; y < max_y; ++y) {
            for (int x = 0; x < max_x; ++x) {
                if (y % 2 == 0 && x % 4 == 0) {
                    mvaddch(y, x, '.');
                }
            }
        }
        attroff(COLOR_PAIR(2));

        // 2. Desenhar o Sprite / Logo centrado
        int logo_y = 2;
        int logo_x = (max_x - static_cast<int>(logoTetris[0].size())) / 2;
        if (logo_x < 0) logo_x = 0;

        attron(COLOR_PAIR(1));
        for (size_t i = 0; i < logoTetris.size(); ++i) {
            mvprintw(logo_y + static_cast<int>(i), logo_x, "%s", logoTetris[i].c_str());
        }
        attroff(COLOR_PAIR(1));

        // 3. Desenhar as Opções do Menu
        int menu_y = logo_y + static_cast<int>(logoTetris.size()) + 4;
        for (size_t i = 0; i < opcoes.size(); ++i) {
            int menu_x = (max_x - static_cast<int>(opcoes[i].size()) - 4) / 2;

            if (static_cast<int>(i) == opcaoSelecionada) {
                attron(COLOR_PAIR(3));
                mvprintw(menu_y + static_cast<int>(i) * 2, menu_x, "> %s <", opcoes[i].c_str());
                attroff(COLOR_PAIR(3));
            }
            else {
                attron(COLOR_PAIR(4));
                mvprintw(menu_y + static_cast<int>(i) * 2, menu_x, "  %s  ", opcoes[i].c_str());
                attroff(COLOR_PAIR(4));
            }
        }

        refresh();

        // 4. Captura de Input
        int tecla = getch();
        switch (tecla) {
        case KEY_UP:
        case 'w':
        case 'W':
            opcaoSelecionada = (opcaoSelecionada - 1 + opcoes.size()) % opcoes.size();
            break;
        case KEY_DOWN:
        case 's':
        case 'S':
            opcaoSelecionada = (opcaoSelecionada + 1) % opcoes.size();
            break;
        case 10: // Enter
        case KEY_ENTER:
            if (opcaoSelecionada == 0) {
                // Iniciar Jogo
            }
            else if (opcaoSelecionada == 2) {
                noMenu = false; // Sair
            }
            break;
        case 27: // ESC
            noMenu = false;
            break;
        default:
            break;
        }
    }

    endwin();
    return 0;
}