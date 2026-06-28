#include "Camera.h"

Camera::Camera(Vec3 position, Vec3 target, Vec3 up)
    : position(position), target(target), up(up) {}

Mat4 Camera::getView() const {
    return lookAt(position, target, up);
}
