#include "Controller.h"
#include <iostream>
#include <vector>
#include "CommandParser.h"
#include "../model/LifeFileReader.h"
#include "../model/LifeFileWriter.h"

bool Controller::init(int argc, char* argv[]) {
    if (!args.parse(argc, argv)) {
        std::cerr << "Error: " << args.getError() << "\n"
                  << "Usage: life [input]\n"
                  << "       life input -i N|--iterations=N -o FILE|--output=FILE\n";
        return false;
    }
    if (args.getInput().empty()) {
        fillDefault();
        return true;
    }
    LifeFileReader reader;
    std::vector<string> warnings;
    string error;
    bool loaded = reader.load(args.getInput(), universe, warnings, error);
    for (const string& warning : warnings) {
        std::cerr << "Warning: " << warning << "\n";
    }
    if (!loaded) std::cerr << "Error: " << error << "\n";
    return loaded;
}

int Controller::run() {
    if (args.isOffline()) {
        universe.tick(args.getIterations());
        LifeFileWriter writer;
        string error;
        if (!writer.save(args.getOutput(), universe, error)) {
            std::cerr << "Error: " << error << "\n";
            return 1;
        }
        return 0;
    }
    printHelp();
    print();
    CommandParser parser;
    string line;
    std::cout << "> ";
    // getline вернёт false в конце ввода (Ctrl+D), тогда тоже выходим
    while (std::getline(std::cin, line)) {
        if (!execute(parser.parse(line))) break;
        std::cout << "> ";
    }
    return 0;
}

// вселенная по умолчанию: планер и мигалка
void Controller::fillDefault() {
    universe.setName("Glider and blinker");
    int cells[8][2] = {{1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}, {20, 10}, {21, 10}, {22, 10}};
    for (int i = 0; i < 8; i++) {
        universe.setAlive(cells[i][0], cells[i][1], true);
    }
}

bool Controller::execute(const Command& command) {
    switch (command.getType()) {
        case CommandType::Tick:
            universe.tick(command.getCount());
            print();
            break;
        case CommandType::Dump: {
            LifeFileWriter writer;
            string error;
            if (writer.save(command.getFileName(), universe, error)) {
                std::cout << "Saved to " << command.getFileName() << "\n";
            } else {
                std::cout << "Error: " << error << "\n";
            }
            break;
        }
        case CommandType::Help:
            printHelp();
            break;
        case CommandType::Exit:
            return false;
        case CommandType::Wrong:
            std::cout << "Wrong command\n";
            printHelp();
            break;
        case CommandType::Empty:
            break;
    }
    return true;
}

void Controller::print() const {
    std::cout << "Name: " << universe.getName() << "\n"
              << "Rule: " << universe.getRule().toString() << "\n"
              << "Iteration: " << universe.getIteration() << "\n";
    string border = "+" + string(universe.getWidth(), '-') + "+\n";
    std::cout << border;
    for (int y = 0; y < universe.getHeight(); y++) {
        std::cout << '|';
        for (int x = 0; x < universe.getWidth(); x++) {
            std::cout << (universe.isAlive(x, y) ? '#' : ' ');
        }
        std::cout << "|\n";
    }
    std::cout << border;
}

void Controller::printHelp() const {
    std::cout << "Commands:\n"
              << "  tick [n], t [n]  - calculate n generations (default 1)\n"
              << "  dump <filename>  - save universe to file\n"
              << "  help             - show this help\n"
              << "  exit             - quit\n";
}
