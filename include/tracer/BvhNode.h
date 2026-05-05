//
// Created by ghima on 25-04-2026.
//

#ifndef THIYA3D_BVHNODE_H
#define THIYA3D_BVHNODE_H

#include "Util.h"
#include "Hittable.h"
#include <memory>
#include "HittableList.h"

namespace te {
    class BvhNode : public Hittable {
    private:
        std::shared_ptr<Hittable> m_left;
        std::shared_ptr<Hittable> m_right;
        Aabb m_bounding_box;
    public:
        BvhNode(HittableList list);

        BvhNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end);

        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) override;

        virtual Aabb bounding_box() const override;

        static bool box_compare(const std::shared_ptr<Hittable> &a, const std::shared_ptr<Hittable> &b, int axis) {
            auto a_axis_interval = a->bounding_box().axis_interval(axis);
            auto b_axis_interval = b->bounding_box().axis_interval(axis);
            return a_axis_interval.m_min < b_axis_interval.m_min;
        }

        static bool box_x_compare(const std::shared_ptr<Hittable> &a, const std::shared_ptr<Hittable> &b) {
            return box_compare(a, b, 0);
        }

        static bool box_y_compare(const std::shared_ptr<Hittable> &a, const std::shared_ptr<Hittable> &b) {
            return box_compare(a, b, 1);
        }

        static bool box_z_compare(const std::shared_ptr<Hittable> &a, const std::shared_ptr<Hittable> &b) {
            return box_compare(a, b, 2);
        }
    };
}
#endif //THIYA3D_BVHNODE_H
