#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "ArgvParser.h"
#include "Command.h"
#include "../model/Universe.h"

// Управляет программой: запуск, цикл команд, вывод на экран
class Controller {
public:
    bool init(int argc, char* argv[]);  // false - запуск невозможен
    int run();                          // возвращает код завершения

private:
    void fillDefault();
    bool execute(const Command& command);  // false - пора выходить
    void print() const;
    void printHelp() const;

    ArgvParser args;
    Universe universe;
};

#endif
