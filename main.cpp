
#include "src/presenter.hpp"
#include <iostream>


int main(int argc, char** argv) {
    Presenter presenter(argc, argv);
    if (argc == 1) {
        while (presenter.get_command() != 0) {
            presenter.read_command();
            switch (presenter.get_command()) {
                case 1:
                    presenter.read_config_path();
                    presenter.calculate();
                    presenter.draw();
                    break;
                case 2:
                    presenter.read_config_path();
                    presenter.draw();
                    break;
                default:
                    std::cout << "Available commands: \n 0 - exit \n 1 - calculate \n 2 - draw\n 9 - help\n";
                    break;
            }
            system("pause");
        }
    } else {
        presenter.set_parameters(argv);
        switch (presenter.get_command()) {
            case 1:
                presenter.calculate();
                presenter.draw();
                break;
            case 2:
                presenter.draw();
                break;
            default:
                break;
        }
    }
    return 0;
}
