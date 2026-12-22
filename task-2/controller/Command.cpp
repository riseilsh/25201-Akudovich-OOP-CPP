#include "Command.h"

Command::Command(CommandType type, int count, const string& fileName)
    : type(type), count(count), fileName(fileName) {}

CommandType Command::getType() const { return type; }
int Command::getCount() const { return count; }
string Command::getFileName() const { return fileName; }
