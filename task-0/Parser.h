#ifndef TASK0_PARSER_H
#define TASK0_PARSER_H

#include <list>
#include <string>

using std::list;
using std::string;

class Parser
{
public:
    list<string> parseLine(string line); //строка -> слова в нижнем

private:
    bool isWordChar(char c);
    string toLower(string word);
};

#endif //TASK0_PARSER_H
