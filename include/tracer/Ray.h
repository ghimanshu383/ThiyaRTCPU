//
// Created by ghima on 14-04-2026.
//

#ifndef THIYA3D_RAY_H
#define THIYA3D_RAY_H

#include "Util.h"
#include "glm.h"

namespace te {
    class Ray {
    private:
        glm::Vec3 m_origin;
        glm::Vec3 m_dir;
        double m_time;
    public:

        Ray(glm::Vec3 origin, glm::Vec3 dir);
        Ray(const glm::Vec3& origin, const glm::Vec3& dir, double time);
        const glm::Vec3 &dir() const { return m_dir; }

        const glm::Vec3 &origin() const { return m_origin; }

        glm::Vec3 at(double t) const;

        const double get_time() const { return m_time; }
    };
}
#endif //THIYA3D_RAY_H
