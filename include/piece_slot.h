#ifndef PIECE_SLOT_H
#define PIECE_SLOT_H

#include "piece.h"

struct PieceSlot
{
    Piece piece {};
    bool isEmpty { true };
};

#endif
