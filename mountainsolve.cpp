#include <iostream>
#include <string>
#include <cstdlib>
#include <chrono>
#include "MountainRange.hpp"

namespace {
    enum class to { stdout, stderr };
    template <to S = to::stdout>
    void print(auto && ...args) {
        if constexpr (S == to::stdout)
            (std::cout << ... << args) << std::endl;
        else
            (std::cerr << ... << args) << std::endl;
    }

    constexpr double E_STOP = 1e-3;

    double parse_interval_env() {
        const char* p = std::getenv("INTVL");
        if (!p) return 0.0;
        return std::strtod(p, nullptr);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        print<to::stderr>("Usage: mountainsolve_serial <infile> <outfile>");
        return 1;
    }

    const char* infile  = argv[1];
    const char* outfile = argv[2];

    MountainRange w(infile);

    double interval = parse_interval_env();
    auto wall0 = std::chrono::steady_clock::now();
    auto last_ckpt = wall0;

    while (w.energy() > E_STOP) {
        w.step();

        if (interval > 0.0) {
            auto now = std::chrono::steady_clock::now();
            double since = std::chrono::duration<double>(now - last_ckpt).count();
            if (since >= interval) {
                w.write(outfile);
                last_ckpt = now;
            }
        }
    }

    w.write(outfile);

    auto wall1 = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(wall1 - wall0).count();

    print("Final simulation time: ", w.time());
    print("Wall clock time: ", elapsed, " seconds");

    return 0;
}
