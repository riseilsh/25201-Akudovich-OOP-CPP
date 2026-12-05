#include "WordCount.h"

WordCount::WordCount()
    : total_(0)
{
}

void WordCount::add(string word)
{
    counts_[word]++;
    total_++;
}

map<string, int> WordCount::getCounts()
{
    return counts_;
}

int WordCount::getTotal()
{
    return total_;
}
