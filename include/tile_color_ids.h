#ifndef TILE_COLOR_IDS_H
#define TILE_COLOR_IDS_H

#include <cstddef>

enum class TileColorId
{
    red,
    green,
    blue,
    yellow,
    cyan,
    magenta,
    count
};

namespace TileColor
{
    inline constexpr std::size_t count { static_cast<std::size_t>(TileColorId::count) };
}

#endif
