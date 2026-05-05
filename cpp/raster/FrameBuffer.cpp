//
// Created by ghima on 31-03-2026.
//
#include <cstring>
#include "raster/FrameBuffer.h"

namespace te {
    FrameBuffer::FrameBuffer(uint32_t width, uint32_t height) : m_width{width}, m_height{height} {
        m_size = 4 * m_width * m_height;
        init();
    }

    void FrameBuffer::init() {
        m_buffer = new uint8_t[m_size];
        m_depth_buffer = new uint8_t[m_width * m_height];
        memset(m_buffer, 0, m_size);
        memset(m_depth_buffer, 1, m_width * m_height);
    }

    void FrameBuffer::clear() {
        memset(m_buffer, 0, m_size);
        memset(m_depth_buffer, 1, m_width * m_height);
    }

    void FrameBuffer::clean_up() {
        delete[] m_buffer;
        m_buffer = nullptr;
        delete[] m_depth_buffer;
        m_depth_buffer = nullptr;
    }

    void FrameBuffer::set_pixel(uint32_t x, uint32_t y, RGBA rgba) {
        if (x >= m_width || y >= m_height) {
            return;
        }
        uint32_t pos = y * m_width * 4 + x * 4;
        m_buffer[pos] = rgba.r;
        m_buffer[pos + 1] = rgba.g;
        m_buffer[pos + 2] = rgba.b;
        m_buffer[pos + 3] = rgba.a;
    }

    void FrameBuffer::set_pixel_vec3(uint32_t x, uint32_t y, glm::Vec3 &color) {
        if (x >= m_width || y >= m_height) return;
        uint32_t pos = y * m_width * 4 + x * 4;
        m_buffer[pos] = 255;
        m_buffer[pos + 1] = (uint8_t) clamp(255.999 * color.Z());
        m_buffer[pos + 2] = (uint8_t) clamp(255.999 * color.Y());
        m_buffer[pos + 3] = (uint8_t) clamp(255.999 * color.X());
    }
}