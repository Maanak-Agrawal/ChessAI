#ifndef UNDO_STRUCT_HEADER
#define UNDO_STRUCT_HEADER

struct Undo
{
    // for explicit undoing
    int destinationIndex;
    int sourceIndex;
    bool white;

    int movedPiece;

    int capturedPiece;
    int capturedSquare;

    int promotionPiece;

    // for restoring board states.
    // for castling 
    bool whiteKingMoved;
    bool blackKingMoved;

    bool whiteRookMoved0;
    bool whiteRookMoved1;

    bool blackRookMoved0;
    bool blackRookMoved1;
    
    // checking and restoring en passant validity
    int enPassantSquare;

};

#endif