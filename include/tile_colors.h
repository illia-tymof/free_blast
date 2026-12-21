#ifndef TILE_COLORS_H
#define TILE_COLORS_H

#include <array>

#include "rgb_color.h"
#include "tile_color_ids.h"

namespace TileColor
{
    inline constexpr std::array<RgbColor, count> colors {
        []
        {
            std::array<RgbColor, count> colors {};

            colors[static_cast<std::size_t>(TileColorId::red)]     = { 0xFF, 0x00, 0x00 };
            colors[static_cast<std::size_t>(TileColorId::green)]   = { 0x00, 0xFF, 0x00 };
            colors[static_cast<std::size_t>(TileColorId::blue)]    = { 0x00, 0x00, 0xFF };
            colors[static_cast<std::size_t>(TileColorId::yellow)]  = { 0xFF, 0xFF, 0x00 };
            colors[static_cast<std::size_t>(TileColorId::cyan)]    = { 0x00, 0xFF, 0xFF };
            colors[static_cast<std::size_t>(TileColorId::magenta)] = { 0xFF, 0x00, 0xFF };

            return colors;
        }()
    };
}

#endif
