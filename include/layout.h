#ifndef LAYOUT_H
#define LAYOUT_H

#include <vector>

struct UiElement
{
    float x {};
    float y {};
    float w {};
    float h {};
};

class Layout
{
public:
    Layout(float unit, float scale);

    void setUiUnit(float unit);
    void setGuiScale(float scale);
    bool updateElements(const std::vector<UiElement>& templates);

    float getUiUnit() const;
    float getGuiScale() const;
    const std::vector<UiElement>& getElements() const;

private:
    float m_uiUnit { 1 };
    float m_guiScale { 1 };
    std::vector<UiElement> m_elements {};
};

#endif
