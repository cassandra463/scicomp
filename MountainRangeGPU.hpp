#pragma once
#include <execution>
#include <numeric>
#include <cmath>
#include <vector>
#include <algorithm>
#include "WaveOrthotope.hpp"

class MountainRangeGPU : public WaveOrthotope {
public:
    using WaveOrthotope::WaveOrthotope;

    double step() {
        const size_t R = rows();
        const size_t C = cols();
        const size_t N = R * C;

        double* ud = u.data();
        double* vd = v.data();
        double* lapd = lap.data();

        std::vector<size_t> idx(N);
        std::iota(idx.begin(), idx.end(), 0);

        auto policy = std::execution::par_unseq;
        double local_c  = c;
        double local_dt = dt;
        double local_c2 = c2;

        // Laplacian update
        std::for_each(policy, idx.begin(), idx.end(),
            [ud, lapd, R, C](size_t I) {
                if (I < C || I >= (R-1)*C) return;
                size_t j = I % C;
                if (j == 0 || j == C-1) return;

                lapd[I] = 0.5 * (
                    ud[I - C] + ud[I + C] +
                    ud[I - 1] + ud[I + 1] -
                    4.0 * ud[I]
                );
            });

        // Velocity update
        std::for_each(policy, idx.begin(), idx.end(),
            [vd, lapd, local_c, local_c2, local_dt, R, C](size_t I) {
                if (I < C || I >= (R-1)*C) return;
                size_t j = I % C;
                if (j == 0 || j == C-1) return;

                vd[I] += (local_c2 * lapd[I] - local_c * vd[I]) * local_dt;
            });

        // Displacement update
        std::for_each(policy, idx.begin(), idx.end(),
            [ud, vd, local_dt, R, C](size_t I) {
                if (I < C || I >= (R-1)*C) return;
                size_t j = I % C;
                if (j == 0 || j == C-1) return;

                ud[I] += vd[I] * local_dt;
            });

        t += dt;
        return t;
    }

    double energy() const {
        const size_t R = rows();
        const size_t C = cols();
        const size_t N = R * C;

        const double* ud = u.data();
        const double* vd = v.data();

        std::vector<size_t> idx(N);
        std::iota(idx.begin(), idx.end(), 0);

        auto policy = std::execution::par_unseq;

        return std::transform_reduce(
            policy,
            idx.begin(), idx.end(),
            0.0,
            std::plus<>(),
            [ud, vd, R, C](size_t I) {
                if (I < C || I >= (R-1)*C) return 0.0;
                size_t j = I % C;
                if (j == 0 || j == C-1) return 0.0;

                double kin = 0.5 * vd[I] * vd[I];
                double Ex = 0.25 * (ud[I] - ud[I + 1]) * (ud[I] - ud[I + 1]);
                double Ey = 0.25 * (ud[I] - ud[I - C]) * (ud[I] - ud[I - C]);

                return kin + Ex + Ey;
            });
    }

    // Added so mountainsolve.cpp compiles for GPU mode
    void solve() {
        while (t < 1.0) {
            step();
        }
    }

    double sim_time() const {
        return t;
    }
};
