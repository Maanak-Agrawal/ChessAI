#include"board.h"

// MOST OF THESE ARE 'private' functions
// Helpers to get Specific pieces, and help make bitboard manipulation a bit easier
std::vector<int> Board::bitboardToIndices(uint64_t bitboard)
{
    std::vector<int> indices;
    unsigned long index;

    while (bitboard)
    {
        _BitScanForward64(&index, bitboard);

        indices.push_back(static_cast<int>(index));

        bitboard &= bitboard - 1;
    }

    return indices;
}

std::vector<int> Board::getPieces(int pieceType, bool white) const
{
    uint64_t bitboard = 0ULL;
    switch(pieceType)
    {
        case Pawn:   bitboard = white ? whitePawns : blackPawns; break;
        case Knight: bitboard = white ? whiteKnights : blackKnights; break;
        case Bishop: bitboard = white ? whiteBishops : blackBishops; break;
        case Rook:   bitboard = white ? whiteRooks : blackRooks; break;
        case Queen:  bitboard = white ? whiteQueens : blackQueens; break;
        case King:   bitboard = white ? whiteKings : blackKings; break;
    }

    return bitboardToIndices(bitboard);
}

uint64_t* Board::getBitboardRef(const int piece, bool white)
{
    switch(piece)
    {
        case Pawn: return white ? &whitePawns : &blackPawns;
        case Knight: return white ? &whiteKnights : &blackKnights;
        case Bishop: return white ? &whiteBishops : &blackBishops;
        case Rook: return white ? &whiteRooks : &blackRooks;
        case Queen: return white ? &whiteQueens : &blackQueens;
        case King: return white ? &whiteKings : &blackKings;
    }
    return nullptr;
}

// Helpers to get the bitboards of all related pieces
uint64_t Board::allWhite() const
{
    return whitePawns | whiteKnights | whiteBishops | whiteRooks | whiteQueens | whiteKings;
}

uint64_t Board::allBlack() const
{
    return blackPawns | blackKnights | blackBishops | blackRooks | blackQueens | blackKings;
}

uint64_t Board::allPieces() const
{
    return (allWhite() | allBlack());
}


// Helpers to get status or occupation of specific squares
bool Board::occupied(const int index) const
{
    return (allPieces() & (1ULL << index)) != 0;
}

bool Board::whiteOccupied(const int index) const
{
    return (allWhite() & (1ULL << index)) != 0;
}

bool Board::blackOccupied(const int index) const
{
    return (allBlack() & (1ULL << index)) != 0;
}

bool Board::kingMoved(bool white) const
{
    if (white)
    {
        return whiteKingMoved;
    }

    return blackKingMoved;
}

int Board::getKingIndex(bool white)
{
    uint64_t bitboard = *getBitboardRef(King, white);
    if (bitboard == 0) return -1;
#if defined(_MSC_VER)
    unsigned long idx;
    _BitScanForward64(&idx, bitboard);
    return (int)idx;
#else
    return __builtin_ctzll(bitboard);
#endif    
}

