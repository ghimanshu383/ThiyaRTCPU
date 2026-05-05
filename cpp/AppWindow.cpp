//
// Created by ghima on 31-03-2026.
//
#include <algorithm>
#include "AppWindow.h"
#include "Util.h"

namespace te {
    AppWindow::AppWindow() {
        init();
    }

    void AppWindow::init() {
        SDL_Init(SDL_INIT_VIDEO);
        m_window = SDL_CreateWindow("Raster Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_WIDTH,
                                    WIN_HEIGHT, 0);
        m_renderer = SDL_CreateRenderer(m_window, -1, 0);
        m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIN_WIDTH,
                                      WIN_HEIGHT);
        m_testBuffer = new FrameBuffer(WIN_WIDTH, WIN_HEIGHT);
        m_testBuffer->clear();

        // setting up a test triangle
        Vertex a = {
                {-.5f, 0, 5},
                {255,  0, 0, 255}
        };
        Vertex b = {
                {.5f, 0,   5},
                {0,   255, 0, 255}
        };
        Vertex c = {
                {0, 1.f, 5},
                {0, 0,   255, 255}
        };

        glm::Mat4 model = glm::Mat4::identity();
        model = glm::Mat4::scale(model, 2, 1, 1);
        model = glm::Mat4::rotate(model, 0, {0, 0, 1, 0});
        model = glm::Mat4::translate(model, .5f, 0, 0.f);
        // model = glm::Mat4::ortho_projection(model, -5, 5, 5, -5, -5, 5);
        model = glm::Mat4::perspective_projection(model, 45, .1, 100);
        // rasterize(model, a, b, c);
        test_curve();

    }

    void AppWindow::test_curve() {
        Vec2 p0{100, 100};
        Vec2 p1{150, 200};
        Vec2 p2{250, 200};
        Vec2 p3{300, 100};
        draw_line(p0, p1);
        draw_line(p1, p2);
        draw_line(p2, p3);

        draw_brazier_adaptive(p0, p1, p2, p3);

    }

    void AppWindow::update() {
        SDL_Event event;
        while (m_running) {
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) m_running = false;
            }
            SDL_UpdateTexture(m_texture, nullptr, m_testBuffer->get_buffer(), WIN_WIDTH * 4);
            SDL_RenderClear(m_renderer);
            SDL_RenderCopy(m_renderer, m_texture, nullptr, nullptr);
            SDL_RenderPresent(m_renderer);
        }
        m_testBuffer->clean_up();
        delete m_testBuffer;
        m_testBuffer = nullptr;
        SDL_DestroyTexture(m_texture);
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }

    void AppWindow::rasterize(glm::Mat4 model, Vertex a, Vertex b, Vertex c) {
        a.pos = glm::Mat4::mul_mat4_vec3(model, a.pos);
        b.pos = glm::Mat4::mul_mat4_vec3(model, b.pos);
        c.pos = glm::Mat4::mul_mat4_vec3(model, c.pos);

        convert_ndc_window_corr(a.pos);
        convert_ndc_window_corr(b.pos);
        convert_ndc_window_corr(c.pos);
        // getting the total area of the parallelogram
        float area_total_x2 = edge_function(a.pos, b.pos, c.pos);
        if (area_total_x2 == 0) return;
        if (area_total_x2 < 0) {
            std::swap(b, c);
            area_total_x2 = -area_total_x2;
        }
        int start_x, end_x, start_y, end_y;
        get_bounding_values(a.pos, b.pos, c.pos, start_x, end_x, start_y, end_y);
        for (int y = start_y; y < end_y; y++) {
            for (int x = start_x; x < end_x; x++) {
                Vec4 point = {(float) x + .5f, (float) y + .5f};
                float w0 = edge_function(b.pos, c.pos, point);
                float w1 = edge_function(c.pos, a.pos, point);
                float w2 = edge_function(a.pos, b.pos, point);

                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    // calculating the interpolated parameters;
                    float alpha = w0 / area_total_x2;
                    float beta = w1 / area_total_x2;
                    float gama = w2 / area_total_x2;
                    float zVal = alpha * a.pos.z + beta * b.pos.z + gama * c.pos.z;
                    if (zVal < m_testBuffer->get_depth_buffer()[y * WIN_WIDTH + x]) {
                        m_testBuffer->get_depth_buffer()[y * WIN_WIDTH + x] = zVal;
                        float R = alpha * a.color.r + beta * b.color.r + gama * c.color.r;
                        float G = alpha * a.color.g + beta * b.color.g + gama * c.color.g;
                        float B = alpha * a.color.b + beta * b.color.b + gama * c.color.b;
                        m_testBuffer->set_pixel(x, y,
                                                {255, (uint8_t) (B + .5f), (uint8_t) (G + .5f), (uint8_t) (R + .5f)});
                    }
                }
            }
        }
    }

    void AppWindow::draw_line(Vec2 a, Vec2 b) {
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        int steps = std::max(abs(dx), abs(dy));
        float x_inc = dx / steps;
        float y_inc = dy / steps;
        float x = a.x;
        float y = a.y;
        for (int i = 0; i < steps; i++) {
            m_testBuffer->set_pixel((int) x, (int) y, {255, 255, 255, 255});
            x += x_inc;
            y += y_inc;
        }
    }

    void AppWindow::draw_brazier_adaptive(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3) {
        if (flat_enough(p0, p1, p2, p3)) {
            draw_line(p0, p3);
            return;
        }
        BezierControls left{};
        BezierControls right{};
        split_bezier(p0, p1, p2, p3, .5f, left, right);
        draw_brazier_adaptive(left.p0, left.p1, left.p2, left.p3);
        draw_brazier_adaptive(right.p0, right.p1, right.p2, right.p3);
    }


}

