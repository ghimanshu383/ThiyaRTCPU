//
// Created by ghima on 14-04-2026.
//
#include "tracer/Ray.h"

namespace te {
    Ray::Ray(glm::Vec3 origin, glm::Vec3 dir) : Ray(origin, dir, 0) {

    }

    glm::Vec3 Ray::at(double t) const {
        return m_origin + (m_dir * t);
    }

    Ray::Ray(const glm::Vec3 &origin, const glm::Vec3 &dir, double time) : m_origin(origin), m_dir(dir), m_time{time} {

    }

}