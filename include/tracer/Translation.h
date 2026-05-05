//
// Created by ghima on 01-05-2026.
//

#ifndef THIYA3D_TRANSLATION_H
#define THIYA3D_TRANSLATION_H
#include "Util.h"
#include "glm.h"
#include "tracer/Hittable.h"
namespace te {
    class Translate : public Hittable {
    private:
        glm::Vec3 m_offset;
        Aabb m_box;
        std::shared_ptr<Hittable> m_subject;
    public:
        Translate( std::shared_ptr<Hittable> subject, const glm::Vec3& offset);
        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) override;
        virtual Aabb bounding_box() const override;

    };
}
#endif //THIYA3D_TRANSLATION_H
