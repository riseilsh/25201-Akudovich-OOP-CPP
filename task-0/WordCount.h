#ifndef TASK0_WORDCOUNT_H
#define TASK0_WORDCOUNT_H

#include <map>
#include <string>

using std::map;
using std::string;

class WordCount
{
public:
    WordCount();

    void add(string word);

    map<string, int> getCounts();
    int getTotal();

private:
    map<string, int> counts_; // слово, кол-во появленрия
    int total_;
};

#endif //TASK0_WORDCOUNT_H
