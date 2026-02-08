//
// Created by Тимур Мазитов on 07.02.2026.
//

#include "RandomStreamGen.h"

RandomStreamGen::RandomStreamGen(int seed) : generator(seed),
    char_dist(0, alphabet.size() - 1),
    len_dist(20, 30) {}

std::string RandomStreamGen::generate_string() {
    size_t length = len_dist(generator);
    std::string result;
    result.reserve(length);

    for (size_t i = 0; i < length; i++) {
        result.push_back(alphabet[char_dist(generator)]);
    }

    return result;
}

std::vector<std::string> RandomStreamGen::generate_stream(size_t size) {
    std::vector<std::string> stream;
    stream.reserve(size);

    for (size_t i = 0; i < size; i++) {
        stream.push_back(generate_string());
    }

    return stream;
}

std::vector<std::vector<std::string>> RandomStreamGen::split_stream(
    const std::vector<std::string>& stream, int steps) {

    std::vector<std::vector<std::string>> parts;
    size_t stepSize = stream.size() / steps;

    for (size_t i = 1; i <= steps; i++) {
        size_t end = i * stepSize;
        if (end > stream.size()) end = stream.size();

        std::vector<std::string> part(stream.begin(), stream.begin() + static_cast<long>(end));
        parts.push_back(part);
    }

    return parts;
}