#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <cstdint>
#include "binary_io.hpp"

// Correct Phase 8 GPU .wo format:
// rows, cols, dt, t, c[], u[], v[]
inline void read_wo(const std::string &filename,
                    std::size_t &rows,
                    std::size_t &cols,
                    double &t,
                    double &dt,
                    std::vector<double> &c,
                    std::vector<double> &u,
                    std::vector<double> &v)
{
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Failed to open " + filename);

    read_bytes(in, &rows);
    read_bytes(in, &cols);

    // Correct order: dt then t
    read_bytes(in, &dt);
    read_bytes(in, &t);

    std::size_t N = rows * cols;
    c.resize(N);
    u.resize(N);
    v.resize(N);

    // Correct order: c, u, v
    read_bytes(in, c.data(), N);
    read_bytes(in, u.data(), N);
    read_bytes(in, v.data(), N);
}

inline void write_wo(const std::string &filename,
                     std::size_t rows,
                     std::size_t cols,
                     double t,
                     double dt,
                     const std::vector<double> &c,
                     const std::vector<double> &u,
                     const std::vector<double> &v)
{
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Failed to write " + filename);

    std::size_t N = rows * cols;

    write_bytes(out, &rows);
    write_bytes(out, &cols);

    // Correct order: dt then t
    write_bytes(out, &dt);
    write_bytes(out, &t);

    write_bytes(out, c.data(), N);
    write_bytes(out, u.data(), N);
    write_bytes(out, v.data(), N);
}
