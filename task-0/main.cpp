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
    reader.open();
    if (!reader.isOpen())
    {
        std::cout << "Cannot open input file" << std::endl;
        return 1;
    }

    std::list<std::string> lines;
    while (reader.hasNext())
    {
        lines.push_back(reader.next());
    }
    reader.close();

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
    writer.open();
    if (!writer.isOpen())
    {
        std::cout << "Cannot open output file" << std::endl;
        return 1;
    }
    writer.write(statistics);
    writer.close();

    return 0;
}
