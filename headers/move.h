#ifndef MOVE_STRUCT_HEADER
#define MOVE_STRUCT_HEADER

struct Move
{
    enum Piece
    {
        Pawn = 0,
        Knight = 1,
        Bishop = 2,
        Rook = 3,
        Queen = 4,
        King = 5
    };

    enum SpecialMove
    {
        Normal = 0,
        CastleKingside = 1,
        CastleQueenside = 2,
        EnPassant = 3,
        Promotion = 4
    };    


    // base, invalid move data
    int sourceIndex = -1;
    int targetIndex = -1;
    int piece = -1; // 
    int capturedPiece = -1; // -1 means no capture

    int promotionPiece = -1;
    int specialPiece = SpecialMove::Normal;

};


#endif