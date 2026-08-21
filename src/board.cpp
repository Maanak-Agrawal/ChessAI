#include"board.h"
#include"test.h"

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
    uint64_t bitboard = 1ULL;
    switch(pieceType)
    {
        case Pawn:   bitboard = white ? whitePawns : blackPawns; break;
        case Knight: bitboard = white ? whiteKnights : blackKnights; break;
        case Bishop: bitboard = white ? whiteBishops : blackBishops; break;
        case Rook:   bitboard = white ? whiteRooks : blackRooks; break;
        case Queen:  bitboard = white ? whiteQueens : blackQueens; break;
        case King:   bitboard = white ? whiteKings : blackKings; break;
        default: break;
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
    std::cout << "INVALID PIECE " << piece << "\n";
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
    if (piece == Pawn && destinationIndex + 8 == enPassantSquare || destinationIndex - 8 == enPassantSquare)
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

    return inCheck; // true means illegal    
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

void Board::pawnLegalMoves(const int sourceIndex, std::vector<Move>& out)
{
    bool white = whiteOccupied(sourceIndex);
    
    const int dir = white ? 8 : -8;
    const int startRank = white ? 1 : 6;
    const int rank = sourceIndex / 8;
    const int file = sourceIndex % 8;

    // single push check
    int oneStep = sourceIndex + dir;
    if (oneStep >= 0 && oneStep < 64 && !occupied(oneStep))
    {
        if (!causesCheck(sourceIndex, oneStep, Pawn))
        {
            if (oneStep > 55 || oneStep < 8)
            {
                for (int p = Knight; p < King; p++)
                {
                    out.push_back(generateMove(sourceIndex, oneStep, Pawn, white, Move::MoveType::Promotion, p));
                }
            }
            else
            {
                out.push_back(generateMove(sourceIndex, oneStep, Pawn, white, Move::MoveType::Normal));
            }
        }

        int twoStep = sourceIndex + 2 * dir;
        if (rank == startRank && !occupied(twoStep) && !causesCheck(sourceIndex, twoStep, Pawn))
        {
            out.push_back(generateMove(sourceIndex, twoStep, Pawn, white, Move::MoveType::Normal));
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
            out.push_back(generateMove(sourceIndex, sourceIndex + 9, Pawn, white, Move::MoveType::EnPassantPositive, Pawn));
        }

    }
}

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

            // moving right
            if (direction == 9 || direction == -7) 
            { 
                if (newFile <= prevFile) break;
            } 
            // moving left
            else
            { 
                if (newFile >= prevFile) break;
            }
            if (white ? whiteOccupied(target) : blackOccupied(target)) break;

            if (!causesCheck(sourceIndex, target, piece))
            {
                int capturedPiece = -1;
                if (detectCapture(target, white, capturedPiece))
                {
                    if (capturedPiece == King)
                    {
                        out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Check, capturedPiece));
                    }
                    else
                    {
                        out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Capture, capturedPiece));
                    }
                    break;
                }
                else
                {
                    out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Normal));
                }
            }
        }
    };

    checkInDirection(-7);
    checkInDirection(7);
    checkInDirection(-9);
    checkInDirection(9);
}

void Board::rookLegalMoves(const int sourceIndex, std::vector<Move>& out, const int piece)
{
    bool white = whiteOccupied(sourceIndex);

    auto checkInDirection = [&](int direction)
    {
        int target = sourceIndex;
        while (true)
        {
            target += direction;

            if (target < 0 || target > 63) break;
            if (direction == -1 && target % 8 == 7) break; // moved left off board (on a right wall)
            if (direction == 1 && target % 8 == 0) break;  // moved right off board (on a left wall)
            if (white ? whiteOccupied(target) : blackOccupied(target)) break;
            
            int capturedPiece = -1;
            if (!causesCheck(sourceIndex, target, piece))
            {
                if (detectCapture(target, white, capturedPiece))
                {
                    if (capturedPiece == King)
                    {
                        out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Check, capturedPiece));
                    }
                    else
                    {
                        out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Capture, capturedPiece));
                    }
                    break;
                }
                else
                {
                    out.push_back(generateMove(sourceIndex, target, piece, white, Move::MoveType::Normal));
                }
            }

        }
    };

    checkInDirection(-1);  // left
    checkInDirection(1);   // right
    checkInDirection(-8);  // up
    checkInDirection(8);   // down

}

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

    }
}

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

    // CASTLING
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
                    out.push_back(generateMove(sourceIndex, 2, King, white, Move::MoveType::CastleQueenside));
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
                    out.push_back(generateMove(sourceIndex, 6, King, white, Move::MoveType::CastleKingside));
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
                    out.push_back(generateMove(sourceIndex, 58, King, white, Move::MoveType::CastleQueenside));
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
                    out.push_back(generateMove(sourceIndex, 62, King, white, Move::MoveType::CastleKingside));
                }
            }
        }
    }
    
}

