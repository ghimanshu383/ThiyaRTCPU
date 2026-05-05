//
// Created by ghima on 01-05-2026.
//
#include "tracer/Translation.h"

namespace te {
    Translate::Translate(  std::shared_ptr<Hittable> subject, const glm::Vec3 &offset) : m_subject(subject),
                                                                                              m_offset(offset) {

    }

    bool Translate::hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) {
        Ray offset_ray = Ray(ray.origin() + m_offset, ray.dir());
        if (!m_subject->hit_object(offset_ray, ray_t, record)) return false;
        record.p = record.p + m_offset;
        return true;
    }

    Aabb Translate::bounding_box() const {
        return (m_subject->bounding_box() + m_offset);
    }
}