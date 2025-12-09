#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <cstdio>

#include "binary_io_wo.hpp"
#include "gpu_step.hpp"

int main(int argc, char** argv)
{
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " input.wo output.wo\n";
        return 1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];

    std::size_t rows, cols;
    double t, dt;
    std::vector<double> c, u, v;

    // Load .wo correctly: u, v, c order
    read_wo(input_file, rows, cols, t, dt, u, v, c);

    std::size_t N = rows * cols;
    std::vector<double> u_next(N), v_next(N);

    double T_FINAL = 1.0;
    int INTVL = getenv("INTVL") ? atoi(getenv("INTVL")) : -1;

    auto write_chk = [&](double t_now) {
        char fname[64];
        snprintf(fname, sizeof(fname), "chk-%07.2f.wo", t_now);
        write_wo(fname, rows, cols, t_now, dt, u, v, c);
        std::cerr << "[checkpoint] wrote " << fname << " (t=" << t_now << ")\n";
    };

    // Checkpoint at start
    write_chk(t);

    while (t < T_FINAL + 1e-12)
    {
        // Write checkpoint every INTVL seconds
        if (INTVL > 0 && std::fabs(std::fmod(t, INTVL)) < 1e-8)
            write_chk(t);

        // GPU update — correct signature (NO extra argument)
        step_gpu(u_next, v_next, u, v, c, rows, cols, dt);
        apply_boundary(u_next, v_next, rows, cols);

        std::swap(u, u_next);
        std::swap(v, v_next);
        t += dt;
    }

    // Final write
    write_wo(output_file, rows, cols, t, dt, u, v, c);
    write_chk(t);

    return 0;
}
