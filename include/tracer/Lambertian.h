//
// Created by ghima on 20-04-2026.
//

#ifndef THIYA3D_LAMBERTIAN_H
#define THIYA3D_LAMBERTIAN_H

#include "Material.h"
#include "tracer/textures/Texture.h"
namespace te {
    class Lambertian : public Material {
    private:
         std::shared_ptr<Texture> m_albedo;
    public:
        explicit Lambertian(const glm::Vec3 &albedo);
        explicit Lambertian(const std::shared_ptr<Texture> & texture);
        virtual bool
        scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const override;
    };
}
#endif //THIYA3D_LAMBERTIAN_H
