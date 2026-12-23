#include "board.h"

#include <algorithm>
#include <vector>

const std::array<Tile, Board::w*Board::h>& Board::get() const
{
    return m_grid;
}

bool Board::canPlace(const Piece& piece, int x, int y) const
{
    bool allowed { true };

    if (x < 0 || y < 0 || (x + piece.w) > w || (y + piece.h) > h)
    {
        allowed = false;
    }

    else
    {
        for (int py {}; py < Piece::shapeGridSide; ++py)
        {
            for (int px {}; px < Piece::shapeGridSide; ++px)
            {
                if (x + px >= w || y + py >= h)
                {
                    continue;
                }

                if (piece.shape[px + (py * Piece::shapeGridSide)] != 0 && !m_grid[(x + px) + ((y + py) * w)].isEmpty)
                {
                    allowed = false;
                    break;
                }
            }
            if (!allowed)
                break;
        }
    }

    return allowed;
}

bool Board::place(const Piece& piece, int x, int y)
{
    bool succeed { true };

    if (!canPlace(piece, x, y))
    {
        succeed = false;
    }

    else
    {
        for (int py {}; py < Piece::shapeGridSide; ++py)
        {
            for (int px {}; px < Piece::shapeGridSide; ++px)
            {
                if (piece.shape[px + (py * Piece::shapeGridSide)] != 0)
                {
                    m_grid[(x + px) + ((y + py) * w)].isEmpty = false;
                    m_grid[(x + px) + ((y + py) * w)].color = piece.color;
                }
            }
        }
    }

    return succeed;
}

int Board::clearLines()
{
    int cleared {};

    std::vector<int> rowsToClear {};
    std::vector<int> colsToClear {};

    std::array<int, w> filledInCols {};
    for (int y {}; y < h; ++y)
    {
        int filledInRow {};
        for (int x {}; x < w; ++x)
        {
            if (!m_grid[x + (y * w)].isEmpty)
            {
                ++filledInRow;
                ++filledInCols[x];
            }
        }

        if (filledInRow == w)
        {
            rowsToClear.push_back(y);
        }
    }

    for (int i {}; i < static_cast<int>(filledInCols.size()); ++i)
    {
        if (filledInCols[i] == h)
        {
            colsToClear.push_back(i);
        }
    }

    cleared = rowsToClear.size() + colsToClear.size();

    for (int i {}; i < static_cast<int>(std::max(rowsToClear.size(), colsToClear.size())); ++i)
    {
        for (int y {}; y < h; ++y)
        {
            for (int x {}; x < w; ++x)
            {
                if (i < static_cast<int>(rowsToClear.size()) && y == rowsToClear[i])
                {
                    m_grid[x + (y * w)].isEmpty = true;
                }

                if (i < static_cast<int>(colsToClear.size()) && x == colsToClear[i])
                {
                    m_grid[x + (y * w)].isEmpty = true;
                }
            }
        }
    }

    return cleared;
}
