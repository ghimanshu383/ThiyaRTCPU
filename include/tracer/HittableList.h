//
// Created by ghima on 15-04-2026.
//
#include "tracer/Hittable.h"
#include <vector>
#include <memory>

#ifndef THIYA3D_HITTABLELIST_H
#define THIYA3D_HITTABLELIST_H
namespace te {
    class HittableList : public Hittable {
        std::vector<std::shared_ptr<Hittable>> m_hit_list;
        Aabb m_bounding_box;
    public:
        void clear();

        void add(const std::shared_ptr<Hittable> &object);

        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) override;

        virtual Aabb bounding_box() const override;

        std::vector<std::shared_ptr<Hittable>>& get_objects() { return m_hit_list; }
    };
}
#endif //THIYA3D_HITTABLELIST_H
