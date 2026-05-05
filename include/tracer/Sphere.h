//
// Created by ghima on 14-04-2026.
//

#ifndef THIYA3D_SPHERE_H
#define THIYA3D_SPHERE_H

#include "tracer/Hittable.h"
#include "Material.h"

namespace te {
    class Sphere : public Hittable {
    private:
        Ray m_center;
        double m_radius;
        std::shared_ptr<Material> m_material;
        Aabb m_bounding_box;
    public:
        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) override;

        Sphere(const glm::Vec3 &center, double radius, const std::shared_ptr<Material> &mat);

        Sphere(const glm::Vec3 &centerOne, const glm::Vec3 &centerTwo, double radius,
               const std::shared_ptr<Material> &mat);
        virtual Aabb bounding_box() const override;
    };
}
#endif //THIYA3D_SPHERE_H