// Helpers for check and general attacking stuff
bool Board::isIndexAttacked(const int index) const
{
    const bool blackPiece = blackOccupied(index);
    const int file = index % 8;
    const int rank = index / 8;

    static constexpr int rookDirs[4] = {8, -8, 1, -1};
    static constexpr int bishopDirs[4] = {9, 7, -7, -9};
    static constexpr int knightOffsets[8] = {17, 15, 10, 6, -6, -10, -15, -17};
    static constexpr int kingOffsets[8] = {1, -1, 8, -8, 9, 7, -7, -9};

    if (blackPiece)
    {
        // White pawn attacks: one rank up, one file left/right
        if (file > 0)
        {
            int pawnAttackIndex = index - 9;
            if (pawnAttackIndex >= 0 && (whitePawns & (1ULL << pawnAttackIndex))) return true;
        }
        if (file < 7)
        {
            int pawnAttackIndex = index - 7;
            if (pawnAttackIndex >= 0 && (whitePawns & (1ULL << pawnAttackIndex))) return true;
        }
    }
    else
    {
        // Black pawn attacks: one rank down, one file left/right
        if (file > 0)
        {
            int pawnAttackIndex = index + 7;
            if (pawnAttackIndex < 64 && (blackPawns & (1ULL << pawnAttackIndex))) return true;
        }
        if (file < 7)
        {
            int pawnAttackIndex = index + 9;
            if (pawnAttackIndex < 64 && (blackPawns & (1ULL << pawnAttackIndex))) return true;
        }
    }

    // Knights
    for (int offset : knightOffsets)
    {
        int target = index + offset;
        if (target < 0 || target >= 64) continue;

        int targetFile = target % 8;
        int targetRank = target / 8;
        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);

        if (!((fileDiff == 1 && rankDiff == 2) || (fileDiff == 2 && rankDiff == 1))) continue;

        if (blackPiece)
        {
            if (whiteKnights & (1ULL << target)) return true;
        }
        else
        {
            if (blackKnights & (1ULL << target)) return true;
        }
    }

    // Sliding rook/queen attacks
    for (int dir : rookDirs)
    {
        int current = index;
        while (true)
        {
            int newFile = (current % 8) + (dir == 1 ? 1 : dir == -1 ? -1 : 0);
            int newRank = (current / 8) + (dir == 8 ? 1 : dir == -8 ? -1 : 0);
            int next = current + dir;

            if (next < 0 || next >= 64) break;
            if ((dir == 1 || dir == -1) && (next % 8 != newFile)) break;

            bool occupied = allPieces() & (1ULL << next);
            if (occupied)
            {
                if (blackPiece)
                {
                    if ((whiteRooks | whiteQueens) & (1ULL << next)) return true;
                }
                else
                {
                    if ((blackRooks | blackQueens) & (1ULL << next)) return true;
                }
                break;
            }
            current = next;
        }
    }

    // Sliding bishop/queen attacks
    for (int dir : bishopDirs)
    {
        int current = index;
        while (true)
        {
            int newFile = (current % 8) + (dir == 9 || dir == -7 ? 1 : (dir == 7 || dir == -9 ? -1 : 0));
            int newRank = (current / 8) + (dir > 0 ? 1 : -1);
            int next = current + dir;

            if (next < 0 || next >= 64) break;
            if (next % 8 != newFile) break;

            bool occupied = allPieces() & (1ULL << next);
            if (occupied)
            {
                if (blackPiece)
                {
                    if ((whiteBishops | whiteQueens) & (1ULL << next)) return true;
                }
                else
                {
                    if ((blackBishops | blackQueens) & (1ULL << next)) return true;
                }
                break;
            }
            current = next;
        }
    }

    // King attacks
    for (int offset : kingOffsets)
    {
        int target = index + offset;
        if (target < 0 || target >= 64) continue;

        int targetFile = target % 8;
        int targetRank = target / 8;
        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);

        if (fileDiff > 1 || rankDiff > 1) continue;

        if (blackPiece)
        {
            if (whiteKings & (1ULL << target)) return true;
        }
        else
        {
            if (blackKings & (1ULL << target)) return true;
        }
    }

    return false;
}

// Does not check en passant
bool Board::detectCapture(int destinationIndex, bool moverWhite, int &capturedPieceType)
{
    uint64_t destinationMask = 1ULL << destinationIndex;
    const bool opponentWhite = !moverWhite;
        for (int p = Pawn; p <= King; ++p)
        {
            uint64_t bitboard = *getBitboardRef(p, opponentWhite);
            if (bitboard & destinationMask)
            {
                capturedPieceType = p;
                return true;
            }
        }
    capturedPieceType = -1;
    return false;
}


