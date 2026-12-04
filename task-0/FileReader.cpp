#include "FileReader.h"
#include <fstream>

FileReader::FileReader(const std::string& fileName)
    : fileName_(fileName)
{
}

bool FileReader::read(std::list<std::string>& lines) const
{
    std::ifstream fin(fileName_);
    if (!fin.is_open())
    {
        return false;
    }

    std::string line;
    while (std::getline(fin, line))
    {
        lines.push_back(line);
    }
    return true;
}