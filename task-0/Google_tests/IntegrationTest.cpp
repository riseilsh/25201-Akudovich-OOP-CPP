#include <gtest/gtest.h>
#include <list>
#include <string>
#include <vector>
#include "Parser.h"
#include "WordStatistics.h"

static WordStatistics countWords(std::list<std::string> lines)
{
    Parser parser;
    WordStatistics statistics;

    std::list<std::string>::iterator lineIt;
    for (lineIt = lines.begin(); lineIt != lines.end(); lineIt++)
    {
        std::list<std::string> words = parser.parseLine(*lineIt);

        std::list<std::string>::iterator wordIt;
        for (wordIt = words.begin(); wordIt != words.end(); wordIt++)
        {
            statistics.add(*wordIt);
        }
    }
    return statistics;
}

TEST(Integration, SimpleSentence)
{
    std::list<std::string> lines;
    lines.push_back("The cat and the dog. The end!");

    WordStatistics statistics = countWords(lines);
    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(statistics.getTotal(), 7);
    ASSERT_EQ(stats.size(), 5u);
    ASSERT_EQ(stats[0].word, "the");
    ASSERT_EQ(stats[0].count, 3);
    ASSERT_NEAR(stats[0].percent, 42.86, 0.01);
    ASSERT_EQ(stats[1].word, "and");
    ASSERT_EQ(stats[2].word, "cat");
    ASSERT_EQ(stats[3].word, "dog");
    ASSERT_EQ(stats[4].word, "end");
    ASSERT_NEAR(stats[4].percent, 14.29, 0.01);
}

TEST(Integration, WordsAcrossSeveralLines)
{
    std::list<std::string> lines;
    lines.push_back("Hello, world!");
    lines.push_back("");
    lines.push_back("HELLO again; hello");

    WordStatistics statistics = countWords(lines);
    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(statistics.getTotal(), 5);
    ASSERT_EQ(stats[0].word, "hello");
    ASSERT_EQ(stats[0].count, 3);
    ASSERT_EQ(stats[1].word, "again");
    ASSERT_EQ(stats[2].word, "world");
}

TEST(Integration, RussianWordsDifferentCaseAreOneWord)
{
    std::list<std::string> lines;
    lines.push_back("Кот и пёс, кот и мышь.");
    lines.push_back("КОТ");

    WordStatistics statistics = countWords(lines);
    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(stats[0].word, "кот");
    ASSERT_EQ(stats[0].count, 3);
    ASSERT_EQ(stats[1].word, "и");
    ASSERT_EQ(stats[1].count, 2);
}

TEST(Integration, EmptyInput)
{
    std::list<std::string> lines;

    WordStatistics statistics = countWords(lines);

    ASSERT_EQ(statistics.getTotal(), 0);
    ASSERT_EQ(statistics.getStats().size(), 0u);
}
