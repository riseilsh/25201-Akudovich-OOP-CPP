#ifndef TASK0_PARSER_H
#define TASK0_PARSER_H

#include <list>
#include <string>

class Parser
{
public:
    std::list<std::string> parseLine(const std::string& line) const; // берем строку -> в список слов

private:
    bool isWordChar(char c) const;
    std::string toLower(std::string word) const;
};

#endif //TASK0_PARSER_H
