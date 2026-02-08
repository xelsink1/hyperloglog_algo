//
// Created by Тимур Мазитов on 07.02.2026.
//

#ifndef A3_RANDOMSTREAMGEN_H
#define A3_RANDOMSTREAMGEN_H

#include <string>
#include <vector>
#include <random>

class RandomStreamGen {
public:
    RandomStreamGen(int seed = 42);
    std::string generate_string();
    std::vector<std::string> generate_stream(size_t size);
    static std::vector<std::vector<std::string>> split_stream(
        const std::vector<std::string>& stream,
        int steps = 10);

private:
    const std::string alphabet ="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

    std::mt19937 generator;
    std::uniform_int_distribution<size_t> char_dist;
    std::uniform_int_distribution<size_t> len_dist;
};

#endif //A3_RANDOMSTREAMGEN_H