// These are called externally (public functions)

std::vector<Move> Board::legalMoves(const int type, const int sourceIndex)
{
    std::vector<Move> moves;
    moves.reserve(16);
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
            break;

        case King:
            kingLegalMoves(sourceIndex, moves);
            break;
    }

    if (moves.size() != moves.capacity())
    {
        moves.shrink_to_fit();
    }
    if (type == Knight && sourceIndex == 45)
    {
        if (!moves.empty())
        {
            Move& m1 = moves[0];
            if (m1.sourceIndex == 45 && m1.destinationIndex == 62 && m1.piece == Knight && m1.white == true && m1.white != whiteTurn)
            {
                for (Move m : moves)
                {
                    if (m.white != whiteTurn)
                    {
                        std::cout << "Move has been generated with incorrect color!\n";
                        std::cout << "\tSource: " << m.sourceIndex << "\n";
                        std::cout << "\tDestination: " << m.destinationIndex << "\n";
                        std::cout << "\tPiece: " << m.piece << "\n";
                        std::cout << "\tMove Type: " << m.type << "\n";
                        test->pauseDraw(this);
                    }
                }
            }
        }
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

// compltetely rewritten
void Board::movePiece(Move& move, Undo* undo)
{
    const bool white = whiteOccupied(move.sourceIndex);
    if (whiteTurn != white)
    {
        std::cout << "bareopijropiaehfiasjhd.\n";
        return;
    }
    // useful constants:
    const int zobristMovedKey = white ? 0 : 1;
    const int zobristOpponentKey = white ? 1 : 0;


    // step 1, fill undo
    undo->sourceIndex       = move.sourceIndex;
    undo->destinationIndex  = move.destinationIndex;
    undo->movedPiece        = move.piece;

    undo->capturedPiece     = -1;
    undo->capturedSquare    = -1;

    undo->white             = white;

    undo->promotionPiece    = move.promotionPiece;
    undo->enPassantSquare   = enPassantSquare;

    undo->blackKingMoved    = blackKingMoved;
    undo->whiteKingMoved    = whiteKingMoved;

    undo->blackRookMoved0   = blackRooksMoved[0];
    undo->blackRookMoved1   = blackRooksMoved[1];
    undo->whiteRookMoved0   = whiteRooksMoved[0];
    undo->whiteRookMoved1   = whiteRooksMoved[1];


    // step 2, edit zobrist hash
    zobristHash ^= zobristCastling[getZobristCastlingIndex(blackKingMoved, whiteKingMoved, whiteRooksMoved, blackRooksMoved)];
    if (enPassantSquare != -1)
    {
        zobristHash ^= zobristEnPassant[enPassantSquare % 8];
    }

    // step 3, capture
    if (move.type == Move::MoveType::EnPassantNegative || move.type == Move::MoveType::EnPassantPositive)
    {
        // compute capture index
        const int epCaptureSquare = white ? (move.destinationIndex - 8) : (move.destinationIndex + 8);
        uint64_t &opponentPawns = *getBitboardRef(Pawn, !white);

        // remove the pawn (and edit the zobrist):
        opponentPawns &= ~(1ULL << epCaptureSquare);
        zobristHash ^= zobristPiece[zobristOpponentKey][Pawn][epCaptureSquare];

        undo->capturedPiece = Pawn;
        undo->capturedSquare = epCaptureSquare;
    }

    else if (move.type == Move::MoveType::Capture)
    {
        int capturedPiece = -1;
        detectCapture(move.destinationIndex, white, capturedPiece);
        if (capturedPiece == Rook)
        {
            if (move.destinationIndex % 8 == 0)
            {
                if (white)
                {
                    whiteRooksMoved[0] = true;
                }
                else
                {
                    blackRooksMoved[0] = true;
                }
            }
            else if (move.destinationIndex % 8 == 7)
            {
                if (white)
                {
                    whiteRooksMoved[1] = true;
                }
                else
                {
                    blackRooksMoved[1] = true;
                }
            }
        }

        uint64_t &opponentBitboard = *getBitboardRef(capturedPiece, !white);
        
        opponentBitboard &= ~(1ULL << move.destinationIndex);
        zobristHash ^= zobristPiece[zobristOpponentKey][capturedPiece][move.destinationIndex];

        undo->capturedPiece = capturedPiece;
        undo->capturedSquare = move.destinationIndex;
    }

    
    // step 4, move
    enPassantSquare = -1;
    uint64_t &pieceBitboard = *getBitboardRef(move.piece, white);
    if (move.piece == Pawn)
    {
        if (move.sourceIndex + 16 == move.destinationIndex || move.sourceIndex - 16 == move.destinationIndex)
        {
            enPassantSquare = move.destinationIndex;

            // move the piece
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];

            pieceBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
        }
        else if (move.type == Move::MoveType::Promotion)
        {
            // start by removing the pawn:
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];

            // now get the promotion piece's bitboard, and add to it.
            uint64_t &promotionBitboard = *getBitboardRef(move.promotionPiece, white);

            promotionBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.promotionPiece][move.destinationIndex];
        }
        else
        {
            // normal base move
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];

            pieceBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
        }
    }
    else if (move.piece == King)
    {
        // board state manipulation
        if (white)
        {
            whiteKingMoved = true;
        }
        else
        {
            blackKingMoved = true;
        }

        // castling:
        if (move.type == Move::MoveType::CastleKingside)
        {
            // board state manipulation again:
            if (white)
            {
                whiteRooksMoved[1] = true;
            }
            else
            {
                blackRooksMoved[1] = true;
            }

            // now piece manipulation

            // move the king first:
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];
            
            pieceBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];

            // now get the rooks bitboard move it:
            uint64_t &rookBitboard = *getBitboardRef(Rook, white);
            
            // king side, so we know its destination + 1 (for starting), and destination - 1 for end
            rookBitboard &= ~(1ULL << (move.destinationIndex + 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][move.destinationIndex + 1];
            
            rookBitboard |= (1ULL << (move.destinationIndex - 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][move.destinationIndex - 1];
        }
        // now queen side :(
        else if (move.type == Move::MoveType::CastleQueenside)
        {
            // board state manipulation again:
            if (white)
            {
                whiteRooksMoved[0] = true;
            }
            else
            {
                blackRooksMoved[0] = true;
            }

            // move the king to start
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];

            pieceBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
            
            uint64_t &rookBitboard = *getBitboardRef(Rook, white);
            // king goes 2 to the left, so rook is 1 + that, and 2 away from that

            rookBitboard &= ~(1ULL << (move.destinationIndex - 2));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][move.destinationIndex - 2];

            rookBitboard |= (1ULL << (move.destinationIndex + 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][move.destinationIndex + 1];
        }
        // normal move!
        else
        {
            pieceBitboard &= ~(1ULL << move.sourceIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];

            pieceBitboard |= (1ULL << move.destinationIndex);
            zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
        }
    }
    else if (move.piece == Rook)
    {
        if (move.sourceIndex % 8 == 0)
        {
            if (white)
            {
                whiteRooksMoved[0] = true;
            }
            else
            {
                blackRooksMoved[0] = true;
            }
        }
        else if (move.sourceIndex % 8 == 7)
        {
            if (white)
            {
                whiteRooksMoved[1] = true;
            }
            else
            {
                blackRooksMoved[1] = true;
            }
        }

        pieceBitboard &= ~(1ULL << move.sourceIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];
    
        pieceBitboard |= (1ULL << move.destinationIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
    }
    else
    {
        pieceBitboard &= ~(1ULL << move.sourceIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.sourceIndex];
    
        pieceBitboard |= (1ULL << move.destinationIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][move.piece][move.destinationIndex];
    }


    // step 5, compute new rights and en passant, then finish hashing
    zobristHash ^= zobristCastling[getZobristCastlingIndex(blackKingMoved, whiteKingMoved, whiteRooksMoved, blackRooksMoved)];
    if (enPassantSquare != -1)
    {
        zobristHash ^= zobristEnPassant[enPassantSquare % 8];
    }
    zobristHash ^= zobristSideToMove;

    whiteTurn = !whiteTurn;
}

