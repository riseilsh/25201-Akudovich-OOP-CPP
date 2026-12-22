#include "CommandParser.h"
#include <sstream>
#include "ArgvParser.h"

Command CommandParser::parse(const string& line) const {
    std::istringstream stream(line);
    string name;
    string argument;
    string extra;
    stream >> name >> argument >> extra;

    if (name.empty()) return Command(CommandType::Empty);
    if (!extra.empty()) return Command(CommandType::Wrong);

    if (name == "tick" || name == "t") {
        int count = 1;
        if (!argument.empty() && !ArgvParser::toNumber(argument, count)) {
            return Command(CommandType::Wrong);
        }
        return Command(CommandType::Tick, count);
    }
    if (name == "dump" && !argument.empty()) return Command(CommandType::Dump, 1, argument);
    if (name == "help" && argument.empty()) return Command(CommandType::Help);
    if (name == "exit" && argument.empty()) return Command(CommandType::Exit);
    return Command(CommandType::Wrong);
}
