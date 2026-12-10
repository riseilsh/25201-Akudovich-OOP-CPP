#include "WordStatistics.h"

WordStatistics::WordStatistics()
    : total_(0)
{
}

void WordStatistics::add(string word)
{
    counts_[word]++;
    total_++;
}

int WordStatistics::getTotal()
{
    return total_;
}

vector<WordStat> WordStatistics::getStats()
{
    vector<WordStat> stats; //локальная таблица

    map<string, int>::iterator it;//теперь пойдем по собственному словарю counts_
    for (it = counts_.begin(); it != counts_.end(); it++)
    {
        WordStat stat;
        stat.word = it->first;
        stat.count = it->second;
        stat.percent = 0;
        if (total_ > 0)
        {
            stat.percent = stat.count * 100.0 / total_;
        }
        stats.push_back(stat);
    }

    sortByCount(stats);
    return stats;
}

void WordStatistics::sortByCount(vector<WordStat>& stats) //сортируем переданный вектор, а не копию
{
    int n = stats.size();
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (stats[j + 1].count > stats[j].count)
            {
                WordStat tmp = stats[j];
                stats[j] = stats[j + 1];
                stats[j + 1] = tmp;
            }
        }
    }
}
