//
// Created by ghima on 26-04-2026.
//
#include "tracer/textures/CheckedTexture.h"

namespace te {
    CheckedTexture::CheckedTexture(double scale, const glm::Vec3 &colorOne, const glm::Vec3 &colorTwo) : inv_scale{
            1 / scale} {
        m_even = std::make_shared<SolidColor>(colorOne);
        m_odd = std::make_shared<SolidColor>(colorTwo);
    }

    glm::Vec3 CheckedTexture::color(double u, double v, const glm::Vec3 &point) {
        int xInt = int(std::floor(inv_scale * point.X()));
        int yInt = int(std::floor(inv_scale * point.Y()));
        int zInt = int(std::floor(inv_scale * point.Z()));

        bool isEven = (xInt + yInt + zInt) % 2;
        return isEven ? m_even->color(u, v, point) : m_odd->color(u, v, point);
    }
}