#pragma once

#include <string>
#include <sstream>

#include "math/vector2.h"
#include "math/vector3.h"

class Renderer
{
public:
    Renderer() = default;
    ~Renderer() = default;

    void render(const std::string &data);

    void render_loop();

    const std::string& getRenderedData() const;

private:
    std::string renderedData;

    Vector2<int> resolution = Vector2<int>(800, 600);
    Vector2<int> viewportSize = Vector2<int>(1920, 1080);

    Vector3<int> backgroundColor = Vector3<int>(255, 255, 255);
};