#ifndef TASK0_WORDSTATISTICS_H
#define TASK0_WORDSTATISTICS_H

#include <map>
#include <string>
#include <vector>

using std::map;
using std::string;
using std::vector;

struct WordStat
{
    string word;
    int count;
    double percent;
};

class WordStatistics
{
public:
    WordStatistics(); //пустая статистика

    void add(string word);
    int getTotal();
    vector<WordStat> getStats(); //собираем таблицу и возвращаем ее копией

private:
    void sortByCount(vector<WordStat>& stats); //теперь сортирует вектор, переданный по ссылке

    map<string, int> counts_;
    int total_;
};

#endif //TASK0_WORDSTATISTICS_H
