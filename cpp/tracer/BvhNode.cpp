//
// Created by ghima on 25-04-2026.
//
#include "tracer/BvhNode.h"
#include <functional>

namespace te {
    BvhNode::BvhNode(te::HittableList list) : BvhNode(list.get_objects(), 0, list.get_objects().size()) {}

    bool BvhNode::hit_object(const te::Ray &ray, Interval ray_t, te::Hit_Record &record) {
        if (!m_bounding_box.hit(ray, ray_t)) {
            return false;
        }
        bool leftHit = m_left->hit_object(ray, ray_t, record);
        Interval new_t = leftHit ? Interval(ray_t.m_min, record.t) : ray_t;
        bool rightHit = m_right->hit_object(ray, new_t, record);
        return leftHit || rightHit;
    }

    Aabb BvhNode::bounding_box() const {
        return m_bounding_box;
    }

    BvhNode::BvhNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end) {
        int axis = random_int(0, 2);
        std::function<bool(const std::shared_ptr<Hittable> &, const std::shared_ptr<Hittable> &)> comparator =
                axis == 0 ? box_x_compare : axis == 1 ? box_y_compare : box_z_compare;
        size_t span = end - start;
        if (span == 1) {
            m_left = m_right = objects[start];
        } else if (span == 2) {
            m_left = objects[start];
            m_right = objects[start + 1];
        } else {
            // This is the creation of the tree here with recurssion.
            // the values for the node are created and only return when they reach the last end of the actual object
            // i.e is the sphere and each end child node is the actual sphere.. and goes on creating the boxes
            // on top of these spheres
            std::sort(std::begin(objects) + start, std::begin(objects) + end, comparator);
            auto mid = start + (span / 2);
            m_left = std::make_shared<BvhNode>(objects, start, mid);
            m_right = std::make_shared<BvhNode>(objects, mid, end);
        }
        m_bounding_box = Aabb(m_left->bounding_box(), m_right->bounding_box());
    }
}