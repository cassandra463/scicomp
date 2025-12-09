#pragma once
#include <vector>
#include <cmath>

inline void step_gpu(std::vector<double> &u_next,
                     std::vector<double> &v_next,
                     const std::vector<double> &c,
                     const std::vector<double> &u,
                     const std::vector<double> &v,
                     std::size_t rows,
                     std::size_t cols,
                     double dt)
{
    const std::size_t n = cols;
    const double inv_dx2 = 1.0; // dx = 1 requirement

    for (std::size_t i = 1; i < rows - 1; i++) {
        for (std::size_t j = 1; j < cols - 1; j++) {
            std::size_t I = i * n + j;

            double Lap = (u[I - 1] + u[I + 1] +
                          u[I - n] + u[I + n] -
                          4*u[I]) * inv_dx2;

            double v_new = v[I] + dt * (Lap - c[I] * v[I]);
            double u_new = u[I] + dt * v_new;

            v_next[I] = v_new;
            u_next[I] = u_new;
        }
    }
}

inline void apply_boundary(std::vector<double> &u,
                           std::vector<double> &v,
                           std::size_t rows,
                           std::size_t cols)
{
    for (std::size_t j = 0; j < cols; j++) {
        u[j] = v[j] = 0.0;
        u[(rows-1)*cols + j] = v[(rows-1)*cols + j] = 0.0;
    }
    for (std::size_t i = 0; i < rows; i++) {
        std::size_t L = i * cols;
        u[L] = v[L] = 0.0;
        u[L + cols - 1] = v[L + cols - 1] = 0.0;
    }
}
