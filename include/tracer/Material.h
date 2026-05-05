//
// Created by ghima on 19-04-2026.
//

#ifndef THIYA3D_MATERIAL_H
#define THIYA3D_MATERIAL_H

#include "tracer/Ray.h"
#include "Hittable.h"

namespace te {
    class Material {
    public:
        virtual ~Material() = default;

        virtual bool
        scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const {
            return false;
        }

        virtual glm::Vec3 emission() {
            return glm::Vec3(0, 0, 0);
        }
    };
}
#endif //THIYA3D_MATERIAL_H