// EDIT THIS TO USE the 'Move' struct
// Checks if moving from a -> b causes check.
bool Board::causesCheck(const int sourceIndex, const int destinationIndex, const int piece)
{
    const bool white = whiteOccupied(sourceIndex);

    uint64_t* moverBitboard = getBitboardRef(piece, white);
    if (!moverBitboard) return true;

    uint64_t sourceMask = 1ULL << sourceIndex;
    uint64_t destinationMask = 1ULL << destinationIndex;

    uint64_t moverCopy = *moverBitboard;

    uint64_t* capturedBitboard = nullptr;
    uint64_t capturedCopy = 0ULL;
    const bool opponentWhite = !white;

    for (int p = Pawn; p <= King; p++)
    {
        uint64_t* bitboard = getBitboardRef(p, opponentWhite);
        if (bitboard && (*bitboard & destinationMask))
        {
            capturedBitboard = bitboard;
            capturedCopy = *bitboard;
            break;
        }
    }

    *moverBitboard &= ~sourceMask;
    *moverBitboard |= destinationMask;

    if (capturedBitboard) *capturedBitboard &= ~destinationMask;

    bool epCaptured = false;
    uint64_t* epCapturedBitboard = nullptr;
    uint64_t epCapturedCopy = 0ULL;
    if (piece == Pawn && destinationIndex == enPassantSquare)
    {
        int epCapIdx = white ? (destinationIndex - 8) : (destinationIndex + 8);
        if (epCapIdx >= 0 && epCapIdx < 64)
        {
            epCapturedBitboard = getBitboardRef(Pawn, opponentWhite);
            if (epCapturedBitboard && *epCapturedBitboard & (1ULL << epCapIdx))
            {
                epCaptured = true;
                epCapturedCopy = *epCapturedBitboard;
                *epCapturedBitboard &= ~(1ULL << epCapIdx);
            }
        }
    }

    const int king = getKingIndex(white);
    bool inCheck = isIndexAttacked(king);

    // undo changes
    *moverBitboard = moverCopy;
    if (capturedBitboard) *capturedBitboard = capturedCopy;
    if (epCaptured && epCapturedBitboard) *epCapturedBitboard = epCapturedCopy;

    return inCheck; // true means illegal.    
}

// Helpers to make move 'objects'
Move Board::generateMove(const int sourceIndex, const int destIndex, const int pieceType, bool white, Move::MoveType moveType)
{
    return Move(sourceIndex, destIndex, pieceType, white, (Move::MoveType)moveType);
}

Move Board::generateMove(const int sourceIndex, const int destIndex, const int pieceType, bool white, Move::MoveType moveType, const int capturedType)
{
    return Move(sourceIndex, destIndex, pieceType, white, (Move::MoveType)moveType, capturedType);
}

// Finding and determining where piece types can move. This is incomplete and buggy
// DONE REFACTORING (it uses 'Move' and sends more data than just like the legal indexes.)
void Board::pawnLegalMoves(const int sourceIndex, std::vector<Move>& out)
{
    bool white = whiteOccupied(sourceIndex);
    
    const int dir = white ? 8 : -8;
    const int startRank = white ? 1 : 6;
    const int rank = sourceIndex / 8;
    const int file = sourceIndex % 8;

    // single push check
    int oneStep = sourceIndex + dir;
    if (oneStep >= 0 && oneStep < 64 && !occupied(oneStep)) {
        if (!causesCheck(sourceIndex, oneStep, Pawn))
        {
            if (oneStep > 55)
            {
                for (int p = Knight; p < King; p++)
                {
                    out.push_back(generateMove(sourceIndex, sourceIndex + dir, Pawn, white, Move::MoveType::Promotion, p));
                }
            }
            else
            {
                out.push_back(generateMove(sourceIndex, sourceIndex + dir, Pawn, white, Move::MoveType::Normal));
            }
        }

        int twoStep = sourceIndex + 2*dir;
        if (rank == startRank && twoStep >= 0 && twoStep < 64 && !occupied(twoStep)) {
            if (!causesCheck(sourceIndex, sourceIndex + 2 * dir, Pawn)){
                out.push_back(generateMove(sourceIndex, sourceIndex + (2 * dir), Pawn, white, Move::MoveType::Normal));
            }
        }
    }

    // this is a function declaration
    auto tryCapture = [&](int offset)
    {
        int target = sourceIndex + offset;
        if (target >= 0 && target < 64)
        {
            int capturedType = -1;
            if (detectCapture(target, white, capturedType))
            {
                if (!causesCheck(sourceIndex, target, Pawn))
                {
                    if (capturedType == King)
                    {
                        out.push_back(generateMove(sourceIndex, target, Pawn, white, Move::MoveType::Check, capturedType));
                    }
                    else
                    {
                        out.push_back(generateMove(sourceIndex, target, Pawn, white, Move::MoveType::Capture, capturedType));
                    }
                } 
            }
        }
    };

    // diagonal up left
    if (file > 0) tryCapture(dir - 1);
    // diagonal up right
    if (file < 7) tryCapture(dir + 1);

    // en passant checks
    if (enPassantSquare != -1)
    {
        if (file > 0 && sourceIndex - 1 == enPassantSquare)
        {
            // en passant negative
            out.push_back(generateMove(sourceIndex, sourceIndex + 7, Pawn, white, Move::MoveType::EnPassantNegative, Pawn));
        }

        if (file < 7 && sourceIndex + 1 == enPassantSquare)
        {
            // en passant positive
            out.push_back(generateMove(sourceIndex, sourceIndex + 9, Pawn, white, Move::MoveType::EnPassantPositive, Pawn));
        }

    }
}

