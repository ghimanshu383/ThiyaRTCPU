//
// Created by ghima on 01-05-2026.
//
#include "tracer/DiffuseLight.h"

namespace te {
    DiffuseLight::DiffuseLight(const glm::Vec3 &lightColor) : m_light_color{lightColor} {}

    glm::Vec3 DiffuseLight::emission() {
        return m_light_color;
    }
}