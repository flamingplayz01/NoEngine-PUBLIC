#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace NoEngine {
    using Vec2 = glm::vec2;
    using Vec3 = glm::vec3;
    using Vec4 = glm::vec4;
    using IVec2 = glm::ivec2; // integer vectors: pixel coords
    using IVec3 = glm::ivec3; // chunk coordinates later
    using DVec3 = glm::dvec3; // double precision: far-away world positions
    using Mat4 = glm::mat4;
    using Quat = glm::quat;

    inline constexpr float Pi = 3.14159265358979323846f;
}