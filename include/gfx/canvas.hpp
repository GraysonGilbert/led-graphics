#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

#include "gfx/types.hpp"

namespace gfx {

class Canvas {
public:
    Canvas(std::span<uint8_t> buffer, int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }
    bool inBounds(int x, int y) const;

    void clear(uint8_t brightness = 0);
    void fadeBy(uint8_t amount);

    void setPixel(int x, int y, uint8_t brightness);
    uint8_t getPixel(int x, int y) const;
    void addPixel(int x, int y, uint8_t delta);
    void blendMax(int x, int y, uint8_t brightness);

    void drawHLine(int x, int y, int length, uint8_t brightness);
    void drawVLine(int x, int y, int length, uint8_t brightness);
    void drawLine(int x0, int y0, int x1, int y1, uint8_t brightness);

    void drawRect(int x, int y, int w, int h, uint8_t brightness);
    void drawRect(const Rect& rect, uint8_t brightness);
    void fillRect(int x, int y, int w, int h, uint8_t brightness);
    void fillRect(const Rect& rect, uint8_t brightness);

    void drawCircle(int cx, int cy, int r, uint8_t brightness);
    void fillCircle(int cx, int cy, int r, uint8_t brightness);

private:
    size_t index(int x, int y) const {
        return (static_cast<size_t>(y) * static_cast<size_t>(width_)) +
               static_cast<size_t>(x);
    }

    std::span<uint8_t> buffer_;
    int width_;
    int height_;
};

}  // namespace gfx