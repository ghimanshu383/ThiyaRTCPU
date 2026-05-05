//
// Created by ghima on 31-03-2026.
//

#ifndef THIYA3D_APPWINDOW_H
#define THIYA3D_APPWINDOW_H

#include <SDL.h>
#include "raster/FrameBuffer.h"
#include "glm.h"
#include "tracer/Ray.h"
#include "tracer/Hittable.h"

namespace te {
    class AppWindow {
        bool m_running = true;
        SDL_Window *m_window = nullptr;
        SDL_Renderer *m_renderer = nullptr;
        SDL_Texture *m_texture = nullptr;
        FrameBuffer *m_testBuffer = nullptr;

        void init();

        void rasterize(glm::Mat4 model, Vertex a, Vertex b, Vertex c);

        void test_curve();

        void draw_brazier_adaptive(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3);

        void draw_line(Vec2 a, Vec2 b);


    public:
        AppWindow();

        void update();
    };
}
#endif //THIYA3D_APPWINDOW_H
