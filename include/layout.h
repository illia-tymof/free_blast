#ifndef LAYOUT_H
#define LAYOUT_H

#include <array>

#include "ui_template_ids.h"

#include "renderer.h"

struct UiTemplate
{
    float offsetX {};
    float offsetY {};
    float w {};
    float h {};

    float ax {};
    float ay {};
};

struct UiRect
{
    float x {};
    float y {};
    float w {};
    float h {};
};

class Layout
{
public:
    Layout();

    void setGuiScale(float scale);
    bool updateScreenSize(const Graphic::Renderer& renderer);
    void updateElements();

    float getUiUnit() const;
    float getGuiScale() const;
    float getScreenW() const;
    float getScreenH() const;
    const std::array<UiRect, static_cast<std::size_t>(UiElements::templatesCount)>& getElements() const;

private:
    void setUiUnit();

    float m_uiUnit { 1.0f };
    float m_guiScale { 1.0f };
    float m_screenW {};
    float m_screenH {};
    std::array<UiRect, static_cast<std::size_t>(UiElements::templatesCount)> m_elements {};
};

#endif
