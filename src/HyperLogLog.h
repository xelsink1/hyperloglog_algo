//
// Created by Тимур Мазитов on 07.02.2026.
//

#ifndef A3_HYPERLOGLOG_H
#define A3_HYPERLOGLOG_H

#include <vector>
#include <string>

class HyperLogLog {
public:
    HyperLogLog(int = 13);
    void add(uint32_t);
    double estimate() const;

    static size_t exactCount(const std::vector<std::string>& stream);

private:
    int b;
    int m;
    std::vector<uint8_t> registers;

    static constexpr double ALPHA_16 = 0.673;
    static constexpr double ALPHA_32 = 0.697;
    static constexpr double ALPHA_64 = 0.709;

    static uint8_t countLeadingZeros(uint32_t, int) ;
};

#endif //A3_HYPERLOGLOG_H