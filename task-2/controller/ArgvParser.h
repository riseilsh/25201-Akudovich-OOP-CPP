#ifndef ARGVPARSER_H
#define ARGVPARSER_H

#include <string>

using std::string;

// Разбор параметров командной строки
class ArgvParser {
public:
    bool parse(int argc, char* argv[]);
    bool isOffline() const;
    string getInput() const;
    string getOutput() const;
    int getIterations() const;
    string getError() const;

    // строка -> неотрицательное целое (используется и в консоли)
    static bool toNumber(const string& text, int& result);

private:
    string input;
    string output;
    string error;
    int iterations = -1;  // -1 означает "не задано"
};

#endif
