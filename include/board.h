#ifndef BOARD_H
#define BOARD_H

#include <array>

#include "piece.h"
#include "tile.h"

class Board
{
public:
    inline static constexpr int w { 8 };
    inline static constexpr int h { 8 };

    Board()
    {
    }

    const std::array<Tile, w*h>& get() const;

    bool canPlace(const Piece& piece, int x, int y) const;
    bool place(const Piece& piece, int x, int y);
    int clearLines();

private:
    std::array<Tile, w*h> m_grid {};
};

#endif