// THIS IS DONE
void Board::bishopLegalMoves(const int sourceIndex, std::vector<Move>& out, const int piece)
{
    bool white = whiteOccupied(sourceIndex);

    auto checkInDirection = [&](int direction)
    {
        int target = sourceIndex;
        int prevFile;
        int newFile;
        while (true)
        {
            prevFile = target % 8;
            target += direction;
            newFile = target % 8;

            if (target < 0 || target > 63) break; // avoids wrapping past a1 and h8
            // ` it looks like the 'target % 8 == ...' part was messed up in the 7s.
            // if (direction == -7 && target % 8 == 7) break; // moving down and right (checks for the right wall)
            // if (direction == 7 && target % 8 == 0) break; // moving up and left (checks for the left wall)
            // if (direction == -9 && target % 8 == 0) break; // moving down and left (checks for the left wall)
            // if (direction == 9 && target % 8 == 7) break; // moving up and right (checks for the right)
            // this works better than the above 4 ifs
            if (direction == 9 || direction == -7) { // moving right
                if (newFile <= prevFile) break;
            } else if (direction == 7 || direction == -9) { // moving left
                if (newFile >= prevFile) break;
            }

            if (white ? whiteOccupied(target) : blackOccupied(target)) break;
            int capturedPieceType = -1;
            if (!causesCheck(sourceIndex, target, Bishop))
            {
                if (detectCapture(target, white, capturedPieceType))
                {
                    if (capturedPieceType == King)
                    {
                        out.push_back(generateMove(sourceIndex, target, Bishop, white, Move::MoveType::Check, capturedPieceType));
                    }
                    else
                    {
                        out.push_back(generateMove(sourceIndex, target, Bishop, white, Move::MoveType::Capture, capturedPieceType));
                    }
                    break;
                }
                else
                {
                    out.push_back(generateMove(sourceIndex, target, Bishop, white, Move::MoveType::Normal));
                }
            }
        }
    };

    checkInDirection(-7);
    checkInDirection(7);
    checkInDirection(-9);
    checkInDirection(9);
}

// THIS IS DONE
void Board::rookLegalMoves(const int sourceIndex, std::vector<Move>& out, const int piece)
{
    bool white = whiteOccupied(sourceIndex);

    auto checkInDirection = [&](int direction)
    {
        int target = sourceIndex;
        while (true)
        {
            target += direction;

            if (target < 0 || target >= 64) break;
            if (direction == -1 && target % 8 == 7) break; // moved left off board (on a right wall)
            if (direction == 1 && target % 8 == 0) break;  // moved right off board (on a left wall)
            if (white ? whiteOccupied(target) : blackOccupied(target)) break;
            
            int capturedType = -1;
            if (!causesCheck(sourceIndex, target, Rook))
            {
                if (detectCapture(target, white, capturedType))
                {
                    out.push_back(generateMove(sourceIndex, target, Rook, white, Move::MoveType::Capture, capturedType));
                    break;
                }
                else
                {
                    out.push_back(generateMove(sourceIndex, target, Rook, white, Move::MoveType::Normal));
                }
            }

        }
    };

    checkInDirection(-1);  // left
    checkInDirection(1);   // right
    checkInDirection(-8);  // up
    checkInDirection(8);   // down

}

