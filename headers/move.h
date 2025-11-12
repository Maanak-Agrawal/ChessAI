#ifndef MOVE_STRUCT_HEADER
#define MOVE_STRUCT_HEADER

struct Move
{
    enum MoveType
    {
        Normal = 0,
        CastleKingside = 1,
        CastleQueenside = 2,
        EnPassantPositive = 3,
        EnPassantNegative = 4,
        Promotion = 5,
        Capture = 6,
        Check = 7
    };

    // base, invalid move data
    int sourceIndex = -1;
    int destinationIndex = -1;

    
    // -1 means unkown piece (should NEVER happen)
    int piece = -1;
    // -1 means no capture
    int capturedPiece = -1; 
    // -1 means unkown promotion piece OR no promotion (see type for more accuracy)
    int promotionPiece = -1;

    int type = MoveType::Normal;
    bool white = false;

    Move(const int sourceIndex, const int destIndex, const int pieceType, bool white)
    {
        this->sourceIndex = sourceIndex;
        this->destinationIndex = destIndex;
        this->piece = pieceType;
        this->white = white;
    }
    
    Move(const int sourceIndex, const int destIndex, const int pieceType, bool white, const int capturedPiece)
    {
        this->sourceIndex = sourceIndex;
        this->destinationIndex = destIndex;
        this->piece = pieceType;
        this->white = white;
        this->capturedPiece = capturedPiece;
    }

    Move(const int sourceIndex, const int destIndex, const int pieceType,bool white, MoveType moveType)
    {
        this->sourceIndex = sourceIndex;
        this->destinationIndex = destIndex;
        this->piece = pieceType;
        this->white = white;
        this->type = moveType;
    }
    
    Move(const int sourceIndex, const int destIndex, const int pieceType, bool white, MoveType moveType, const int piece)
    {
        this->sourceIndex = sourceIndex;
        this->destinationIndex = destIndex;
        this->piece = pieceType;
        this->white = white;
        this->type = moveType;
        if (moveType == MoveType::Promotion)
        {
            this->promotionPiece = piece;
        }
        else if (moveType == MoveType::Capture)
        {
            this->capturedPiece = capturedPiece;
        }
    }

    bool equals(Move other)
    {
        return (
            sourceIndex == other.sourceIndex && destinationIndex == other.destinationIndex
            && piece == other.piece && capturedPiece == other.capturedPiece && type == other.type            
        );
    }

};


#endif