#include <iostream>
#include <list>
#include <string>
#include "FileReader.h"
#include "Parser.h"
#include "WordCount.h"
#include "WordStatistics.h"
#include "CSVWriter.h"

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::cout << "Usage: word_count.exe input.txt output.csv" << std::endl;
        return 1;
    }

    FileReader reader(argv[1]);
    std::list<std::string> lines;
    if (!reader.read(lines))
    {
        std::cout << "Cannot open input file" << std::endl;
        return 1;
    }

    Parser parser;
    WordCount wordCount;

    std::list<std::string>::iterator lineIt;
    for (lineIt = lines.begin(); lineIt != lines.end(); lineIt++)
    {
        std::list<std::string> words = parser.parseLine(*lineIt);

        std::list<std::string>::iterator wordIt;
        for (wordIt = words.begin(); wordIt != words.end(); wordIt++)
        {
            wordCount.add(*wordIt);
        }
    }

    WordStatistics statistics(wordCount);

    CSVWriter writer(argv[2]);
    if (!writer.write(statistics))
    {
        std::cout << "Cannot open output file" << std::endl;
        return 1;
    }

    return 0;
}
