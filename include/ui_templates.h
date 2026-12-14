#ifndef UI_TEMPLATES_H
#define UI_TEMPLATES_H

#include <array>

#include "ui_anchors.h"
#include "layout.h"
#include "ui_template_ids.h"


namespace UiElements
{
    inline constexpr std::array<UiTemplate, templatesCount> createRawElements()
    {
        std::array<UiTemplate, templatesCount> elements {};

        elements[static_cast<std::size_t>(UiTemplatesList::game_grid_element)]  = { -45.0f, -45.0f, 90.0f, 90.0f, Anchor::center, Anchor::center };

        return elements;
    }

    inline constexpr std::array<UiTemplate, templatesCount> templates { createRawElements() };
}

#endif
