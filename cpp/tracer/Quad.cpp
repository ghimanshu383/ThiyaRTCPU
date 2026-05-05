//
// Created by ghima on 30-04-2026.
//
#include "tracer/Quad.h"

namespace te {
    Quad::Quad(glm::Vec3 corner, glm::Vec3 uDir, glm::Vec3 vDir, const std::shared_ptr<Material> &mat) : m_corner(
            corner),
                                                                                                         m_u(uDir),
                                                                                                         m_v(vDir),
                                                                                                         m_mat(mat) {
        auto n = glm::Vec3::cross(m_u, m_v);
        m_normal = glm::unit_vector(n);
        m_d_val = glm::Vec3::dot(m_normal, m_corner);
        m_w = n / (glm::Vec3::dot(n, n));
        setup_bounding_box();
    }

    Aabb Quad::bounding_box() const {
        return Aabb();
    }

    bool Quad::hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) {
        // Getting the value for the  hit wit the plane value i.e t
        // the same is derived in the notes.
        double denom = glm::Vec3::dot(m_normal, ray.dir());
        if (fabs(denom) < 1e-8) {
            return false;
        }
        double t = (m_d_val - glm::Vec3::dot(m_normal, ray.origin())) / denom;
        if (!ray_t.constraint(t)) { return false; }
        glm::Vec3 intersection = ray.at(t);
        // check if the ray is intersecting in the bounding values of the quad ( the plane intersected now check the bounding for the quad)
        glm::Vec3 p_vec = intersection - m_corner;
        double beta = glm::Vec3::dot(m_w, glm::Vec3::cross(m_u, p_vec));
        double alpha = glm::Vec3::dot(m_w, glm::Vec3::cross(p_vec, m_v));
        if (!is_interior(alpha, beta, record)) {
            return false;
        }

        record.t = t;
        record.p = intersection;
        record.material = m_mat;
        record.normal = m_normal;
        record.set_face_normal(ray);
        return true;
    }

    void Quad::setup_bounding_box() {
        Aabb diagOne{m_corner, m_corner + m_v + m_u};
        Aabb diagTwo{m_corner + m_v, m_corner + m_u};
        m_box = {diagOne, diagTwo};

    }

    bool Quad::is_interior(double a, double b, Hit_Record &rec) const {
        Interval interval{0, 1};
        if (!interval.constraint(a) || !interval.constraint(b)) return false;
        rec.u = a;
        rec.v = b;
        return true;
    }
}