// THIS IS DONE
void Board::knightLegalMoves(const int sourceIndex, std::vector<Move>& out) 
{
    bool white = whiteOccupied(sourceIndex);
    const int file = sourceIndex % 8;
    const int rank = sourceIndex / 8;

    static constexpr int knightOffsets[8] = {17, 15, 10, 6, -6, -10, -15, -17};

    for (int offset : knightOffsets)
    {
        int target = sourceIndex + offset;
        if (target < 0 || target > 63) continue;
        if (white ? whiteOccupied(target) : blackOccupied(target)) continue;
        
        int targetFile = target % 8;
        int targetRank = target / 8;
        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);
        if (!((fileDiff == 1 && rankDiff == 2) || (fileDiff == 2 && rankDiff == 1))) continue;
        
        int capturedPieceType = -1;
        if (!causesCheck(sourceIndex, target, Knight))
        {
            if (detectCapture(target, white, capturedPieceType))
            {
                if (capturedPieceType == King)
                {
                    out.push_back(generateMove(sourceIndex, target, Knight, white, Move::MoveType::Check, capturedPieceType));                    
                }
                else
                {
                    out.push_back(generateMove(sourceIndex, target, Knight, white, Move::MoveType::Capture, capturedPieceType));
                }
            }
            else
            {
                out.push_back(generateMove(sourceIndex, target, Knight, white, Move::MoveType::Normal));
            }
        }

        // // can move if empty or capture opponent
        // if (!occupied(target) || (white ? blackOccupied(target) : whiteOccupied(target)))
        // {
        //     if (!causesCheck(sourceIndex, target, Knight)) out.push_back(target);
        // }
    }
}

// THIS IS DONE
void Board::kingLegalMoves(const int sourceIndex, std::vector<Move>& out)
{
    const bool white = whiteOccupied(sourceIndex);
    const int file = sourceIndex % 8;
    const int rank = sourceIndex / 8;

    static constexpr int kingOffsets[8] = { 1, -1, 8, -8, 9, 7, -7, -9 };

    for (int offset : kingOffsets)
    {
        int target = sourceIndex + offset;
        if (target < 0 || target >= 64) continue;
        if (white ? whiteOccupied(target) : blackOccupied(target)) continue;

        int targetFile = target % 8;
        int targetRank = target / 8;

        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);

        if (fileDiff > 1 || rankDiff > 1) continue;

        // bool isOpponent = white ? blackOccupied(target) : whiteOccupied(target);
        // bool isEmpty = !occupied(target);
        // if (!(isEmpty || isOpponent)) continue; // blocked by own piece

        // // Don't move into check
        // if (!causesCheck(sourceIndex, target, King))
        // {
        //     out.push_back(target);
        // }

        int capturedPieceType = -1;
        if (!causesCheck(sourceIndex, target, King))
        {
            if (detectCapture(target, white, capturedPieceType))
            {
                out.push_back(generateMove(sourceIndex, target, King, white, Move::MoveType::Capture, capturedPieceType));
            }
            else
            {
                out.push_back(generateMove(sourceIndex, target, King, white, Move::MoveType::Normal));
            }
        }
    }


    /*
        King hasnt moved,
        Rook hasnt moved,
        King can see Rook
        If king goes from its spot -> destination (one tile at a time), no checks occur
        If the rook moves from its spot, no checks happen    
    */

    // CASTLING (dont work)
    if (!kingMoved(white)) 
    {
        if (white)
        {
            // switch case
            if (!whiteRooksMoved[0])
            {
                bool good = true;
                for (int i = 1; i < 4; i++)
                {
                    if (occupied(i) || causesCheck(sourceIndex, i, King))
                    {
                        good = false;
                    }
                }
                if (good)
                {
                    if (!causesCheck(0, 3, Rook))
                    {
                        out.push_back(generateMove(sourceIndex, 2, King, white, Move::MoveType::CastleQueenside));
                    }
                }
            }
            if (!whiteRooksMoved[1])
            {
                bool good = true;
                for (int i = 5; i < 7; i++)
                {
                    if (occupied(i) || causesCheck(sourceIndex, i, King))
                    {
                        good = false;
                    }
                }
                if (good)
                {
                    if (!causesCheck(7, 5, Rook))
                    {
                        out.push_back(generateMove(sourceIndex, 6, King, white, Move::MoveType::CastleKingside));
                    }
                }
            }
        }
        else
        {
            if (!blackRooksMoved[0])
            {
                bool good = true;
                for (int i = 58; i < 60; i++)
                {
                    if (occupied(i) || causesCheck(sourceIndex, i, King))
                    {
                        good = false;
                    }
                }
                if (good)
                {
                    if (!causesCheck(56, 59, Rook))
                    {
                        out.push_back(generateMove(sourceIndex, 58, King, white, Move::MoveType::CastleQueenside));
                    }
                }
            }
            if (!blackRooksMoved[1])
            {
                bool good = true;
                for (int i = 61; i < 63; i++)
                {
                    if (occupied(i) || causesCheck(sourceIndex, i, King))
                    {
                        good = false;
                    }
                }
                if (good)
                {
                    if (!causesCheck(63, 61, Rook))
                    {
                        out.push_back(generateMove(sourceIndex, 62, King, white, Move::MoveType::CastleKingside));
                    }
                }
            }
        }
    }
    
}

