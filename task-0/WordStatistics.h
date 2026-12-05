#ifndef TASK0_WORDSTATISTICS_H
#define TASK0_WORDSTATISTICS_H

#include <string>
#include <vector>
#include "WordCount.h"

struct WordStat
{
    std::string word;
    int count;
    double percent;
};

class WordStatistics
{
public:
    explicit WordStatistics(const WordCount& wordCount); //строим таблицу из счетчиков

    const std::vector<WordStat>& getStats() const;

private:
    void sortByCount();

    std::vector<WordStat> stats_;
};

#endif //TASK0_WORDSTATISTICS_H
