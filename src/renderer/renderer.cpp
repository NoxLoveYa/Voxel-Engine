#include "renderer.h"

void Renderer::render(const std::string &data)
{
    renderedData = data;
}

const std::string &Renderer::getRenderedData() const
{
    return renderedData;
}
