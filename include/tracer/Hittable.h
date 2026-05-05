//
// Created by ghima on 14-04-2026.
//

#ifndef THIYA3D_HITTABLE_H
#define THIYA3D_HITTABLE_H

#include "glm.h"
#include "Util.h"
#include "Ray.h"
#include "Aabb.h"

namespace te {
    class Material;

    class Hittable;

    struct Hit_Record {
        glm::Vec3 p;
        double u;
        double v;
        glm::Vec3 normal;
        double t;
        bool front_face;
        std::shared_ptr<Material> material;
        std::shared_ptr<Hittable> hittable;

        void set_face_normal(const Ray &ray) {
            // Always pass the normalized normal
            front_face = glm::Vec3::dot(normal, ray.dir()) < 0;
            normal = front_face ? normal : normal * -1;
        }
    };

    class Hittable {
    public:
        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) = 0;

        virtual Aabb bounding_box() const = 0;

        glm::Vec3 get_color(glm::Vec3 &normal) {
            glm::Vec3 r = glm::random_on_hemisphere(normal);
            return r * .5f;
        }
    };
}
#endif //THIYA3D_HITTABLE_H
