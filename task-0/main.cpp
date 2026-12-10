#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include "FileReader.h"
#include "Parser.h"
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
    WordStatistics statistics;

    std::list<std::string>::iterator lineIt;
    for (lineIt = lines.begin(); lineIt != lines.end(); lineIt++)
    {
        std::list<std::string> words = parser.parseLine(*lineIt); //для строки получаем ее слова

        std::list<std::string>::iterator wordIt;
        for (wordIt = words.begin(); wordIt != words.end(); wordIt++)
        {
            statistics.add(*wordIt); //заносим слово в счетчик
        }
    }

    CSVWriter writer(argv[2]); //записываем
    writer.open();
    if (!writer.isOpen())
    {
        std::cout << "Cannot open output file" << std::endl;
        return 1;
    }

    std::list<std::string> header;
    header.push_back("Word");
    header.push_back("Count");
    header.push_back("Frequency (%)");
    writer.write(header);

    std::vector<WordStat> stats = statistics.getStats(); //берем готовую таблицу
    for (int i = 0; i < stats.size(); i++)
    {
        std::ostringstream percent;
        percent << std::fixed << std::setprecision(2) << stats[i].percent;

        std::list<std::string> row;
        row.push_back(stats[i].word);
        row.push_back(std::to_string(stats[i].count));
        row.push_back(percent.str());
        writer.write(row);
    }

    writer.close();

    return 0;
}
