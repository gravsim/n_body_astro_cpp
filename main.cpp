
#include "src/presenter.hpp"
#include <iostream>


enum command {help = 9, calculate = 1, draw = 2};


int main(int argc, char** argv) {
    Presenter presenter(argc, argv);
    if (argc == 1) {
        while (presenter.get_command() != 0) {
            presenter.read_command();
            switch (presenter.get_command()) {
                case calculate:
                    presenter.read_config_path();
                    presenter.calculate();
                    presenter.draw();
                    break;
                case draw:
                    presenter.read_config_path();
                    presenter.draw();
                    break;
                case help:
                    std::cout << "Available commands: \n 0 - exit \n 1 - calculate \n 2 - draw\n 9 - help\n";
                    break;
                default:
                    break;
            }
        }
    } else {
        switch (presenter.get_command()) {
            case calculate:
                presenter.calculate();
                presenter.draw();
                break;
            case draw:
                presenter.draw();
                break;
            default:
                break;
        }
    }
    return 0;
}
