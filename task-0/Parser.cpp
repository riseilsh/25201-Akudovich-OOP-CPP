#include "Parser.h"

std::list<std::string> Parser::parseLine(const std::string& line) const
{
    std::list<std::string> words;
    std::string word = "";

    for (int i = 0; i < line.length(); i++)
    {
        if (isWordChar(line[i]))
        {
            word = word + line[i];
        }
        else if (word != "")
        {
            words.push_back(toLower(word));
            word = "";
        }
    }

    if (word != "")
    {
        words.push_back(toLower(word));
    }

    return words;
}

bool Parser::isWordChar(char c) const
{
    return (c >= 'a' && c <= 'z')
        || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9')
        || (c < 0);
}

std::string Parser::toLower(std::string word) const
{
    for (int i = 0; i < word.length(); i++)
    {
        unsigned char c = word[i];

        if (c >= 'A' && c <= 'Z')
        {
            word[i] = c + 32;
        }
        else if (c == 0xD0 && i + 1 < word.length())
        {
            unsigned char d = word[i + 1];

            if (d == 0x81)
            {
                word[i] = (char)0xD1;
                word[i + 1] = (char)0x91;
            }
            else if (d >= 0x90 && d <= 0x9F)
            {
                word[i + 1] = d + 0x20;
            }
            else if (d >= 0xA0 && d <= 0xAF)
            {
                word[i] = (char)0xD1;
                word[i + 1] = d - 0x20;
            }
            i++;
        }
        else if (c == 0xD1 && i + 1 < word.length())
        {
            i++;
        }
    }
    return word;
}