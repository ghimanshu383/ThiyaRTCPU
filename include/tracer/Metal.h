//
// Created by ghima on 20-04-2026.
//

#ifndef THIYA3D_METAL_H
#define THIYA3D_METAL_H

#include "Material.h"

namespace te {
    class Metal : public Material {
    private:
        glm::Vec3 m_albedo;
    public:
        explicit Metal(const glm::Vec3 &albedo);

        virtual bool
        scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const override;
    };
}
#endif //THIYA3D_METAL_H