// These are called externally (public functions)
std::vector<Move> Board::legalMoves(const int type, const int sourceIndex)
{
    std::vector<Move> moves;
    switch(type)
    {
        case Pawn:
            pawnLegalMoves(sourceIndex, moves);
            break;

        case Knight:
            knightLegalMoves(sourceIndex, moves);
        break;

        case Bishop:
            bishopLegalMoves(sourceIndex, moves, Bishop);
            break;

        case Rook:
            rookLegalMoves(sourceIndex, moves, Rook);
            break;

        case Queen:
            rookLegalMoves(sourceIndex, moves, Queen);
            bishopLegalMoves(sourceIndex, moves, Queen);
            for (Move &move : moves)
            {
                move.piece = Queen;
            }
            break;

        case King:
            kingLegalMoves(sourceIndex, moves);
            break;
    }

    return moves;
}

std::vector<Move> Board::legalMoves(const int sourceIndex)
{
    const bool white = whiteOccupied(sourceIndex);
    int type = -1;
    uint64_t sourceMask =  1ULL << sourceIndex;
    for (int p = Pawn; p <= King; ++p)
    {
        uint64_t bitboard = *getBitboardRef(p, white);
        if (bitboard & sourceMask)
        {
            type = p;
            break;
        }
    }

    return legalMoves(type, sourceIndex);
}

