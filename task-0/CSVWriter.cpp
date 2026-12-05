#include "CSVWriter.h"
#include <iomanip>

CSVWriter::CSVWriter(string filePath)
    : filePath_(filePath)
{
}

void CSVWriter::open()
{
    file_.open(filePath_);
}

void CSVWriter::write(const WordStatistics& statistics)
{
    if (!file_.is_open())
    {
        return;
    }

    file_ << "Word, Count, Frequency (%)" << std::endl;
    file_ << std::fixed << std::setprecision(2);

    const std::vector<WordStat>& stats = statistics.getStats();
    for (int i = 0; i < stats.size(); i++)
    {
        file_ << stats[i].word << ", "
              << stats[i].count << ", "
              << stats[i].percent << std::endl;
    }
}

void CSVWriter::close()
{
    if (file_.is_open())
    {
        file_.close();
    }
}

bool CSVWriter::isOpen()
{
    return file_.is_open();
}