// compltetely rewritten
void Board::unmove(Undo& undo)
{
    const int zobristMovedKey = undo.white ? 0 : 1;
    const int zobristOpponentKey = undo.white ? 1 : 0;
    whiteTurn = !whiteTurn;

    // revert post move hashing
    zobristHash ^= zobristCastling[getZobristCastlingIndex(blackKingMoved, whiteKingMoved, whiteRooksMoved, blackRooksMoved)];
    if (enPassantSquare != -1)
    {
        zobristHash ^= zobristEnPassant[enPassantSquare % 8];
    }
    
    // restore pieces that were captured during the move
    if (undo.capturedPiece != -1)
    {
        uint64_t &capturedBitboard = *getBitboardRef(undo.capturedPiece, !undo.white);

        capturedBitboard |= (1ULL << undo.capturedSquare);
        zobristHash ^= zobristPiece[zobristOpponentKey][undo.capturedPiece][undo.capturedSquare];
    }


    uint64_t &pieceBitboard = *getBitboardRef(undo.movedPiece, undo.white);

    int delta = undo.destinationIndex - undo.sourceIndex;
    if (undo.movedPiece == King && (delta == 2 || delta == -2))
    {
        uint64_t &rookBitboard = *getBitboardRef(Rook, undo.white);
        // kingside
        if (delta == 2)
        {
            rookBitboard &= ~(1ULL << (undo.destinationIndex - 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][undo.destinationIndex - 1];
            
            rookBitboard |= (1ULL << (undo.destinationIndex + 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][undo.destinationIndex + 1];
        }
        else
        {
            rookBitboard &= ~(1ULL << (undo.destinationIndex + 1));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][undo.destinationIndex + 1];
            
            rookBitboard |= (1ULL << (undo.destinationIndex - 2));
            zobristHash ^= zobristPiece[zobristMovedKey][Rook][undo.destinationIndex - 2];
            
        }
        
        pieceBitboard &= ~(1ULL << undo.destinationIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.movedPiece][undo.destinationIndex];
        
        pieceBitboard |= (1ULL << undo.sourceIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.movedPiece][undo.sourceIndex];
    }
    else if (undo.movedPiece == Pawn && undo.promotionPiece != -1)
    {
        uint64_t &promotionBitboard = *getBitboardRef(undo.promotionPiece, undo.white);

        promotionBitboard &= ~(1ULL << undo.destinationIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.promotionPiece][undo.destinationIndex];

        pieceBitboard |= (1ULL << undo.sourceIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.movedPiece][undo.sourceIndex];
    }
    else
    {
        pieceBitboard &= ~(1ULL << undo.destinationIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.movedPiece][undo.destinationIndex];
        
        pieceBitboard |= (1ULL << undo.sourceIndex);
        zobristHash ^= zobristPiece[zobristMovedKey][undo.movedPiece][undo.sourceIndex];
    }

    // restore board state from undo:
    blackRooksMoved[0] = undo.blackRookMoved0;
    blackRooksMoved[1] = undo.blackRookMoved1;

    whiteRooksMoved[0] = undo.whiteRookMoved0;
    whiteRooksMoved[1] = undo.whiteRookMoved1;

    whiteKingMoved = undo.whiteKingMoved;
    blackKingMoved = undo.blackKingMoved;

    enPassantSquare = undo.enPassantSquare;

    // restore rights and everything:
    zobristHash ^= zobristCastling[getZobristCastlingIndex(blackKingMoved, whiteKingMoved, whiteRooksMoved, blackRooksMoved)];
    if (enPassantSquare != -1)
    {
        zobristHash ^= zobristEnPassant[enPassantSquare % 8];
    }
    zobristHash ^= zobristSideToMove;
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

void Board::initZobrist()
{
    // using a fixed seed so we can reproduce results
    std::mt19937_64 rng(2025);
    std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);

    for (int color = 0; color < 2; color++)
    {
        for (int piece = 0; piece < 6; piece++)
        {
            for (int square = 0; square < 64; square++)
            {
                zobristPiece[color][piece][square] = dist(rng);                
            }
        }
    }

    for (int i = 0; i < 16; i++) zobristCastling[i] = dist(rng);
    for (int i = 0; i < 8; i++) zobristEnPassant[i] = dist(rng);
    zobristSideToMove = dist(rng);

}

uint8_t Board::getZobristCastlingIndex(bool blackKing, bool whiteKing, bool whiteRooks[2], bool blackRooks[2])
{
    uint8_t rights = 0;
    if (whiteKing && !whiteRooksMoved[1]) { rights |= (1 << 0); }
    if (whiteKing && !whiteRooksMoved[0]) { rights |= (1 << 1); }
    if (blackKing && !blackRooksMoved[1]) { rights |= (1 << 2); }
    if (blackKing && !blackRooksMoved[0]) { rights |= (1 << 3); }
    return rights;
}
