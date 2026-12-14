#ifndef UI_TEMPLATE_IDS_H
#define UI_TEMPLATE_IDS_H

#include <cstddef>

enum class UiTemplatesList
{
    game_grid_element,
    total_ui_elements
};

namespace  UiElements
{
    inline constexpr std::size_t templatesCount { static_cast<std::size_t>(UiTemplatesList::total_ui_elements) };
}

#endif
