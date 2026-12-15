#include <iostream>
#include <stdexcept>

#include "BitArray.h"

int main() {
    BitArray arr(8, 5);
    std::cout << arr.to_string() << std::endl;   // 10100000

    arr.set(1, true);
    std::cout << arr.to_string() << std::endl;   // 11100000

    arr[3] = true;
    std::cout << arr.to_string() << std::endl;   // 11110000

    arr[1] = false;
    std::cout << arr.to_string() << std::endl;   // 10110000

    bool bit = arr[3];
    std::cout << std::boolalpha << bit << std::endl;   // true

    std::cout << "count = " << arr.count() << std::endl;
    std::cout << "<<2: " << (arr << 2).to_string() << std::endl;
    std::cout << ">>1: " << (arr >> 1).to_string() << std::endl;
    std::cout << "~: " << (~arr).to_string() << std::endl;

    arr.push_back(true);
    std::cout << "push_back: " << arr.to_string() << std::endl;

    arr.resize(4);
    std::cout << "resize(4): " << arr.to_string() << std::endl;

    BitArray other(4, 3);
    std::cout << "and: " << (arr & other).to_string() << std::endl;
    std::cout << "or:  " << (arr | other).to_string() << std::endl;
    std::cout << "xor: " << (arr ^ other).to_string() << std::endl;

    try {
        bool x = arr[10];
        std::cout << x << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "error: " << e.what() << std::endl;
    }

    try {
        BitArray big(8);
        arr &= big;
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << std::endl;
    }

    return 0;
}
