#include "WordStatistics.h"

WordStatistics::WordStatistics(WordCount wordCount)
{
    int total = wordCount.getTotal();
    std::map<std::string, int> counts = wordCount.getCounts();

    std::map<std::string, int>::iterator it;
    for (it = counts.begin(); it != counts.end(); it++)
    {
        WordStat stat;
        stat.word = it->first;
        stat.count = it->second;
        stat.percent = 0;
        if (total > 0)
        {
            stat.percent = stat.count * 100.0 / total;
        }
        stats_.push_back(stat);
    }

    sortByCount();
}

const std::vector<WordStat>& WordStatistics::getStats() const
{
    return stats_;
}

void WordStatistics::sortByCount()
{
    int n = stats_.size();
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (stats_[j].count < stats_[j + 1].count)
            {
                WordStat tmp = stats_[j];
                stats_[j] = stats_[j + 1];
                stats_[j + 1] = tmp;
            }
        }
    }
}
