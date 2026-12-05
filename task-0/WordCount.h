#ifndef TASK0_WORDCOUNT_H
#define TASK0_WORDCOUNT_H

#include <map>
#include <string>

class WordCount
{
public:
    WordCount();

    void add(const std::string& word);

    const std::map<std::string, int>& getCounts() const;
    int getTotal() const;

private:
    std::map<std::string, int> counts_; // слово, кол-во появленрия
    int total_;
};

#endif //TASK0_WORDCOUNT_H
