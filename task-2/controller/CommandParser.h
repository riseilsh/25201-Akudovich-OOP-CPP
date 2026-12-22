#ifndef COMMANDPARSER_H
#define COMMANDPARSER_H

#include <string>
#include "Command.h"

using std::string;

// Превращает введённую строку в объект Command
class CommandParser {
public:
    Command parse(const string& line) const;
};

#endif
