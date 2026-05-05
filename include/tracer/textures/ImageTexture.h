//
// Created by ghima on 26-04-2026.
//

#ifndef THIYA3D_IMAGETEXTURE_H
#define THIYA3D_IMAGETEXTURE_H
#include "Util.h"
#include "Texture.h"

namespace te {
    class ImageTexture : public Texture {
        std::uint8_t* m_imageData = nullptr;
        int m_width = 0;
        int m_height = 0;
    public:
        explicit ImageTexture(const char* path);
        ~ImageTexture();
        void loadImageData(const char* path);
        virtual glm::Vec3 color(double u, double v, const glm::Vec3 &point) override;
    };
}
#endif //THIYA3D_IMAGETEXTURE_H
