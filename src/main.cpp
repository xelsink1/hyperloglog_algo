#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

#include "HashFuncGen.h"
#include "RandomStreamGen.h"
#include "HyperLogLog.h"

int main() {
    const int NUM_STREAMS = 10;
    const size_t STREAM_SIZE = 100000;
    const int B = 20;
    const int STEPS = 10;

    std::ofstream output("../results/results.csv");
    output << "stream,step,exact_count,hll_estimate\n";

    for (int stream_id = 0; stream_id < NUM_STREAMS; stream_id++) {
        RandomStreamGen gen(stream_id);
        HashFuncGen hashFuncGen(HashFuncGen::FNV1A);

        auto fullStream = gen.generate_stream(STREAM_SIZE);

        auto parts = RandomStreamGen::split_stream(fullStream, STEPS);

        for (size_t step = 0; step < parts.size(); step++) {
            size_t exact = HyperLogLog::exactCount(parts[step]);

            HyperLogLog hll(B);
            for (const auto& element : parts[step]) {
                hll.add(hashFuncGen(element));
            }
            double estimate = hll.estimate();

            output << stream_id << ","
                   << step + 1 << ","
                   << exact << ","
                   << estimate << "\n";

            std::cout << "Stream " << stream_id
                      << ", Step " << step + 1
                      << ": Exact=" << exact
                      << ", Estimate=" << estimate
                      << ", Error=" << std::abs(exact - estimate) / exact * 100 << "%\n";
        }
    }

    output.close();
    std::cout << "Results saved to results.csv\n";

    return 0;
}