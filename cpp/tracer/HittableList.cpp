//
// Created by ghima on 15-04-2026.
//
#include "tracer/HittableList.h"

namespace te {

    void HittableList::clear() {
        m_hit_list.clear();
    }

    void HittableList::add(const std::shared_ptr<Hittable> &object) {
        m_bounding_box = Aabb(m_bounding_box, object->bounding_box());
        m_hit_list.push_back(object);
    }

    bool HittableList::hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) {
        Hit_Record tempRecord {};
        bool isHit = false;
        double closest_so_far = ray_t.m_max;
        for (std::shared_ptr<Hittable> &hittable: m_hit_list) {
            if (hittable->hit_object(ray, Interval(ray_t.m_min,  closest_so_far), tempRecord)) {
                isHit = true;
                closest_so_far = tempRecord.t;
                record = tempRecord;
                record.hittable = hittable;
            }
        }
        return isHit;
    }

    Aabb HittableList::bounding_box() const {
        return m_bounding_box;
    }
}