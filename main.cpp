
#include "src/presenter.hpp"
#include <iostream>

int main(int argc, char *argv[]) {
    Presenter presenter = Presenter(argc, argv);
    while (presenter.get_command() != 0) {
        presenter.read_command();
        switch (presenter.get_command()) {
            case 1:
                presenter.read_config_path();
                presenter.calculate();
                break;
            case 2:
                presenter.read_config_path();
                presenter.draw();
                break;
            default:
                std::cout << "Available commands: \n 0 - exit \n 1 - calculate \n 2 - draw\n 9 - help\n";
                break;
        }
    }
    return 0;
}
