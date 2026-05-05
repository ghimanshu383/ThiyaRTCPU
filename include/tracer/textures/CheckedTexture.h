//
// Created by ghima on 26-04-2026.
//

#ifndef THIYA3D_CHECKEDTEXTURE_H
#define THIYA3D_CHECKEDTEXTURE_H

#include "Texture.h"

namespace te {
    class CheckedTexture : public Texture {
    private:
        double inv_scale;
        std::shared_ptr<Texture> m_even;
        std::shared_ptr<Texture> m_odd;
    public:
        CheckedTexture(double scale, const glm::Vec3& colorOne,  const glm::Vec3& colorTwo);
        virtual glm::Vec3 color(double u, double v, const glm::Vec3 &point) override;
    };
}
#endif //THIYA3D_CHECKEDTEXTURE_H
