#include "WordCount.h"

WordCount::WordCount()
    : total_(0)
{
}

void WordCount::add(const std::string& word)
{
    counts_[word]++;
    total_++;
}

const std::map<std::string, int>& WordCount::getCounts() const
{
    return counts_;
}

int WordCount::getTotal() const
{
    return total_;
}
