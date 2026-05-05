//
// Created by ghima on 22-04-2026.
//
#include "tracer/Dielectric.h"

namespace te {
    Dielectric::Dielectric(double refIndex) : m_refIndex{refIndex} {

    }

    bool
    Dielectric::scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const {
        attenuation = glm::Vec3{1, 1, 1};
        double ri = record.front_face ? m_refIndex : (1 / m_refIndex);
        glm::Vec3 refract = glm::refract(ray_in.dir(), record.normal, ri);
        double time = random_double();
        scattered = Ray(record.p, refract, time);
        return true;
    }
}