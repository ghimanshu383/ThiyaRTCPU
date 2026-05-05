cmake_minimum_required(VERSION 3.23)
project(THIYA3D VERSION 1.0.0)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)

add_executable(${CMAKE_PROJECT_NAME}
        main.cpp
        cpp/raster/FrameBuffer.cpp
        include/raster/FrameBuffer.h
        include/AppWindow.h
        cpp/AppWindow.cpp
        include/Util.h
        include/glm.h
        cpp/tracer/RayTracerWindow.cpp
        include/tracer/RayTracerWindow.h
        include/tracer/Ray.h
        cpp/tracer/Ray.cpp
        include/tracer/Hittable.h
        include/tracer/Sphere.h
        cpp/tracer/Sphere.cpp
        include/tracer/HittableList.h
        cpp/tracer/HittableList.cpp
        include/tracer/Material.h
        include/tracer/Lambertian.h
        cpp/tracer/Lambertian.cpp
        include/tracer/Metal.h
        cpp/tracer/Metal.cpp
        include/tracer/Dielectric.h
        cpp/tracer/Dielectric.cpp
        include/tracer/Aabb.h
        cpp/tracer/Aabb.cpp
        include/tracer/BvhNode.h
        cpp/tracer/BvhNode.cpp
        include/tracer/textures/Texture.h
        include/tracer/textures/CheckedTexture.h
        cpp/tracer/textures/CheckedTexture.cpp
        include/tracer/stb_image.h
        include/tracer/textures/ImageTexture.h
        cpp/tracer/textures/ImageTexture.cpp
        include/tracer/textures/PerlinNoise.h
        cpp/tracer/textures/PerlinNoise.cpp
        include/tracer/Quad.h
        cpp/tracer/Quad.cpp
        include/tracer/DiffuseLight.h
        cpp/tracer/DiffuseLight.cpp
        include/tracer/Translation.h
        cpp/tracer/Translation.cpp
)
target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/ext/sdl/include
)
target_link_libraries(${CMAKE_PROJECT_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/ext/sdl/lib/x64/SDL2.lib
        ${CMAKE_CURRENT_SOURCE_DIR}/ext/sdl/lib/x64/SDL2main.lib
)