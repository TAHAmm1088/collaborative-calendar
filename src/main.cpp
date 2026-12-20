#include "system.hpp"
#include <fstream>
#include <iostream>
int main(int argc, char **argv) {
    System calendar;
    if (argc > 2 || (argc == 2 && !std::ifstream(argv[1]))) {
        std::cerr << "Usage: ./calendar [holidays.csv]\n";
        return 1;
    }
    if (argc == 2) {
        std::string path(argv[1]);
        calendar.receiveFile(path);
    }
    calendar.receiveCommand();
}