void Board::movePiece(Move& move, Undo* undo)
{
    const bool white = whiteOccupied(move.sourceIndex);
    if (whiteTurn != white)
    {
        return;
    }

    // CAPTURE BOARD DATA INTO UNDO
    undo->sourceIndex           = move.sourceIndex;
    undo->destinationIndex      = move.destinationIndex;
    undo->movedPiece            = move.piece;

    undo->capturedPiece         = -1;
    undo->capturedSquare        = -1;

    undo->white                 = white;

    undo->promotionPiece        = move.promotionPiece;
    undo->enPassantSquare       = enPassantSquare;

    undo->blackKingMoved        = blackKingMoved;
    undo->whiteKingMoved        = whiteKingMoved;
    undo->whiteRookMoved0       = whiteRooksMoved[0];
    undo->whiteRookMoved1       = whiteRooksMoved[1];
    undo->blackRookMoved0       = blackRooksMoved[0];
    undo->blackRookMoved1       = blackRooksMoved[1];

    uint64_t sourceMask = 1ULL << move.sourceIndex;
    uint64_t &movingBitboard = *getBitboardRef(move.piece, white);
    


    if (move.type == Move::MoveType::EnPassantNegative || move.type == Move::MoveType::EnPassantPositive)
    {
        // compute the ep capture index (the pawn that is removed)
        int epCapIdx = white ? (move.destinationIndex - 8) : (move.destinationIndex + 8);
        uint64_t &oppPawns = *getBitboardRef(Pawn, !white);
        oppPawns &= ~(1ULL << epCapIdx);

        undo->capturedPiece  = Pawn;
        undo->capturedSquare = epCapIdx;
    }
    else
    {
        int capturedType;
        if (detectCapture(move.destinationIndex, white, capturedType))
        {
            undo->capturedPiece  = capturedType;
            undo->capturedSquare = move.destinationIndex;

            uint64_t &oppBitboard = *getBitboardRef(capturedType, !white);
            oppBitboard &= ~(1ULL << move.destinationIndex);
        }
    }

    // special type moves now:
    if (move.piece == Pawn)
    {
        enPassantSquare = -1;
        if (move.sourceIndex + 16 == move.destinationIndex || move.sourceIndex - 16 == move.destinationIndex)
        {
            enPassantSquare = move.destinationIndex;

            movingBitboard &= ~(1ULL << move.sourceIndex);
            movingBitboard |= (1ULL << move.destinationIndex);
        }
        else if (move.type == Move::MoveType::Promotion)
        {
            movingBitboard &= ~(1ULL << move.sourceIndex);
            uint64_t &promBitboard = *getBitboardRef(move.promotionPiece, white);
            promBitboard |= (1ULL << move.destinationIndex);
        }
        else
        {
            movingBitboard &= ~(1ULL << move.sourceIndex);
            movingBitboard |= (1ULL << move.destinationIndex);
        }
    }
    else if (move.piece == King)
    {
        if (white)
        {
            whiteKingMoved = true;
        }
        else
        {
            blackKingMoved = true;
        }
        
        if (move.type == Move::MoveType::CastleKingside)
        {
            // we move 2 to the right, and then move the rook 2 to the left
            movingBitboard &= ~(1ULL << move.sourceIndex);
            movingBitboard |= (1ULL << move.destinationIndex);

            uint64_t &rookBitboard = *getBitboardRef(Rook, white);
            rookBitboard &= ~(1ULL << (move.destinationIndex + 1));
            rookBitboard |= (1ULL << (move.sourceIndex + 1));
        }
        else if (move.type == Move::MoveType::CastleQueenside)
        {
            // king 2 to the left, rook 1 to the right of that
            movingBitboard &= ~(1ULL << move.sourceIndex);
            movingBitboard |= (1ULL << move.destinationIndex);

            uint64_t &rookBitboard = *getBitboardRef(Rook, white);
            rookBitboard &= ~(1ULL << (move.destinationIndex - 2));
            rookBitboard |= (1ULL << (move.destinationIndex + 1));
        }
        else
        {
            // just move normally
            movingBitboard &= ~(1ULL << move.sourceIndex);
            movingBitboard |= (1ULL << move.destinationIndex);
        }
    }
    else if (move.piece == Rook)
    {
        // just save data that it HAS moved and then do the default case.
        if (move.sourceIndex % 8 == 0)
        {
            if (white) whiteRooksMoved[0] = true;
            else blackRooksMoved[0] = true;
        }
        else if (move.sourceIndex % 8 == 7)
        {
            if (white) whiteRooksMoved[1] = true;
            else blackRooksMoved[1] = true;
        }

        movingBitboard &= ~(1ULL << move.sourceIndex);
        movingBitboard |= (1ULL << move.destinationIndex);
    }
    else
    {
        movingBitboard &= ~(1ULL << move.sourceIndex);
        movingBitboard |= (1ULL << move.destinationIndex);
    }

    // flip at the end instead of begginning for safety
    whiteTurn = !whiteTurn;
}

