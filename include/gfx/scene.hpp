#pragma once

#include "gfx/canvas.hpp"
#include "gfx/types.hpp"

namespace gfx {

class IScene {
public:
    virtual ~IScene() = default;

    virtual void reset(int width, int height) = 0;
    virtual void update(float dt_sec, const InputState& input) = 0;
    virtual void render(Canvas& canvas) = 0;
};

}  // namespace gfx