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

    Parser parser; //получаем слова
    WordCount wordCount; //счетчик

    std::list<std::string>::iterator lineIt;
    for (lineIt = lines.begin(); lineIt != lines.end(); lineIt++)
    {
        std::list<std::string> words = parser.parseLine(*lineIt); //для строки получаем ее слова

        std::list<std::string>::iterator wordIt;
        for (wordIt = words.begin(); wordIt != words.end(); wordIt++)
        {
            wordCount.add(*wordIt); //заносим слово в счетчик
        }
    }

    WordStatistics statistics(wordCount); //таблица с частотой

    CSVWriter writer(argv[2]); //записываем
    if (!writer.write(statistics))
    {
        std::cout << "Cannot open output file" << std::endl;
        return 1;
    }

    return 0;
}
