//
// Created by ghima on 31-03-2026.
//

#ifndef THIYA3D_FRAMEBUFFER_H
#define THIYA3D_FRAMEBUFFER_H

#include <cstdint>
#include "Util.h"
#include "glm.h"

namespace te {
    class FrameBuffer {
        uint32_t m_width;
        uint32_t m_height;
        uint32_t m_size;
        uint8_t *m_buffer = nullptr;
        uint8_t *m_depth_buffer = nullptr;

        void init();

    public:
        FrameBuffer(uint32_t width, uint32_t height);

        void clean_up();

        void clear();

        void set_pixel(uint32_t x, uint32_t y, RGBA rgba);

        void set_pixel_vec3(uint32_t x, uint32_t y, glm::Vec3 &color);

        FrameBuffer(const FrameBuffer &src) = delete;

        uint8_t *get_buffer() { return m_buffer; }

        uint8_t *get_depth_buffer() { return m_depth_buffer; }

        FrameBuffer &operator=(const FrameBuffer &src) = delete;
    };
}
#endif //THIYA3D_FRAMEBUFFER_H
