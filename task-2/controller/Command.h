#ifndef COMMAND_H
#define COMMAND_H

#include <string>

using std::string;

enum class CommandType { Tick, Dump, Help, Exit, Empty, Wrong };

// Одна команда пользователя: что сделать и с чем
class Command {
public:
    Command(CommandType type, int count = 1, const string& fileName = "");
    CommandType getType() const;
    int getCount() const;          // для tick
    string getFileName() const;    // для dump

private:
    CommandType type;
    int count;
    string fileName;
};

#endif
