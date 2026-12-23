#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "WordStatistics.h"

TEST(WordStatistics, EmptyStatistics)
{
    WordStatistics statistics;

    ASSERT_EQ(statistics.getTotal(), 0);
    ASSERT_EQ(statistics.getStats().size(), 0u);
}

TEST(WordStatistics, CountsRepeatedWords)
{
    WordStatistics statistics;
    statistics.add("a");
    statistics.add("b");
    statistics.add("a");

    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(statistics.getTotal(), 3);
    ASSERT_EQ(stats.size(), 2u);
    ASSERT_EQ(stats[0].word, "a");
    ASSERT_EQ(stats[0].count, 2);
    ASSERT_EQ(stats[1].word, "b");
    ASSERT_EQ(stats[1].count, 1);
}

TEST(WordStatistics, PercentIsCountOverTotal)
{
    WordStatistics statistics;
    statistics.add("a");
    statistics.add("b");
    statistics.add("a");

    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_NEAR(stats[0].percent, 66.67, 0.01);
    ASSERT_NEAR(stats[1].percent, 33.33, 0.01);
}

TEST(WordStatistics, PercentsSumToHundred)
{
    WordStatistics statistics;
    statistics.add("x");
    statistics.add("y");
    statistics.add("z");
    statistics.add("x");
    statistics.add("w");
    statistics.add("x");
    statistics.add("y");

    std::vector<WordStat> stats = statistics.getStats();

    double sum = 0;
    for (int i = 0; i < stats.size(); i++)
    {
        sum += stats[i].percent;
    }
    ASSERT_NEAR(sum, 100.0, 0.000001);
}

TEST(WordStatistics, SortedByCountDescending)
{
    WordStatistics statistics;
    statistics.add("x");
    statistics.add("y");
    statistics.add("y");
    statistics.add("y");
    statistics.add("z");
    statistics.add("z");

    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(stats.size(), 3u);
    ASSERT_EQ(stats[0].word, "y");
    ASSERT_EQ(stats[0].count, 3);
    ASSERT_EQ(stats[1].word, "z");
    ASSERT_EQ(stats[1].count, 2);
    ASSERT_EQ(stats[2].word, "x");
    ASSERT_EQ(stats[2].count, 1);
}

TEST(WordStatistics, EqualCountsGoInAlphabeticalOrder)
{
    WordStatistics statistics;
    statistics.add("banana");
    statistics.add("apple");
    statistics.add("cherry");

    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(stats.size(), 3u);
    ASSERT_EQ(stats[0].word, "apple");
    ASSERT_EQ(stats[1].word, "banana");
    ASSERT_EQ(stats[2].word, "cherry");
}

TEST(WordStatistics, WordsAddedAfterGetStatsAreCounted)
{
    WordStatistics statistics;
    statistics.add("a");
    ASSERT_EQ(statistics.getStats().size(), 1u);

    statistics.add("b");
    statistics.add("a");

    std::vector<WordStat> stats = statistics.getStats();

    ASSERT_EQ(statistics.getTotal(), 3);
    ASSERT_EQ(stats.size(), 2u);
    ASSERT_EQ(stats[0].word, "a");
    ASSERT_EQ(stats[0].count, 2);
}

TEST(WordStatistics, CaseSensitiveWordsAreDifferent)
{
    WordStatistics statistics;
    statistics.add("The");
    statistics.add("the");

    ASSERT_EQ(statistics.getStats().size(), 2u);
}
