//
// Created by ghima on 22-04-2026.
//

#ifndef THIYA3D_DIELECTRIC_H
#define THIYA3D_DIELECTRIC_H

#include <Util.h>
#include "tracer/Material.h"

namespace te {
    class Dielectric : public Material {
    private:
        double m_refIndex;
    public:
        explicit Dielectric(double refIndex);

        virtual bool
        scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const override;
    };
}
#endif //THIYA3D_DIELECTRIC_H
