//
// Created by Тимур Мазитов on 07.02.2026.
//

#include "HashFuncGen.h"

#include <string>
#include <functional>
#include <random>

uint32_t HashFuncGen::polynomial_hash(const std::string& s, uint64_t prime, uint64_t base) {
    uint64_t hash = 0;
    for (char c : s) {
        hash = (hash * base + static_cast<uint8_t>(c)) % prime;
    }
    return hash;
}

uint32_t HashFuncGen::fnv1a_hash(const std::string& s) {
    const uint32_t FNV_prime = 16777619;
    uint32_t hash = 2166136261;

    for (char c : s) {
        hash ^= static_cast<uint8_t>(c);
        hash *= FNV_prime;
    }
    return hash;
}

uint32_t HashFuncGen::operator()(const std::string& s) const {
    return hash_func(s);
}

HashFuncGen::HashFuncGen(HashType type, unsigned int seed) : current_type(type) {
    std::mt19937 rng(seed);
    uint32_t basis = 131 + rng() % 100;
    uint32_t prime = 1e9 + 7;

    if (type == POLYNOMIAL) {
        hash_func = [basis, prime](const std::string& s) {
            return polynomial_hash(s, prime, basis);
        };
    } else {
        hash_func = [](const std::string& s) {
            return fnv1a_hash(s);
        };
    }
}
