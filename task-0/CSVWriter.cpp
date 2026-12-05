#include "CSVWriter.h"
#include <fstream>
#include <iomanip>

CSVWriter::CSVWriter(const std::string& fileName)
    : fileName_(fileName)
{
}

bool CSVWriter::write(const WordStatistics& statistics) const
{
    std::ofstream fout(fileName_);
    if (!fout.is_open())
    {
        return false;
    }

    fout << "Word, Count, Frequency (%)" << std::endl;
    fout << std::fixed << std::setprecision(2);

    const std::vector<WordStat>& stats = statistics.getStats(); //табличка
    for (int i = 0; i < stats.size(); i++)
    {
        fout << stats[i].word << ", "
             << stats[i].count << ", "
             << stats[i].percent << std::endl;
    }

    return true;
}
