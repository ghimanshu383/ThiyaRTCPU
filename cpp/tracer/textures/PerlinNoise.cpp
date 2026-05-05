//
// Created by ghima on 26-04-2026.
//
#include "tracer/textures/PerlinNoise.h"

namespace te {
    glm::Vec3 PerlinNoise::color(double u, double v, const glm::Vec3 &point) {
        double marble = std::sin(5 * point.Z() + 10 * turbulence(point));
        marble = (marble + 1) * .5f;
        return glm::Vec3(1, 1, 1) * marble;
    }

    double PerlinNoise::noise(const glm::Vec3 &p) {
        int ix = std::floor(p.X());
        int iy = std::floor(p.Y());
        int iz = std::floor(p.Z());

        double u = smooth_step(p.X() - ix);
        double v = smooth_step(p.Y() - iy);
        double w = smooth_step(p.Z() - iz);

        double c000 = value_at(ix, iy, iz);
        double c100 = value_at(ix + 1, iy, iz);
        double c010 = value_at(ix, iy + 1, iz);
        double c110 = value_at(ix + 1, iy + 1, iz);
        double c001 = value_at(ix, iy, iz + 1);
        double c101 = value_at(ix + 1, iy, iz + 1);
        double c011 = value_at(ix, iy + 1, iz + 1);
        double c111 = value_at(ix + 1, iy + 1, iz + 1);

        double x00 = lerp(c000, c100, u);
        double x10 = lerp(c010, c110, u);
        double x01 = lerp(c001, c101, u);
        double x11 = lerp(c011, c111, u);

        double y0 = lerp(x00, x10, v);
        double y1 = lerp(x01, x11, v);

        return lerp(y0, y1, w);
    }

    double PerlinNoise::smooth_step(double t) {
        return (t * t) * (3 - 2 * t);
    }

    double PerlinNoise::lerp(double a, double b, double t) {
        return (a + (b - a) * t);
    }

    double PerlinNoise::value_at(int ix, int iy, int iz) {
        unsigned int n = (unsigned int) (ix * 1619 + iy * 31337 + iz * 6971);
        n = (n << 13) ^ n;
        n = n * (n * n * 15731 + 789221) + 1376312589;
        return (n & 0x7fffffff) / (double) 0x7fffffff;
    }

    double PerlinNoise::turbulence(const glm::Vec3 &p, int depth) {
        double acc = 0;
        double weight = 1;
        glm::Vec3 temp = p;
        for (int i = 0; i < depth; i++) {
            acc += weight * noise(temp);
            weight *= .5f;
            temp *= 2.0f;
        }
        return fabs(acc);
    }
}