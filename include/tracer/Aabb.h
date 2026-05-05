//
// Created by ghima on 25-04-2026.
//

#ifndef THIYA3D_AABB_H
#define THIYA3D_AABB_H

#include "Util.h"
#include "glm.h"
#include "Ray.h"

namespace te {
    class Aabb {
    public:
        Interval m_x, m_y, m_z;

        Aabb() = default;

        Aabb(const Interval &x, const Interval &y, const Interval &z);

        Aabb(const glm::Vec3 &pointOne, const glm::Vec3 &pointTwo);

        Aabb(const Aabb &a, const Aabb &b);

        const Interval &axis_interval(int n) const;

        bool hit(const Ray &ray, Interval ray_t);

        void pad_to_min();

        friend Aabb operator+(const Aabb &aab, const glm::Vec3 &offset) {
            return Aabb{aab.m_x + offset.X(), aab.m_y + offset.Y(), aab.m_z + offset.Z()};
        }

         Aabb &operator=( const Aabb &src)  = default;
    };
}
#endif //THIYA3D_AABB_H
