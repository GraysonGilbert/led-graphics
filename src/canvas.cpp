#include "gfx/canvas.hpp"

#include <algorithm>
#include <cstdlib>

namespace gfx {

Canvas::Canvas(std::span<uint8_t> buffer, int width, int height)
    : buffer_{}, width_{0}, height_{0} {
    if (width <= 0 || height <= 0) {
        return;
    }

    const size_t required =
        static_cast<size_t>(width) * static_cast<size_t>(height);
    if (buffer.size() < required) {
        return;
    }

    buffer_ = buffer.first(required);
    width_ = width;
    height_ = height;
}

bool Canvas::inBounds(int x, int y) const {
    return (x >= 0) && (x < width_) && (y >= 0) && (y < height_);
}

void Canvas::clear(uint8_t brightness) {
    std::fill(buffer_.begin(), buffer_.end(), brightness);
}

void Canvas::fadeBy(uint8_t amount) {
    for (uint8_t& px : buffer_) {
        px = (px > amount) ? static_cast<uint8_t>(px - amount) : 0U;
    }
}

void Canvas::setPixel(int x, int y, uint8_t brightness) {
    if (inBounds(x, y)) {
        buffer_[index(x, y)] = brightness;
    }
}

uint8_t Canvas::getPixel(int x, int y) const {
    return inBounds(x, y) ? buffer_[index(x, y)] : 0U;
}

void Canvas::addPixel(int x, int y, uint8_t delta) {
    if (!inBounds(x, y)) {
        return;
    }
    const size_t idx = index(x, y);
    const unsigned int sum = static_cast<unsigned int>(buffer_[idx]) + delta;
    buffer_[idx] = static_cast<uint8_t>(std::min(sum, 255U));
}

void Canvas::blendMax(int x, int y, uint8_t brightness) {
    if (!inBounds(x, y)) {
        return;
    }
    const size_t idx = index(x, y);
    if (brightness > buffer_[idx]) {
        buffer_[idx] = brightness;
    }
}

void Canvas::drawHLine(int x, int y, int length, uint8_t brightness) {
    if (length <= 0 || y < 0 || y >= height_) {
        return;
    }
    const int x_start = std::max(0, x);
    const int x_end = std::min(width_, x + length);
    for (int px = x_start; px < x_end; ++px) {
        buffer_[index(px, y)] = brightness;
    }
}

void Canvas::drawVLine(int x, int y, int length, uint8_t brightness) {
    if (length <= 0 || x < 0 || x >= width_) {
        return;
    }
    const int y_start = std::max(0, y);
    const int y_end = std::min(height_, y + length);
    for (int py = y_start; py < y_end; ++py) {
        buffer_[index(x, py)] = brightness;
    }
}

void Canvas::drawLine(int x0, int y0, int x1, int y1, uint8_t brightness) {
    const int dx = std::abs(x1 - x0);
    const int sx = (x0 < x1) ? 1 : -1;
    const int dy = -std::abs(y1 - y0);
    const int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    for (;;) {
        setPixel(x0, y0, brightness);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        const int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void Canvas::drawRect(int x, int y, int w, int h, uint8_t brightness) {
    if (w <= 0 || h <= 0) {
        return;
    }
    drawHLine(x, y, w, brightness);
    if (h > 1) {
        drawHLine(x, y + h - 1, w, brightness);
    }
    drawVLine(x, y, h, brightness);
    if (w > 1) {
        drawVLine(x + w - 1, y, h, brightness);
    }
}

void Canvas::drawRect(const Rect& rect, uint8_t brightness) {
    drawRect(rect.x, rect.y, rect.w, rect.h, brightness);
}

void Canvas::fillRect(int x, int y, int w, int h, uint8_t brightness) {
    if (w <= 0 || h <= 0) {
        return;
    }
    const int x_start = std::max(0, x);
    const int x_end = std::min(width_, x + w);
    const int y_start = std::max(0, y);
    const int y_end = std::min(height_, y + h);

    for (int py = y_start; py < y_end; ++py) {
        for (int px = x_start; px < x_end; ++px) {
            buffer_[index(px, py)] = brightness;
        }
    }
}

void Canvas::fillRect(const Rect& rect, uint8_t brightness) {
    fillRect(rect.x, rect.y, rect.w, rect.h, brightness);
}

void Canvas::drawCircle(int cx, int cy, int r, uint8_t brightness) {
    if (r < 0) {
        return;
    }
    int x = r;
    int y = 0;
    int err = 1 - x;

    while (x >= y) {
        setPixel(cx + x, cy + y, brightness);
        setPixel(cx + y, cy + x, brightness);
        setPixel(cx - y, cy + x, brightness);
        setPixel(cx - x, cy + y, brightness);
        setPixel(cx - x, cy - y, brightness);
        setPixel(cx - y, cy - x, brightness);
        setPixel(cx + y, cy - x, brightness);
        setPixel(cx + x, cy - y, brightness);
        ++y;
        if (err < 0) {
            err += (2 * y) + 1;
        } else {
            --x;
            err += (2 * (y - x)) + 1;
        }
    }
}

void Canvas::fillCircle(int cx, int cy, int r, uint8_t brightness) {
    if (r < 0) {
        return;
    }
    int x = r;
    int y = 0;
    int err = 1 - x;

    while (x >= y) {
        drawHLine(cx - x, cy + y, (2 * x) + 1, brightness);
        drawHLine(cx - x, cy - y, (2 * x) + 1, brightness);
        drawHLine(cx - y, cy + x, (2 * y) + 1, brightness);
        drawHLine(cx - y, cy - x, (2 * y) + 1, brightness);
        ++y;
        if (err < 0) {
            err += (2 * y) + 1;
        } else {
            --x;
            err += (2 * (y - x)) + 1;
        }
    }
}

}  // namespace gfx