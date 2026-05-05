//
// Created by ghima on 01-05-2026.
//

#ifndef THIYA3D_DIFFUSELIGHT_H
#define THIYA3D_DIFFUSELIGHT_H
#include "tracer/Material.h"
namespace te {
    class DiffuseLight : public Material {
    private:
        glm::Vec3 m_light_color;
    public:
        DiffuseLight(const glm::Vec3& lightColor);
        virtual glm::Vec3 emission() override;

    };
}
#endif //THIYA3D_DIFFUSELIGHT_H
