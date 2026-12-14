#include "layout.h"

#include <algorithm>

#include "ui_templates.h"

#include <SDL.h>

Layout::Layout()
{
}

void Layout::setUiUnit()
{
    m_uiUnit = std::min(m_screenW, m_screenH) / 100.0f;
}
void Layout::setGuiScale(float scale) { m_guiScale = scale; }

bool Layout::updateScreenSize(const Graphic::Renderer& renderer)
{
    bool success { true };
    int rendererW {};
    int rendererH {};
    if (SDL_GetRendererOutputSize(renderer.getRenderer(), &rendererW, &rendererH) != 0)
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't get renderer output size. SDL Error: %s", SDL_GetError());
        rendererW = 720;
        rendererH = 1280;
        success = false;
    }
    m_screenW = static_cast<float>(rendererW);
    m_screenH = static_cast<float>(rendererH);

    setUiUnit();

    return success;
}

void Layout::updateElements()
{
    const std::array<UiTemplate, UiElements::templatesCount>& templates { UiElements::templates };
    for (std::size_t i {}; i < UiElements::templatesCount; ++i)
    {
        m_elements[i].x = (templates[i].ax * m_screenW) + (templates[i].offsetX * m_uiUnit * m_guiScale);
        m_elements[i].y = (templates[i].ay * m_screenH) + (templates[i].offsetY * m_uiUnit * m_guiScale);
        m_elements[i].w = templates[i].w * m_uiUnit * m_guiScale;
        m_elements[i].h = templates[i].h * m_uiUnit * m_guiScale;
    }
}

float Layout::getUiUnit() const { return m_uiUnit; }
float Layout::getGuiScale() const { return m_guiScale; }
float Layout::getScreenW() const { return m_screenW; }
float Layout::getScreenH() const { return m_screenH; }
const std::array<UiRect, UiElements::templatesCount>& Layout::getElements() const { return m_elements; }
