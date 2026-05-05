//
// Created by ghima on 03-04-2026.
//

#ifndef THIYA3D_GLM_H
#define THIYA3D_GLM_H

#include <cmath>
#include <iostream>
#include "Util.h"

namespace glm {
    struct Mat4 {
        float m[16] = {0};

        static Mat4 identity() {
            Mat4 res;
            res.m[0] = 1;
            res.m[5] = 1;
            res.m[10] = 1;
            res.m[15] = 1;
            return res;
        }

        static Mat4 translate(Mat4 &mat, float tx, float ty, float tz) {
            Mat4 m = Mat4::identity();
            m.m[3] = tx;
            m.m[7] = ty;
            m.m[11] = tz;
            return multiply(m, mat);
        }

        static double convert_deg_to_radians(double val) {
            return (val * PI) / 180;
        }

        static Mat4 rotate(Mat4 &mat, float a, Vec4 axis) {
            a = (float) convert_deg_to_radians(a);
            Mat4 rot = Mat4::identity();
            float c = cos(a);
            float s = sin(a);
            if (axis.x == 1) {
                rot.m[5] = c;
                rot.m[6] = -s;
                rot.m[9] = s;
                rot.m[10] = c;
            } else if (axis.y == 1) {
                rot.m[0] = c;
                rot.m[2] = s;
                rot.m[8] = -s;
                rot.m[10] = c;
            } else if (axis.z == 1) {
                rot.m[0] = c;
                rot.m[1] = -s;
                rot.m[4] = s;
                rot.m[5] = c;
            }
            return multiply(rot, mat);
        }

        static Mat4 scale(Mat4 &mat, float sx, float sy, float sz) {
            Mat4 m = Mat4::identity();
            m.m[0] = sx;
            m.m[5] = sy;
            m.m[10] = sz;
            return multiply(m, mat);
        }

        static Vec4 mul_mat4_vec3(Mat4 &mat, Vec4 &vec) {
            float x = mat.m[0] * vec.x + mat.m[1] * vec.y + mat.m[2] * vec.z + mat.m[3] * vec.w;
            float y = mat.m[4] * vec.x + mat.m[5] * vec.y + mat.m[6] * vec.z + mat.m[7] * vec.w;
            float z = mat.m[8] * vec.x + mat.m[9] * vec.y + mat.m[10] * vec.z + mat.m[11] * vec.w;
            float w = mat.m[12] * vec.x + mat.m[13] * vec.y + mat.m[14] * vec.z + mat.m[15] * vec.w;

            return {x / w, y / w, z / w, w};
        }

        static Mat4
        ortho_projection(Mat4 &mat, float left, float right, float top, float bottom, float near, float far) {
            //  The ortho projection we are doing just the rendering inside the cube for such
            // the mapping is ndc where the vulkan corrdinates for the depth are in the range 0 and 1.
            // The clipping for the depth is kept at 1 / (far - near)
            Mat4 m = Mat4::identity();
            m.m[0] = (2 / (right - left)) / ((float) WIN_WIDTH / WIN_HEIGHT);
            m.m[5] = 2 / (top - bottom);
            m.m[10] = 1 / (far - near);
            m.m[3] = -(right + left) / (right - left);
            m.m[7] = -(bottom + top) / (bottom - top);
            m.m[11] = -near / (far - near);

            return multiply(m, mat);
        }

        static Mat4
        perspective_projection(Mat4 &mat, float fov, float near, float far) {
            // The values for the 2 solved values in the Az + b = z2 are (f + n) and -fn in the matrix
            // calculations the scalling comes from the ortho perspective and w divide such that the values for the
            // z is always in the 0 and 1 space
            // the nx / z is also scaled by the ortho matrix scale;
            Mat4 m = Mat4::identity();
            fov = convert_deg_to_radians(fov);
            float tanFov = tan(fov / 2);
            m.m[0] = (1 / tanFov) / ((float) WIN_WIDTH / WIN_HEIGHT);
            m.m[5] = (1 / tanFov);
            m.m[10] = far / (far - near);
            m.m[11] = -(far * near) / (far - near);
            m.m[14] = 1;
            m.m[15] = 0;
            return multiply(m, mat);
        }

