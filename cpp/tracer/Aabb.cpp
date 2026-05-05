//
// Created by ghima on 25-04-2026.
//
#include "tracer/Aabb.h"

namespace te {
    Aabb::Aabb(const Interval &x, const Interval &y, const Interval &z) : m_x{x}, m_y{y}, m_z(z) {
        pad_to_min();
    }

    Aabb::Aabb(const Aabb &a, const Aabb &b) {
        m_x = Interval(a.m_x, b.m_x);
        m_y = Interval(a.m_y, b.m_y);
        m_z = Interval(a.m_z, b.m_z);
        pad_to_min();
    }

    Aabb::Aabb(const glm::Vec3 &a, const glm::Vec3 &b) {
        m_x = (a.e[0] <= b.e[0]) ? Interval(a.e[0], b.e[0]) : Interval(b.e[0], a.e[0]);
        m_y = (a.e[1] <= b.e[1]) ? Interval(a.e[1], b.e[1]) : Interval(b.e[1], a.e[1]);
        m_z = (a.e[2] <= b.e[2]) ? Interval(a.e[2], b.e[2]) : Interval(b.e[2], a.e[2]);
        pad_to_min();
    }

    bool Aabb::hit(const te::Ray &ray, Interval ray_t) {
        const glm::Vec3 &origin = ray.origin();
        const glm::Vec3 &dir = ray.dir();
        for (int i = 0; i < 3; i++) {
            const Interval inter = axis_interval(i);
            double adiv = 1 / dir.e[i];
            double t0 = (inter.m_min - origin.e[i]) * adiv;
            double t1 = (inter.m_max - origin.e[i]) * adiv;
            if (t0 < t1) {
                if (t0 > ray_t.m_min) ray_t.m_min = t0;
                if (t1 < ray_t.m_max) ray_t.m_max = t1;
            } else {
                if (t1 > ray_t.m_min) ray_t.m_min = t1;
                if (t0 < ray_t.m_max) ray_t.m_max = t0;
            }
            if (ray_t.m_min >= ray_t.m_max) return false;
        }
        return true;
    }

    const Interval &Aabb::axis_interval(int n) const {
        if (n == 1) return m_y;
        if (n == 2) return m_z;
        return m_x;
    }

    void Aabb::pad_to_min() {
        double delta = .0001;
        if (m_x.size() < delta) { m_x.expand(delta); }
        if (m_y.size() < delta) { m_y.expand(delta); }
        if (m_z.size() < delta) { m_z.expand(delta); }
    }
}