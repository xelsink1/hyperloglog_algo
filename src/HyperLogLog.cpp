//
// Created by Тимур Мазитов on 07.02.2026.
//

#include "HyperLogLog.h"

#include <functional>
#include <unordered_set>

HyperLogLog::HyperLogLog(int b) : b(b) {
    m = 1 << b;
    registers.resize(m, 0);
}

uint8_t HyperLogLog::countLeadingZeros(uint32_t value, int remainingBits) {
    if (value == 0) return remainingBits + 1;

    uint8_t count = 1;
    uint32_t mask = 1u << (remainingBits - 1);

    while ((value & mask) == 0 && count <= remainingBits) {
        count++;
        mask >>= 1;
    }

    return count;
}

void HyperLogLog::add(uint32_t h) {
    uint32_t j = (h >> (32 - b)) & (m - 1);

    uint32_t mask = (1u << (32 - b)) - 1;
    uint32_t w = h & mask;

    uint8_t rho = countLeadingZeros(w, 32 - b);

    if (rho > registers[j]) {
        registers[j] = rho;
    }
}

double HyperLogLog::estimate() const {
    double sum = 0.0;
    int zeroRegisters = 0;

    for (int i = 0; i < m; i++) {
        sum += std::pow(2.0, -static_cast<double>(registers[i]));
        if (registers[i] == 0) {
            zeroRegisters++;
        }
    }

    double alpha;
    if (m == 16) {
        alpha = ALPHA_16;
    } else if (m == 32) {
        alpha = ALPHA_32;
    } else if (m == 64) {
        alpha = ALPHA_64;
    } else {
        alpha = 0.7213 / (1.0 + 1.079 / m);
    }

    double estimate = alpha * m * m / sum;

    if (estimate <= 2.5 * m && zeroRegisters > 0) {
        estimate = m * std::log(static_cast<double>(m) / zeroRegisters);
    }

    const double two_pow_32 = 4294967296.0;
    if (estimate > two_pow_32 / 30.0) {
        estimate = -two_pow_32 * std::log(1.0 - estimate / two_pow_32);
    }

    return estimate;
}

size_t HyperLogLog::exactCount(const std::vector<std::string>& stream) {
    std::unordered_set<std::string> uniqueElements;
    for (const auto& element : stream) {
        uniqueElements.insert(element);
    }
    return uniqueElements.size();
}