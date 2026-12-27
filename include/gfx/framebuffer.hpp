#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "gfx/canvas.hpp"

namespace gfx {

template <size_t Width, size_t Height>
class Framebuffer {
public:
    static_assert(Width > 0 && Height > 0, "Framebuffer dimensions must be non-zero");

    static constexpr size_t kWidth = Width;
    static constexpr size_t kHeight = Height;
    static constexpr size_t kNumPixels = Width * Height;

    Canvas canvas() {
        return Canvas(pixels_, static_cast<int>(Width), static_cast<int>(Height));
    }

    std::span<const uint8_t, kNumPixels> pixels() const { return pixels_; }
    std::span<uint8_t, kNumPixels> pixels() { return pixels_; }

    void clear(uint8_t brightness = 0) { pixels_.fill(brightness); }

private:
    std::array<uint8_t, kNumPixels> pixels_{};
};

}  // namespace gfx