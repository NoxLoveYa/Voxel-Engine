#pragma once

#include <string>

class Renderer
{
public:
    Renderer() = default;
    ~Renderer() = default;

    void render(const std::string &data);

    const std::string& getRenderedData() const;

private:
    std::string renderedData;
};