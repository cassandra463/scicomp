#pragma once
#include <omp.h>
#include "WaveOrthotope.hpp"

// MountainRange: Wave solver using OpenMP
class MountainRange : public WaveOrthotope {
public:
    using WaveOrthotope::WaveOrthotope;

    // One timestep update for wave propagation
    double step() {
        const size_t R = rows();
        const size_t C = cols();

        const double* __restrict ud = u.data();
        double* __restrict lapd = lap.data();

        // Laplacian computation
        #pragma omp parallel for
        for (size_t i = 1; i < R - 1; ++i) {
            const size_t im1 = (i - 1) * C;
            const size_t i0  =  i      * C;
            const size_t ip1 = (i + 1) * C;

            #pragma omp simd
            for (size_t j = 1; j < C - 1; ++j) {
                const size_t k = i0 + j;
                lapd[k] = 0.5 * (ud[im1 + j] + ud[ip1 + j] +
                                 ud[i0 + j - 1] + ud[i0 + j + 1] -
                                 4.0 * ud[k]);
            }
        }

        double* __restrict vd = v.data();
        // Velocity update
        #pragma omp parallel for
        for (size_t i = 1; i < R - 1; ++i) {
            const size_t i0 = i * C;
            #pragma omp simd
            for (size_t j = 1; j < C - 1; ++j) {
                const size_t k = i0 + j;
                vd[k] += (c2 * lapd[k] - c * vd[k]) * dt;
            }
        }

        // Displacement update
        double* __restrict udw = u.data();
        #pragma omp parallel for
        for (size_t i = 1; i < R - 1; ++i) {
            const size_t i0 = i * C;
            #pragma omp simd
            for (size_t j = 1; j < C - 1; ++j) {
                const size_t k = i0 + j;
                udw[k] += vd[k] * dt;
            }
        }

        t += dt;
        return t;
    }
};
