//
// Created by ghima on 20-04-2026.
//
#include "tracer/Lambertian.h"

namespace te {
    Lambertian::Lambertian(const glm::Vec3 &albedo) : m_albedo(std::make_shared<SolidColor>(albedo)) {}

    Lambertian::Lambertian(const std::shared_ptr<Texture> &texture) : m_albedo(texture) {};

    bool Lambertian::scatter(const te::Ray &ray_in, const te::Hit_Record &record, glm::Vec3 &attenuation,
                             te::Ray &scattered) const {
        glm::Vec3 scatterDir = glm::random_on_hemisphere(record.normal);
        double time = random_double();
        scattered = Ray(record.p, scatterDir, time);
        attenuation = m_albedo->color(record.u, record.v, record.p);
        return true;
    }
}