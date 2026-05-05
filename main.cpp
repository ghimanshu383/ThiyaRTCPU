//
// Created by ghima on 30-03-2026.
//
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include <AppWindow.h>
#include "tracer/RayTracerWindow.h"

int main(int args, char *argv[]) {
    te::RayTracerWindow window{};
    window.update();
    return 0;
}