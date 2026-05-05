//
// Created by ghima on 30-04-2026.
//

#ifndef THIYA3D_QUAD_H
#define THIYA3D_QUAD_H
#include "Util.h"
#include "glm.h"
#include "tracer/Material.h"
namespace te {
    class Quad : public Hittable {
    private:
        glm::Vec3 m_corner;
        glm::Vec3 m_u;
        glm::Vec3 m_v;
        Aabb m_box;
        std::shared_ptr<Material> m_mat;
        glm::Vec3 m_normal {};
        double m_d_val {};
        glm::Vec3 m_w{};
    public:
        Quad(glm::Vec3 corner, glm::Vec3 uDir, glm::Vec3 vDir, const std::shared_ptr<Material>& mat);
        void setup_bounding_box();
        virtual Aabb bounding_box() const override;
        virtual bool hit_object(const Ray &ray, Interval ray_t, Hit_Record &record) override;
        bool is_interior(double a, double b, Hit_Record& rec) const;
    };
}
#endif //THIYA3D_QUAD_H
