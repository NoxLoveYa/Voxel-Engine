#include "render/renderer.h"

void Renderer::render(const std::string &data)
{
    renderedData = data;
}

void Renderer::render_loop(const Camera &camera, const VoxelGrid &world)
{
    const float aspect = static_cast<float>(resolution.x) / static_cast<float>(resolution.y);

    std::ostringstream buffer;
    buffer << "P3\n" << resolution.x << " " << resolution.y << "\n255\n";
    for (int y = 0; y < resolution.y; ++y)
    {
        for (int x = 0; x < resolution.x; ++x)
        {
            // Pixel centre in 0..1.
            const float u = (static_cast<float>(x) + 0.5f) / static_cast<float>(resolution.x);
            const float v = (static_cast<float>(y) + 0.5f) / static_cast<float>(resolution.y);

            const Ray ray = camera.getRay(u, v, aspect);
            const auto hit = traceRay(ray, world);
            const Vec3f linear = hit ? shadeHit(*hit) : skyColor(ray.direction);

            const Vec3i color(linear * 255.0f + Vec3f(0.5f, 0.5f, 0.5f)); // + 0.5 rounds
            buffer << color.x << " " << color.y << " " << color.z << " ";
        }
        buffer << "\n";
    }
    this->render(buffer.str());
}

Vec3f Renderer::skyColor(const Vec3f &direction) const
{
    // direction.y goes from -1 (straight down) to +1 (straight up); map it to 0..1.
    const float t = 0.5f * (direction.y + 1.0f);
    return (1.0f - t) * skyHorizonColor + t * skyZenithColor;
}

Vec3f Renderer::shadeHit(const RayHit &hit) const
{
    // Fixed brightness per face direction: top brightest, bottom darkest.
    float brightness = 1.0f;
    if (hit.normal.y > 0)      brightness = 1.0f;
    else if (hit.normal.y < 0) brightness = 0.5f;
    else if (hit.normal.x != 0) brightness = 0.8f;
    else if (hit.normal.z != 0) brightness = 0.65f;

    return Vec3f(hit.color) / 255.0f * brightness;
}

const std::string &Renderer::getRenderedData() const
{
    return renderedData;
}
