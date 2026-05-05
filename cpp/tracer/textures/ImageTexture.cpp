//
// Created by ghima on 26-04-2026.
//
#include "tracer/textures/ImageTexture.h"

namespace te {
    ImageTexture::ImageTexture(const char *path) {
        loadImageData(path);
    }

    void ImageTexture::loadImageData(const char *path) {
        int channel;
        m_imageData = stbi_load(path, &m_width, &m_height, &channel, STBI_rgb);
        if (m_imageData == nullptr) {
            std::cout << "Failed to load texture " << path << std::endl;
            std::exit(EXIT_FAILURE);
        }
    }

    glm::Vec3 ImageTexture::color(double u, double v, const glm::Vec3 &point) {
        int x = int(u * (m_width - 1));
        int y = int((1-v) * (m_height - 1));
        int pixel = y * (m_width * 3) + x * 3;
        double r = m_imageData[pixel] / 256.f;
        double g = m_imageData[pixel + 1] / 256.f;
        double b = m_imageData[pixel + 2] / 256.f;
        return glm::Vec3{r, g, b};
    }

    ImageTexture::~ImageTexture() {
        stbi_image_free(m_imageData);
        m_imageData = nullptr;
    }
}