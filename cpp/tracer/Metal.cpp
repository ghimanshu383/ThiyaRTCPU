//
// Created by ghima on 20-04-2026.
//
#include "tracer/Metal.h"
namespace te {
    Metal::Metal(const glm::Vec3 &albedo) : m_albedo(albedo) {

    }
    bool te::Metal::scatter(const Ray &ray_in, const Hit_Record &record, glm::Vec3 &attenuation, Ray &scattered) const {
        // considering the normal to be the unit vector
        glm::Vec3 reflect = glm::reflect(ray_in.dir(), record.normal);
        double time = random_double();
        scattered = Ray(record.p, reflect, time);
        attenuation = m_albedo;
        return true;
    }
}


