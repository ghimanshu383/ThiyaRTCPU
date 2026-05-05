//
// Created by ghima on 14-04-2026.
//
#include "tracer/Sphere.h"

namespace te {
    bool Sphere::hit_object(const Ray &r, Interval ray_t, Hit_Record &record) {
        glm::Vec3 center = m_center.at(r.get_time());
        glm::Vec3 oc = center - r.origin();
        auto a = glm::Vec3::dot(r.dir(), r.dir());
        auto b = -2.0 * glm::Vec3::dot(r.dir(), oc);
        auto c = glm::Vec3::dot(oc, oc) - m_radius * m_radius;
        auto discriminant = b * b - 4 * a * c;

        if (discriminant < 0) return false;
        auto sqrtDis = std::sqrt(discriminant);
        double root = (-b - sqrtDis) / (2 * a);
        if (!ray_t.surrounds(root)) {
            root = (-b + sqrtDis) / (2 * a);
            if (!ray_t.surrounds(root)) {
                return false;
            }
        }
        record.p = r.at(root);
        record.normal = (record.p - center) / m_radius;
        glm::get_sphere_uv_texture(record.normal, record.u, record.v);
        record.t = root;
        record.material = m_material;
        record.set_face_normal(r);
        return true;
    }

    Sphere::Sphere(const glm::Vec3 &center, double radius, const std::shared_ptr<Material> &material) :
            m_center(center, glm::Vec3{0, 0, 0}),
            m_radius{radius},
            m_material(material) {
        double absRadius = std::abs(radius);
        glm::Vec3 rVec = {absRadius, absRadius, absRadius};
        m_bounding_box = Aabb{center - rVec, center + rVec};
    }

    Sphere::Sphere(const glm::Vec3 &centerOne, const glm::Vec3 &centerTwo, double radius,
                   const std::shared_ptr<Material> &mat) : m_center(centerOne, {centerTwo - centerOne}),
                                                           m_radius{radius}, m_material(mat) {
        double absRadius = std::abs(radius);
        glm::Vec3 rVec = {absRadius, absRadius, absRadius};
        Aabb boxOne = Aabb{m_center.at(0) - rVec, m_center.at(0) + rVec};
        Aabb boxTwo = Aabb{m_center.at(1) - rVec, m_center.at(1) + rVec};
        m_bounding_box = Aabb{boxOne, boxTwo};
    }

    Aabb Sphere::bounding_box() const {
        return m_bounding_box;
    }
}


