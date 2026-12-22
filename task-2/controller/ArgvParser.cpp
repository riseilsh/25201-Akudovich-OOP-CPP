#include "ArgvParser.h"
#include <sstream>

bool ArgvParser::toNumber(const string& text, int& result) {
    if (text.empty() || text.find_first_not_of("0123456789") != string::npos) return false;
    std::istringstream stream(text);
    return static_cast<bool>(stream >> result);  // false при переполнении
}

bool ArgvParser::parse(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        string count;
        if (arg == "-i" && i + 1 < argc) {
            count = argv[++i];
        } else if (arg.rfind("--iterations=", 0) == 0) {
            count = arg.substr(13);
        } else if (arg == "-o" && i + 1 < argc) {
            output = argv[++i];
            continue;
        } else if (arg.rfind("--output=", 0) == 0) {
            output = arg.substr(9);
            continue;
        } else if (!arg.empty() && arg[0] != '-' && input.empty()) {
            input = arg;
            continue;
        } else {
            error = "wrong argument: " + arg;
            return false;
        }
        if (!toNumber(count, iterations)) {
            error = "iterations must be a non-negative integer";
            return false;
        }
    }
    bool hasIterations = iterations >= 0;
    if (hasIterations != !output.empty() || (hasIterations && input.empty())) {
        error = "offline mode needs input file, -i and -o together";
        return false;
    }
    return true;
}

bool ArgvParser::isOffline() const { return !output.empty(); }
string ArgvParser::getInput() const { return input; }
string ArgvParser::getOutput() const { return output; }
int ArgvParser::getIterations() const { return iterations; }
string ArgvParser::getError() const { return error; }