        static Mat4 multiply(Mat4 &A, Mat4 &B) {
            Mat4 res = Mat4::identity();
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    res.m[r * 4 + c] = (A.m[r * 4 + 0] * B.m[0 * 4 + c]) +
                                       (A.m[r * 4 + 1] * B.m[1 * 4 + c]) +
                                       (A.m[r * 4 + 2] * B.m[2 * 4 + c]) +
                                       (A.m[r * 4 + 3] * B.m[3 * 4 + c]);
                }
            }
            return res;
        }

    };

    struct Vec3 {
        double e[3];

        Vec3() : e{0, 0, 0} {};

        Vec3(double a, double b, double c) : e{a, b, c} {}

        const double X() const { return e[0]; }

        const double Y() const { return e[1]; }

        const double Z() const { return e[2]; }

        Vec3 operator+=(const Vec3 &src) {
            this->e[0] += src.e[0];
            this->e[1] += src.e[1];
            this->e[2] += src.e[2];
            return *this;
        }

        Vec3 operator*=(double val) {
            this->e[0] *= val;
            this->e[1] *= val;
            this->e[2] *= val;
            return *this;
        }

        Vec3 operator/=(double val) {
            return (*this *= 1 / val);
        }

        double length_squared() const {
            return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
        }

        double length() const {
            return std::sqrt(length_squared());
        }

        friend std::ostream &operator<<(std::ostream &out, const Vec3 &v) {
            return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
        }

        friend Vec3 operator+(const Vec3 &src, const Vec3 &v) {
            return Vec3{src.e[0] + v.e[0], src.e[1] + v.e[1], src.e[2] + v.e[2]};
        }


        friend Vec3 operator*(const Vec3 &src, double val) {
            return Vec3{src.e[0] * val, src.e[1] * val, src.e[2] * val};
        }

        friend Vec3 operator*(const Vec3 &valOne, const Vec3 &valTwo) {
            return Vec3{valOne.e[0] * valTwo.e[0], valOne.e[1] * valTwo.e[1], valOne.e[2] * valTwo.e[2]};
        }

        friend Vec3 operator/(const Vec3 &src, double val) {
            return src * (1 / val);
        }

        friend Vec3 operator-(const Vec3 &src, const Vec3 &v) {
            return Vec3{src.e[0] - v.e[0], src.e[1] - v.e[1], src.e[2] - v.e[2]};
        }

        static double dot(const Vec3 &a, const Vec3 &b) {
            return a.e[0] * b.e[0] + a.e[1] * b.e[1] + a.e[2] * b.e[2];
        }

        static Vec3 cross(const Vec3 &u, const Vec3 &v) {
            return Vec3{u.e[1] * v.e[2] - u.e[2] * v.e[1],
                        u.e[2] * v.e[0] - u.e[0] * v.e[2],
                        u.e[0] * v.e[1] - u.e[1] * v.e[0]};
        }

        static Vec3 random() {
            return Vec3{random_double(), random_double(), random_double()};
        }

        static Vec3 random(double min, double max) {
            return Vec3{random_number(min, max), random_number(min, max), random_number(min, max)};
        }
    };

    inline void write_color(std::ostream &out, Vec3 &color) {
        double r = color.X();
        double g = color.Y();
        double b = color.Z();

        int rbyte = int(255.999 * r);
        int gbyte = int(255.999 * g);
        int bbyte = int(255.999 * b);
        out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
    }

    inline Vec3 unit_vector(Vec3 vec) {
        return vec / vec.length();
    }

    inline Vec3 random_unit_vector() {
        while (true) {
            auto random = Vec3::random(-1, 1);
            auto magSq = random.length_squared();
            if (1e-160 < magSq && magSq <= 1.f) {
                return random / sqrt(magSq);
            }
        }
    }

    inline Vec3 random_on_hemisphere(const Vec3 &normal) {
        Vec3 v = random_unit_vector();
        if (Vec3::dot(normal, v) > 0.f) {
            return v;
        } else {
            return v * -1;
        }
    }

    inline Vec3 reflect(const Vec3 &v, const Vec3 &n) {
        return v - (n * (glm::Vec3::dot(v, n) * 2));
    }

    inline double reflectance(double cosine, double ref_idx) {
        auto r0 = (1 - ref_idx) / (1 + ref_idx);
        r0 = r0 * r0;
        return r0 + (1 - r0) * std::pow((1 - cosine), 5);
    }

    inline Vec3 refract(const Vec3 &r_in, const Vec3 &n, const double refIndex) {
        Vec3 unit_r_in = unit_vector(r_in);
        Vec3 unit_n = n;

        double cos_theta = std::fmin(Vec3::dot(unit_r_in * -1, unit_n), 1.0);
        double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);
        if (refIndex * sin_theta > 1.0) {
            return reflect(unit_r_in, unit_n);
        }
        Vec3 r_prep = (unit_r_in + (unit_n * cos_theta)) * refIndex;
        Vec3 r_parallel = unit_n * -std::sqrt(std::abs(1.0 - r_prep.length_squared()));
        return (r_prep + r_parallel);
    }
    inline void get_sphere_uv_texture(const Vec3& normal, double& u, double& v) {
         auto pitch = std::asin(normal.Y());
         auto yaw = std::atan2(-normal.Z(), normal.X());

         u = (yaw + PI) / (2 *PI);
         v = (pitch + PI/ 2) / PI;
    }

}
#endif //THIYA3D_GLM_H
