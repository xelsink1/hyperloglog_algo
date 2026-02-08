//
// Created by Тимур Мазитов on 07.02.2026.
//

#ifndef A3_HASHFUNCGEN_H
#define A3_HASHFUNCGEN_H

#include <string>
#include <functional>
#include <vector>

class HashFuncGen {
public:
    enum HashType { POLYNOMIAL, FNV1A };

    HashFuncGen(HashType type = FNV1A, unsigned int seed = 42);

    uint32_t operator()(const std::string& s) const;

private:
    std::function<uint32_t(const std::string&)> hash_func;

    static uint32_t polynomial_hash(const std::string& s,
                                  uint64_t prime = 1e9 + 7, uint64_t base = 131);

    static uint32_t fnv1a_hash(const std::string& s);

    HashType current_type;
};


#endif //A3_HASHFUNCGEN_H