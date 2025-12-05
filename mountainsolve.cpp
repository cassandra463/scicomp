#include <iostream>
#include <string>
#ifdef MPI_VERSION
#include <mpl/mpl.hpp>
#endif

#if defined(USE_GPU)
#include "MountainRangeGPU.hpp"
using Solver = MountainRangeGPU;
#elif defined(USE_OPENMP)
#include "MountainRange.hpp"
using Solver = MountainRange;
#elif defined(USE_THREAD)
#include "MountainRangeThreaded.hpp"
using Solver = MountainRangeThreaded;
#elif defined(USE_MPI)
#include "MountainRangeMPI.hpp"
using Solver = MountainRangeMPI;
#else
#include "MountainRange.hpp"
using Solver = MountainRange;
#endif

namespace {
    enum class to { stdout, stderr };
    template <to S=to::stdout>
    void print(auto && ...args) {
#ifdef MPI_VERSION
        if (mpl::environment::comm_world().rank() > 0) return;
#endif
        if constexpr (S==to::stdout) {
            (std::cout << ... << args) << std::endl;
        } else {
            (std::cerr << ... << args) << std::endl;
        }
    }

    [[maybe_unused]] static double parse_interval_env() {
        const char* s = std::getenv("INTVL");
        if (!s || !*s) return -1.0;
        double v = std::atof(s);
        return (v > 0.0 ? v : -1.0);
    }
}

int main(int argc, char **argv) {
    auto help = [=](){
        print("Usage: ", argv[0], " infile outfile");

#if defined(USE_GPU)
        print("Solving 2D wave equation on GPU using WaveOrthotope (.wo files)");
#else
        print("Solving mountain range equation (.mr files)");
#endif
        print("`", argv[0], " --help` prints this message.");
    };

    if (argc > 1 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
        help();
        return 0;
    }
    if (argc != 3) {
        print<to::stderr>("Exactly two arguments must be supplied.");
        help();
        return 2;
    }

    auto infile = argv[1];
    auto outfile = argv[2];

    try {
        Solver w(infile);
        print("Read input file: ", infile);

#if defined(USE_GPU)
        // ENERGY_ONLY works ONLY in GPU case
        if (std::getenv("ENERGY_ONLY")) {
            print("Total Energy: ", w.energy());
            return 0;
        }
#endif

#if defined(USE_GPU)
        double intvl = parse_interval_env();
        double next_chk = (intvl > 0.0 ? intvl : 1e300);

        while (w.time() < 1.0) {
            w.step();
            if (w.time() >= next_chk) {
                auto name = make_checkpoint_name(w.time());
                w.write(name.c_str());
                print("Checkpoint: ", name);
                next_chk += intvl;
            }
        }
        print("Solved on GPU. Final sim time: ", w.time());
#else
        w.solve();
        print("Solved on CPU. Final sim time: ", w.sim_time());
#endif

        w.write(outfile);
        print("Wrote output file: ", outfile);
        return 0;

    } catch(const std::exception &e) {
        print<to::stderr>("Error: ", e.what());
        return 1;
    }
}
