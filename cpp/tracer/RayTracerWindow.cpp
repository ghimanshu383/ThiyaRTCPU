//
// Created by ghima on 13-04-2026.
//
#include "tracer/RayTracerWindow.h"
#include "tracer/Ray.h"
#include "tracer/Sphere.h"
#include "tracer/Lambertian.h"
#include "tracer/Metal.h"
#include "Util.h"
#include "tracer/Quad.h"
#include "tracer/Dielectric.h"
#include "tracer/textures/CheckedTexture.h"
#include "tracer/textures/ImageTexture.h"
#include "tracer/DiffuseLight.h"
#include "tracer/textures/PerlinNoise.h"
#include "tracer/Translation.h"

namespace te {
    RayTracerWindow::RayTracerWindow() {
//        std::shared_ptr<CheckedTexture> checkedTexture = std::make_shared<CheckedTexture>(0.32, glm::Vec3(.2, .3, .1), glm::Vec3(.9, .9, .9));
//        std::shared_ptr<PerlinNoise> perlinNoise = std::make_shared<PerlinNoise>();
//        std::shared_ptr<ImageTexture> earthTexture = std::make_shared<ImageTexture>("D:\\thiya3d\\earthmap.jpg");
//
//        std::shared_ptr<Lambertian> material_ground = std::make_shared<Lambertian>(perlinNoise);
//        std::shared_ptr<Lambertian> material_center = std::make_shared<Lambertian>(earthTexture);
//        std::shared_ptr<Metal> material_left = std::make_shared<Metal>(glm::Vec3{.8, .8, .8});
//        std::shared_ptr<Dielectric> material_dilect = std::make_shared<Dielectric>(1 / 1.5);
//        std::shared_ptr<Dielectric> material_bubble = std::make_shared<Dielectric>(1.5);
//
//        glm::Vec3 testCenter = glm::Vec3{0, 1, 0};
//        std::shared_ptr<Sphere> sphereOne = std::make_shared<Sphere>(testCenter, 1.f, material_center);
//        std::shared_ptr<Sphere> sphereTwo = std::make_shared<Sphere>(glm::Vec3{0, -100.5, -1}, 100.f, material_ground);
//        std::shared_ptr<Sphere> sphereLeft = std::make_shared<Sphere>(glm::Vec3{-3, 0, -1}, .5f, material_dilect);
//        std::shared_ptr<Sphere> sphereBubble = std::make_shared<Sphere>(glm::Vec3{-3, 0, -1}, -.4f, material_dilect);
//        hitObjectList.add(sphereOne);
//        hitObjectList.add(sphereTwo);
//        hitObjectList.add(sphereLeft);
//        hitObjectList.add(sphereBubble);
//        hitObjectList.add(std::make_shared<Sphere>(glm::Vec3(0.f, -10.f, 0.f), 10.f, material_ground));
//        hitObjectList.add(std::make_shared<Sphere>(glm::Vec3(0.f, 10.f, 0.f), 10.f, material_ground));

//          The quad Scene.
        auto left_red = std::make_shared<Lambertian>(glm::Vec3(1.0, 0.2, 0.2));
        auto back_green = std::make_shared<Lambertian>(glm::Vec3(0.2, 1.0, 0.2));
        auto right_blue = std::make_shared<Lambertian>(glm::Vec3(0.2, 0.2, 1.0));
        auto upper_orange = std::make_shared<Lambertian>(glm::Vec3(1.0, 0.5, 0.0));
        auto lower_teal = std::make_shared<Lambertian>(glm::Vec3(0.2, 0.8, 0.8));
        auto white_light = std::make_shared<DiffuseLight>(glm::Vec3{1, 1, 1});

        std::shared_ptr<Quad> red_quad = std::make_shared<Quad>(glm::Vec3(-3, -2, 5), glm::Vec3(0, 0, -4),
                                                                glm::Vec3(0, 4, 0), white_light);
        std::shared_ptr<Quad> green_quad = std::make_shared<Quad>(glm::Vec3(-2, -2, 0), glm::Vec3(4, 0, 0),
                                                                  glm::Vec3(0, 4, 0), back_green);
        std::shared_ptr<Quad> blue_quad = std::make_shared<Quad>(glm::Vec3(3, -2, 1), glm::Vec3(0, 0, 4),
                                                                 glm::Vec3(0, 4, 0), right_blue);
        std::shared_ptr<Quad> orange_quad = std::make_shared<Quad>(glm::Vec3(-2, 3, 1), glm::Vec3(4, 0, 0),
                                                                   glm::Vec3(0, 0, 4), upper_orange);
        std::shared_ptr<Quad> teal_quad = std::make_shared<Quad>(glm::Vec3(-2, -3, 5), glm::Vec3(4, 0, 0),
                                                                 glm::Vec3(0, 0, -4), lower_teal);
        std::shared_ptr<Translate> translate = std::make_shared<Translate>(red_quad, glm::Vec3{0, 0, 2});

        hitObjectList.add(translate);
        hitObjectList.add(green_quad);
        hitObjectList.add(blue_quad);
        hitObjectList.add(orange_quad);
        hitObjectList.add(teal_quad);

//      Adding the cornell box.
//        auto red = std::make_shared<Lambertian>(glm::Vec3(.65, .05, .05));
//        auto white = std::make_shared<Lambertian>(glm::Vec3(.73, .73, .73));
//        auto green = std::make_shared<Lambertian>(glm::Vec3(.12, .45, .15));
//        auto light = std::make_shared<DiffuseLight>(glm::Vec3(15, 15, 15));
//        auto lightQuad = std::make_shared<Quad>(glm::Vec3(343, 554, 332), glm::Vec3(-130,0,0), glm::Vec3(0,0,-105), light);
//
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(555, 0, 0), glm::Vec3(0, 555, 0), glm::Vec3(0, 0, 555), green));
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(0, 0, 0), glm::Vec3(0, 555, 0), glm::Vec3(0, 0, 555), red));
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(343, 554, 332), glm::Vec3(-130,0,0), glm::Vec3(0,0,-105), light));
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(0, 0, 0), glm::Vec3(555, 0, 0), glm::Vec3(0, 0, 555), white));
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(555, 555,555), glm::Vec3(-555, 0, 0), glm::Vec3(0, 0, -555), white));
//        hitObjectList.add(
//                std::make_shared<Quad>(glm::Vec3(0, 0, 555), glm::Vec3(555, 0, 0), glm::Vec3(0, 555, 0), white));

        m_rootNode = std::make_shared<BvhNode>(hitObjectList);
        init();
    }

    void RayTracerWindow::init() {
        SDL_Init(SDL_INIT_VIDEO);
        m_window = SDL_CreateWindow("Tracer Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIN_WIDTH,
                                    WIN_HEIGHT, 0);
        m_renderer = SDL_CreateRenderer(m_window, -1, 0);
        m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIN_WIDTH,
                                      WIN_HEIGHT);
        m_frame_buffer = new FrameBuffer(WIN_WIDTH, WIN_HEIGHT);
        m_frame_buffer->clear();
        setup_camera_viewport();
        update_texture();
    }

    void RayTracerWindow::update() {
        SDL_Event event;
        while (m_running) {
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) {
                    m_running = false;
                }
                SDL_UpdateTexture(m_texture, nullptr, m_frame_buffer->get_buffer(), WIN_WIDTH * 4);
                SDL_RenderClear(m_renderer);
                SDL_RenderCopy(m_renderer, m_texture, nullptr, nullptr);
                SDL_RenderPresent(m_renderer);
            }
        }
        m_frame_buffer->clean_up();
        delete m_frame_buffer;
        m_frame_buffer = nullptr;
        SDL_DestroyTexture(m_texture);
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }

    void RayTracerWindow::update_texture() {
        for (int y = 0; y < WIN_HEIGHT; y++) {
            for (int x = 0; x < WIN_WIDTH; x++) {
                glm::Vec3 color{0, 0, 0};
                for (int i = 0; i < SAMPLES; i++) {
                    glm::Vec3 sample = sample_square();
                    auto pixel_center =
                            m_pixel00Loc + (pixel_u_delta * (sample.X() + x)) + (pixel_v_delta * (sample.Y() + y));
                    glm::Vec3 ray_dir = pixel_center - m_camera_loc;
                    Ray ray{m_camera_loc, ray_dir, random_double()};
                    color += ray_color(ray, 10, *m_rootNode);
                }
                color = color / SAMPLES;
                m_frame_buffer->set_pixel_vec3(x, y, color);
            }
        }
    }

    void RayTracerWindow::setup_camera_viewport() {
        m_camera_loc = {0, 0, 9};
        glm::Vec3 lookAt = glm::Vec3(0, 0, 0);
        glm::Vec3 w_up = glm::Vec3(0, 1, 0);

        double focal = (m_camera_loc - lookAt).length();
        double theta = glm::Mat4::convert_deg_to_radians(90);

        double viewport_height = 2 * focal * std::tan(theta / 2);
        double viewport_width = viewport_height * ((double) WIN_WIDTH / WIN_HEIGHT);


        glm::Vec3 forward = glm::unit_vector(m_camera_loc - lookAt);
        glm::Vec3 right = glm::unit_vector(glm::Vec3::cross(w_up, forward));
        glm::Vec3 up = glm::unit_vector(glm::Vec3::cross(forward, right));

//        glm::Vec3 viewport_u = {viewport_width, 0, 0};
//        glm::Vec3 viewport_v = {0, -viewport_height, 0};
        glm::Vec3 viewport_u = right * viewport_width;
        glm::Vec3 viewport_v = up * -viewport_height;
        pixel_u_delta = viewport_u / WIN_WIDTH;
        pixel_v_delta = viewport_v / WIN_HEIGHT;

        glm::Vec3 viewport_upper_left = m_camera_loc - (forward * focal) - (viewport_u / 2) - (viewport_v / 2);
        m_pixel00Loc = viewport_upper_left + ((pixel_u_delta + pixel_v_delta) * .5f);
    }

    glm::Vec3 RayTracerWindow::ray_color(const Ray &ray, int depth, Hittable &hittable) {
        if (depth <= 0) {
            return glm::Vec3(0, 0, 0);
        }
        Hit_Record record{};
        if (hittable.hit_object(ray, {0.001, INFI}, record)) {
            glm::Vec3 attenuation{};
            Ray scattered{{},
                          {}};
            glm::Vec3 emission = record.material->emission();
            if (record.material->scatter(ray, record, attenuation, scattered)) {
                // The whole world is passed the hittable list as the new ray shall hit all the objects in the scene at it shall hit
                return emission + ray_color(scattered, depth - 1, hittable) * attenuation;
            }
            // if the light source in the scene is found the recurssion ends here
            // the key is the scatter function returns false for the light source that is important
            return emission;
        }
        glm::Vec3 unit_direction = unit_vector(ray.dir());
        auto a = 0.5 * (unit_direction.Y() + 1.0);
        // return (glm::Vec3(1, 1, 1) * (1 - a)) + (glm::Vec3(0.5, 0.7, 1.0) * a);
        return glm::Vec3(0, 0, 0);
    }

    glm::Vec3 RayTracerWindow::sample_square() {
        return glm::Vec3(random_double() - .5f, random_double() - .5f, 0);
    }
}