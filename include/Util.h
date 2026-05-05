//
// Created by ghima on 31-03-2026.
//

#ifndef THIYA3D_UTIL_H
#define THIYA3D_UTIL_H

#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>


#include "tracer/stb_image.h"

constexpr int WIN_WIDTH = 800;
constexpr int WIN_HEIGHT = 600;
constexpr double ASPECT_RATIO = (double(WIN_WIDTH) / WIN_HEIGHT);
constexpr double PI = 3.1415926;
constexpr double INFI = std::numeric_limits<double>::infinity();
constexpr int SAMPLES = 4 * 4;


struct Vec2 {
    float x;
    float y;
};
struct BezierControls {
    Vec2 p0;
    Vec2 p1;
    Vec2 p2;
    Vec2 p3;
};
struct Vec4 {
    float x = 1;
    float y = 1;
    float z = 1;
    float w = 1;
};
struct RGBA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
struct Vertex {
    Vec4 pos;
    RGBA color;
};

struct Interval {
    double m_min, m_max;

    Interval() : m_min(INFI), m_max(-INFI) {};

    Interval(double min, double max) : m_min(min), m_max(max) {}

    Interval(const Interval &one, const Interval &two) {
        m_min = one.m_min <= two.m_min ? one.m_min : two.m_min;
        m_max = one.m_max >= two.m_max ? one.m_max : two.m_max;
    }

    friend Interval operator+(const Interval &interval, double val) {
        return Interval{interval.m_min + val, interval.m_max + val};
    }
     Interval& operator=(const Interval& interval)  = default;
    double size() const { return m_max - m_min; };

    bool constraint(double x) {
        return m_min <= x && x <= m_max;
    }

    bool surrounds(double x) {
        return m_min < x && x < m_max;
    }

    void expand(double value) {
        m_min -= value / 2;
        m_max += value / 2;
    }
};

inline float edge_function(const Vec4 &a, const Vec4 &b, const Vec4 &p) {
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

inline void
get_bounding_values(const Vec4 &a, const Vec4 &b, const Vec4 &c, int &start_x, int &end_x, int &start_y, int &end_y) {
    float min_x = std::min({a.x, b.x, c.x});
    float min_y = std::min({a.y, b.y, c.y});
    float max_x = std::max({a.x, b.x, c.x});
    float max_y = std::max({a.y, b.y, c.y});

    start_x = std::max({0.f, min_x});
    end_x = std::min({(float) WIN_WIDTH, max_x});
    start_y = std::max({0.f, min_y});
    end_y = std::min({(float) WIN_HEIGHT, max_y});
}

inline void convert_ndc_window_corr(Vec4 &corr) {
    corr.x = (corr.x + 1.f) * .5f * WIN_WIDTH;
    corr.y = (1.f - corr.y) * .5f * WIN_HEIGHT;
}

inline Vec2 lerp(const Vec2 &a, const Vec2 b, float t) {
    Vec2 vec{};
    vec.x = (1 - t) * a.x + t * b.x;
    vec.y = (1 - t) * a.y + t * b.y;
    return vec;
}

inline Vec2 bezier(BezierControls controls, float t) {
    Vec2 A = lerp(controls.p0, controls.p1, t);
    Vec2 B = lerp(controls.p1, controls.p2, t);
    Vec2 C = lerp(controls.p2, controls.p3, t);

    Vec2 D = lerp(A, B, t);
    Vec2 E = lerp(B, C, t);

    return lerp(D, E, t);
}

inline void split_bezier(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3, float split, BezierControls &left, BezierControls &right) {
    Vec2 A = lerp(p0, p1, split);
    Vec2 B = lerp(p1, p2, split);
    Vec2 C = lerp(p2, p3, split);

    Vec2 D = lerp(A, B, split);
    Vec2 E = lerp(B, C, split);

    Vec2 F = lerp(D, E, split);

    left = {p0, A, D, F};
    right = {F, E, C, p3};
}

inline float dist_float_point_line(Vec2 p, Vec2 a, Vec2 b) {
    float area = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);;
    float len = sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
    return area / len;
}

inline bool flat_enough(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3) {
    float d1 = dist_float_point_line(p1, p0, p3);
    float d2 = dist_float_point_line(p2, p0, p3);
    return (d1 < 1.0f && d2 < 1.0f);
}

inline double clamp(double val) {
    if (val > 255) return 255;
    if (val < 0) return 0;
    return val;
}

inline double random_double() {
    return std::rand() / (RAND_MAX + 1.f);
}

inline double random_number(double min, double max) {
    return min + (max - min) * random_double();
}

inline int random_int(int min, int max) {
    return int(random_number(min, max + 1));
}

#endif //THIYA3D_UTIL_H
