//
// Created by ghima on 13-04-2026.
//

#ifndef THIYA3D_RAYTRACERWINDOW_H
#define THIYA3D_RAYTRACERWINDOW_H

#include <SDL.h>
#include "raster/FrameBuffer.h"
#include "glm.h"
#include "HittableList.h"
#include "tracer/BvhNode.h"
namespace te {
    class RayTracerWindow {
        bool m_running = true;
        SDL_Window *m_window = nullptr;
        SDL_Renderer *m_renderer = nullptr;
        SDL_Texture *m_texture = nullptr;
        FrameBuffer *m_frame_buffer = nullptr;
        glm::Vec3 m_camera_loc;
        glm::Vec3 m_pixel00Loc;
        glm::Vec3 pixel_u_delta;
        glm::Vec3 pixel_v_delta;
        HittableList hitObjectList;
        std::shared_ptr<BvhNode> m_rootNode;

        void init();

        void setup_camera_viewport();

        void update_texture();

        glm::Vec3 ray_color(const Ray &ray, int depth, Hittable &hittable);

        glm::Vec3 sample_square();

    public:
        RayTracerWindow();

        void update();
    };
}
#endif //THIYA3D_RAYTRACERWINDOW_H
