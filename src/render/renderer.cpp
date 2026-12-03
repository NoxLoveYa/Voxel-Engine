#include "render/renderer.h"

void Renderer::render(const std::string &data)
{
    renderedData = data;
}

void Renderer::render_loop()
{
    std::ostringstream buffer;
    buffer << "P3\n" << resolution.x << " " << resolution.y << "\n255\n";
    for (int y = 0; y < resolution.y; ++y)
    {
        for (int x = 0; x < resolution.x; ++x)
        {
            buffer << backgroundColor.x << " " << backgroundColor.y << " " << backgroundColor.z << " ";
        }
        buffer << "\n";
    }
    this->render(buffer.str());
}

const std::string &Renderer::getRenderedData() const
{
    return renderedData;
}
