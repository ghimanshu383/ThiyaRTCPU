//
// Created by ghima on 26-04-2026.
//

#ifndef THIYA3D_TEXTURE_H
#define THIYA3D_TEXTURE_H

#include "glm.h"

namespace te {
    class Texture {
    public:
        ~Texture() = default;

        virtual glm::Vec3 color(double u, double v, const glm::Vec3 &point) = 0;
    };

    class SolidColor : public Texture {
    public:
        explicit SolidColor(const glm::Vec3 &albedo) : m_albedo(albedo) {}

        SolidColor(double r, double g, double b) : m_albedo(glm::Vec3{r, g, b}) {}

        virtual glm::Vec3 color(double u, double v, const glm::Vec3 &point) override {
            return m_albedo;
        }

    private:
        glm::Vec3 m_albedo;
    };
}
#endif //THIYA3D_TEXTURE_H
