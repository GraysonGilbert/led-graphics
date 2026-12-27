#pragma once

#include <cstdint>

namespace gfx {

struct Vec2f {
    float x = 0.0f;
    float y = 0.0f;
};

struct Vec3f {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Rect {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
};

namespace button {
inline constexpr uint32_t kLeft = 1U << 0U;
inline constexpr uint32_t kRight = 1U << 1U;
inline constexpr uint32_t kUp = 1U << 2U;
inline constexpr uint32_t kDown = 1U << 3U;
inline constexpr uint32_t kActionA = 1U << 4U;
inline constexpr uint32_t kActionB = 1U << 5U;
}  // namespace button

struct InputState {
    uint32_t held_mask = 0;     // Currently held logical buttons
    uint32_t pressed_mask = 0;  // Rising-edge presses for the current tick
    Vec3f accel_mps2{};         // Gravity / tilt vector (optional for non-IMU scenes)

    constexpr bool isHeld(uint32_t mask) const {
        return (held_mask & mask) != 0U;
    }

    constexpr bool isPressed(uint32_t mask) const {
        return (pressed_mask & mask) != 0U;
    }
};

}  // namespace gfx