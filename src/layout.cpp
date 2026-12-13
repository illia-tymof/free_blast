#include "layout.h"

Layout::Layout(float unit, float scale)
    : m_uiUnit { unit }
    , m_guiScale { scale }
{
}

void Layout::setUiUnit(float unit) { m_uiUnit = unit; }
void Layout::setGuiScale(float scale) { m_guiScale = scale; }

bool Layout::updateElements(const std::vector<UiElement>& templates)
{
    /* WARNING: this function does not works yet (lazy dumbass) */
    /* TODO: enum for UI elements */
    for (std::size_t i {}; i < 0; ++i)
    {
        m_elements[i].x = templates[i].x * m_uiUnit * m_guiScale;
        m_elements[i].y = templates[i].y * m_uiUnit * m_guiScale;
        m_elements[i].w = templates[i].w * m_uiUnit * m_guiScale;
        m_elements[i].h = templates[i].h * m_uiUnit * m_guiScale;
    }

    return true;
}

float Layout::getUiUnit() const { return m_uiUnit; }
float Layout::getGuiScale() const { return m_guiScale; }
const std::vector<UiElement>& Layout::getElements() const { return m_elements; }
