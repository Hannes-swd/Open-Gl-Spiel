#pragma once
#include <cmath>

// Minimale 3D-Mathe fuer OpenGL (column-major Matrizen)
// column-major: m[col*4 + row], genau wie OpenGL es erwartet

struct Vec3 { float x, y, z; };

struct Mat4 {
    float m[16];
    Mat4() { for (int i = 0; i < 16; i++) m[i] = 0.0f; }
};

inline Mat4 identity() {
    Mat4 r;
    r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
    return r;
}

// A * B  (B wird zuerst auf den Vertex angewendet)
inline Mat4 multiply(const Mat4& a, const Mat4& b) {
    Mat4 r;
    for (int col = 0; col < 4; col++)
        for (int row = 0; row < 4; row++)
            for (int k = 0; k < 4; k++)
                r.m[col * 4 + row] += a.m[k * 4 + row] * b.m[col * 4 + k];
    return r;
}

// Perspektiv-Projektion: fovRad = Blickwinkel in Bogenmass, z.B. 0.785 = 45 Grad
inline Mat4 perspective(float fovRad, float aspect, float nearZ, float farZ) {
    Mat4 r;
    float f = 1.0f / tanf(fovRad * 0.5f);
    r.m[0]  = f / aspect;
    r.m[5]  = f;
    r.m[10] = (farZ + nearZ) / (nearZ - farZ);
    r.m[11] = -1.0f;
    r.m[14] = (2.0f * farZ * nearZ) / (nearZ - farZ);
    return r;
}

// Hilfsfunktionen fuer lookAt
inline Vec3 sub(Vec3 a, Vec3 b)  { return { a.x-b.x, a.y-b.y, a.z-b.z }; }
inline float dot(Vec3 a, Vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) {
    return { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x };
}
inline Vec3 normalize(Vec3 v) {
    float len = sqrtf(dot(v, v));
    return { v.x/len, v.y/len, v.z/len };
}

// Kamera-Matrix: eye = Position, center = Ziel, up = Oben-Richtung
inline Mat4 lookAt(Vec3 eye, Vec3 center, Vec3 up) {
    Vec3 f = normalize(sub(center, eye));  // forward
    Vec3 s = normalize(cross(f, up));      // right
    Vec3 u = cross(s, f);                  // up (neu berechnet)

    Mat4 r;
    r.m[0]  = s.x;          r.m[1]  = u.x;          r.m[2]  = -f.x;        r.m[3]  = 0;
    r.m[4]  = s.y;          r.m[5]  = u.y;          r.m[6]  = -f.y;        r.m[7]  = 0;
    r.m[8]  = s.z;          r.m[9]  = u.z;          r.m[10] = -f.z;        r.m[11] = 0;
    r.m[12] = -dot(s, eye); r.m[13] = -dot(u, eye); r.m[14] =  dot(f, eye); r.m[15] = 1.0f;
    return r;
}

inline Mat4 rotateY(float a) {
    Mat4 r = identity();
    r.m[0]  =  cosf(a);  // col0, row0
    r.m[2]  = -sinf(a);  // col0, row2
    r.m[8]  =  sinf(a);  // col2, row0
    r.m[10] =  cosf(a);  // col2, row2
    return r;
}

inline Mat4 rotateX(float a) {
    Mat4 r = identity();
    r.m[5]  =  cosf(a);  // col1, row1
    r.m[6]  =  sinf(a);  // col1, row2
    r.m[9]  = -sinf(a);  // col2, row1
    r.m[10] =  cosf(a);  // col2, row2
    return r;
}
