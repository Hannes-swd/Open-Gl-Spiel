#pragma once
#include "Math.h"

class Camera {
public:
    Vec3 position;
    Vec3 target;
    Vec3 up;

    Camera(Vec3 position, Vec3 target, Vec3 up);

    Mat4 getView() const;
};