void Board::unmove(Undo& undo)
{
    uint64_t& pieceBitboard = *getBitboardRef(undo.movedPiece, undo.white);
    // remove the piece and restore it:
    pieceBitboard &= ~(1ULL << undo.destinationIndex);
    pieceBitboard |= (1ULL << undo.sourceIndex);

    if (undo.promotionPiece != -1)
    {
        // remove the promoted piece from its bitboard
        uint64_t& promotionPieceBitboard = *getBitboardRef(undo.promotionPiece, undo.white);
        promotionPieceBitboard &= ~(1ULL << undo.destinationIndex);
    }

    if (undo.capturedPiece != -1)
    {
        uint64_t& capturedPieceBitboard = *getBitboardRef(undo.capturedPiece, !undo.white);
        capturedPieceBitboard |= (1ULL << undo.capturedSquare);
    }

    int delta = undo.destinationIndex - undo.sourceIndex;
    if (undo.movedPiece == King && (delta == 2 || delta == -2))
    {
        uint64_t& rookBitboard = *getBitboardRef(Rook, undo.white);
        // kingside
        if (delta == 2)
        {
            rookBitboard &= ~(1ULL << (undo.sourceIndex + 1));
            rookBitboard |= (1ULL << (undo.destinationIndex + 1));
        }
        // queenside
        else
        {
            rookBitboard &= ~(1ULL << (undo.destinationIndex + 1));
            rookBitboard |= (1ULL << (undo.destinationIndex - 2));
        }
    }

    whiteKingMoved = undo.whiteKingMoved;
    whiteRooksMoved[0] = undo.whiteRookMoved0;
    whiteRooksMoved[1] = undo.whiteRookMoved1;
    
    blackKingMoved = undo.blackKingMoved;
    blackRooksMoved[0] = undo.blackRookMoved0;
    blackRooksMoved[1] = undo.blackRookMoved1;
    
    enPassantSquare = undo.enPassantSquare;
    whiteTurn = undo.white;
}

// Mostly for debugging but if it must be used then use it
int Board::indexOf(int x, int y) const
{
    return y * 8 + x;
}

// determining board status
bool Board::stalemateInternal(const bool white)
{
    for (int p = Pawn; p <= King; p++)
    {
        for (int index : getPieces(p, white))
        {
            if (legalMoves(p, index).size() > 0)
            {
                return false;
            }
        }
    }

    return true;
}

bool Board::checkmate(const bool white)
{   
    // if we can move its not checkmate
    if (!stalemateInternal(white))
    {
        return false;
    }

    // get the kings square
    const int kingIdx = getKingIndex(white);
    for (int p = Pawn; p <= King; p++)
    {
        // we want to see if moving from piece to piece 
        for (int pieceIdx : getPieces(p, !white))
        {
            for (Move &move : legalMoves(p, pieceIdx))
            {
                if (move.type == Move::MoveType::Check)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool Board::stalemate(const bool white)
{
    return stalemateInternal(white) && !checkmate(white);
}

bool Board::isOver()
{
    return checkmate(true) || checkmate(false) || stalemate(true) || stalemate(false);
}


// for the FEN encoder/decoder
void Board::wipeBoard()
{
    whitePawns &= 1ULL;
    whiteKnights &= 1ULL;
    whiteBishops &= 1ULL;
    whiteRooks &= 1ULL;
    whiteQueens &= 1ULL;
    whiteKings &= 1ULL;
    
    blackPawns &= 1ULL;
    blackKnights &= 1ULL;
    blackBishops &= 1ULL;
    blackRooks &= 1ULL;
    blackQueens &= 1ULL;
    blackKings &= 1ULL;

    whiteKingMoved = false;
    blackKingMoved = false;
    enPassantSquare = -1;
    whiteTurn = true;

    whiteRooksMoved[0] = false;
    whiteRooksMoved[1] = false;

    blackRooksMoved[0] = false;
    blackRooksMoved[1] = false;
}

void Board::addPiece(const int index, const int piece, const bool white)
{
    uint64_t &bitboard = *getBitboardRef(piece, white);
    bitboard |= (1ULL << index);
}

void Board::disableCastling()
{
    whiteRooksMoved[0] = true;
    whiteRooksMoved[1] = true;

    blackRooksMoved[0] = true;
    blackRooksMoved[1] = true;
}

