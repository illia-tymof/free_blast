#ifndef UI_TEMPLATE_IDS_H
#define UI_TEMPLATE_IDS_H

#include <cstddef>

enum class UiTemplateId
{
    game_grid_element,
    count
};

namespace  UiElements
{
    inline constexpr std::size_t count { static_cast<std::size_t>(UiTemplateId::count) };
}

#endif
