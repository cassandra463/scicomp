#include "WaveOrthotope.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: ./wo_header file.wo\n";
        return 1;
    }

    try {
        WaveOrthotope w(argv[1]);

        auto R = w.rows();
        auto C = w.cols();

        std::cout << "Size:                " << R << "x" << C << "\n";
        std::cout << "Simulation time:     " << w.time() << "\n";
        std::cout << "Damping coefficient: " << w.c << "\n";
        std::cout << "dt:                  " << w.dt << "\n";
    } catch(const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
