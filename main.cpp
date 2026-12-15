
#include "src/presenter.hpp"
#include <iostream>
#include "src/error.hpp"

enum command {help = 9, calculate = 1, draw = 2};


int main(int argc, char** argv) {
    Presenter* presenter = Presenter::get_instance(argc, argv);
    if (argc == 1) {
        while (presenter->get_command() != 0) {
            presenter->read_command();
            switch (presenter->get_command()) {
                case calculate:
                    presenter->read_config_path();
                    try {
                        presenter->calculate();
                    }
                    catch (const Config_Error& error) {
                        std::cerr << "Configuration error: " << error.what() << "\n";
                        return 0;
                    }
                    catch (const Calculation_error& error) {
                        std::cerr << "Calculation error: " << error.what() << " in operation " << error.get_operation()  << "\n";
                        return 0;
                    }
                    try {
                        presenter->draw();
                    }
                    catch (const Config_Error& error) {
                        std::cerr << "Configuration error: " << error.what() << "\n";
                        return 0;
                    }
                    break;
                case draw:
                    presenter->read_config_path();
                    try {
                        presenter->draw();
                    }
                    catch (const Config_Error& error) {
                        std::cerr << "Configuration error: " << error.what() << "\n";
                        return 0;
                    }
                    break;
                case help:
                    std::cout << "Available commands: \n 0 - exit \n 1 - calculate \n 2 - draw\n 9 - help\n";
                    break;
                default:
                    break;
            }
        }
    } else {
        switch (presenter->get_command()) {
            case calculate:
                try {
                    presenter->calculate();
                }
                catch (const Config_Error& error) {
                    std::cerr << "Configuration error: " << error.what() << "\n";
                    return 0;
                }
                catch (const Calculation_error& error) {
                    std::cerr << "Calculation error: " << error.what() << " in operation " << error.get_operation()  << "\n";
                    return 0;
                }
                try {
                    presenter->draw();
                }
                catch (const Config_Error& error) {
                    std::cerr << "Configuration error: " << error.what() << "\n";
                    return 0;
                }
                break;
            case draw:
                try {
                    presenter->draw();
                }
                catch (const Config_Error& error) {
                    std::cerr << "Configuration error: " << error.what() << "\n";
                    return 0;
                }
                break;
            default:
                break;
        }
    }
    return 0;
}
