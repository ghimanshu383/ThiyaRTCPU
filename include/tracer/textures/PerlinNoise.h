//
// Created by ghima on 26-04-2026.
//

#ifndef THIYA3D_PERLINNOISE_H
#define THIYA3D_PERLINNOISE_H
#include "Util.h"
#include "glm.h"
#include "tracer/textures/Texture.h"
namespace te {
    class PerlinNoise : public Texture {
    public:
        virtual glm::Vec3 color(double u, double v, const glm::Vec3 &point) override;
        double noise(const glm::Vec3& p);
        double smooth_step(double t);
        double lerp(double a, double b, double t);
        double value_at(int ix, int iy, int iz);
        double turbulence(const glm::Vec3& p, int depth = 7);
    };
}
#endif //THIYA3D_PERLINNOISE_H
