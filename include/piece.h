#ifndef PIECE_H
#define PIECE_H

#include <array>
#include <cstddef>

#include "rgb_color.h"

struct Piece
{
    inline static constexpr int shapeGridSide { 5 };

    std::array<std::uint8_t, 5*5> shape {};
    RgbColor color {};
    int w {};
    int h {};
};

#endif
