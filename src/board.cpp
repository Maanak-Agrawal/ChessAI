#include"board.h"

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

uint64_t* Board::getBitboardRef(int piece, bool white)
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

bool Board::kingMoved(bool white) const
{
    if (white)
    {
        return whiteKingMoved;
    }

    return blackKingMoved;
}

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

bool Board::detectCapture(int destinationIndex, bool moverWhite, int &capturedPieceType)
{
    uint64_t destinationMask = 1ULL << destinationIndex;
    const bool opponentWhite = !moverWhite;
    if (occupied(destinationIndex))
    {
        for (int p = Pawn; p <= King; ++p)
        {
            uint64_t bitboard = *getBitboardRef(p, opponentWhite);
            if (bitboard & destinationMask)
            {
                capturedPieceType = p;
                return true;
            }
        }
    }
    return false;
}

int Board::indexOf(int x, int y) const
{
    return y * 8 + x;
}

void Board::movePiece(uint64_t& bitboard, const int sourceIndex, const int destinationIndex)
{
    int type;
    const bool white = whiteOccupied(sourceIndex);
    if (white != whiteTurn)
    {
        return;
    }
    whiteTurn = !whiteTurn;
    
    if (detectCapture(destinationIndex, white, type))
    {
        uint64_t &opponentBitboard = *getBitboardRef(type, !white);
        opponentBitboard &= ~(1ULL << destinationIndex);
    }
    

    // check if the piece is a pawn or not.
    uint64_t *pawnBitboard = getBitboardRef(Pawn, white);
    if (pawnBitboard && (*pawnBitboard & bitboard))
    {
        // we know that the piece is a pawn.

        // lets see if the PAWN excecuted an en passant capture.
        if (destinationIndex - 8 == enPassantSquare || destinationIndex + 8 == enPassantSquare)
        {
            // they DID capture, so lets remove the pawn (on en passant.)
            uint64_t &opponentBitboard = *getBitboardRef(Pawn, !white);
            opponentBitboard &= ~(1ULL << enPassantSquare);
        }
        
        // store en passant (if applicable)
        if (sourceIndex + 16 == destinationIndex || sourceIndex - 16 == destinationIndex)
        {
            enPassantSquare = destinationIndex;
        }
    }

    // reset en passant status (since we are done with the checks)
    if (enPassantSquare != destinationIndex)
    {
        enPassantSquare = -1;
    }

    // MOVING LOGIC (moving to the other stuff)
    if (!kingMoved(white))
    {
        // check if the piece is a rook or not (remove castling from that rook)
        uint64_t *rookBitboard = getBitboardRef(Rook, white);
        if (rookBitboard && (*rookBitboard & bitboard)) 
        {

            // the logic for CHECKING if rooks can move
            if (white)
            {
                if (sourceIndex == 0)
                {
                    if (destinationIndex == 3 && !whiteRooksMoved[0]) 
                    {
                        std::cout << "WHITE CAN CASTLE ON LEFT";
                    }
                    // regardless white left rook cant move
                    whiteRooksMoved[0] = true;
                }
                else if (sourceIndex == 7)
                {
                    if (destinationIndex == 5 && !whiteRooksMoved[1])
                    {
                        std::cout << "WHITE CAN CASTLE ON RIGHT";
                    }
                    whiteRooksMoved[1] = true;                    
                }
            }
            else 
            {
                if (sourceIndex == 56)
                {
                    if (destinationIndex == 59 && !blackRooksMoved[0])
                    {
                        std::cout << "BLACK CAN CASTLE ON LEFT";
                    }
                    blackRooksMoved[0] = true;
                }
                else if (sourceIndex == 63)
                {
                    if (destinationIndex == 61 && !blackRooksMoved[1])
                    {
                        std::cout << "BLACK CAN CASTLE ON RIGHT";
                    }
                    blackRooksMoved[1];
                }
            }
            
        }
    }

    // final move
    bitboard &= ~(1ULL << sourceIndex);
    bitboard |= (1ULL << destinationIndex);
}

void Board::movePiece(const int sourceIndex, const int destinationIndex) 
{
    // find the piece, and then call the other function.
    const bool white = whiteOccupied(sourceIndex);
    const uint64_t sourceMask = 1ULL << sourceIndex;
    uint64_t *refBitboard = nullptr;
    for (int p = Pawn; p <= King; ++p)
    {
        uint64_t* bitboard = getBitboardRef(p, white);
        if (bitboard && (*bitboard & sourceMask))
        {
            refBitboard = bitboard;
            break;
        }
    }
    movePiece(*refBitboard, sourceIndex, destinationIndex);
}

void Board::pawnLegalMoves(const int sourceIndex, std::vector<int>& out)
{
    bool white = whiteOccupied(sourceIndex);
    
    const int dir = white ? 8 : -8;
    const int startRank = white ? 1 : 6;
    const int rank = sourceIndex / 8;
    const int file = sourceIndex % 8;

    // single push check
    if (!occupied(sourceIndex + dir))
    {
        if (!causesCheck(sourceIndex, sourceIndex + dir, Pawn)) out.push_back(sourceIndex + dir);
        // double push check
        if (rank == startRank && !occupied(sourceIndex + 2 * dir))
        {
        if (!causesCheck(sourceIndex, sourceIndex + 2 *  dir, Pawn)) out.push_back(sourceIndex + 2 * dir);
        }
    }

    // this is a function declaration btw.
    auto tryCapture = [&](int offset)
    {
        int target = sourceIndex + offset;
        if (target >= 0 && target < 64)
        {
            if (white ? blackOccupied(target) : whiteOccupied(target))
            {
                if (!causesCheck(sourceIndex, target, Pawn)) out.push_back(target);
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
            out.push_back(sourceIndex + dir - 1);
        }

        if (file < 7 && sourceIndex + 1 == enPassantSquare)
        {
            out.push_back(sourceIndex + dir + 1);
        }

    }
}

void Board::bishopLegalMoves(const int sourceIndex, std::vector<int>& out, const int piece)
{
    bool white = whiteOccupied(sourceIndex);
    
    auto checkInDirection = [&](int direction)
    {
        int target = sourceIndex;
        while (true)
        {
            target += direction;

            if (target < 0 || target >= 64) break;
            if (direction == -7 && target % 8 == 0) break;
            if (direction == 7 && target % 8 == 7) break;
            if (direction == -9 && target % 8 == 0) break;
            if (direction == 9 && target % 8 == 7) break;
            

            bool opponent = white ? blackOccupied(target) : whiteOccupied(target);
            bool empty = !occupied(target);
            if (!empty)
            {
                if (opponent)
                {
                    if (!causesCheck(sourceIndex, target, piece)) out.push_back(target);
                }
                break;
            }
            if (!causesCheck(sourceIndex, target, piece)) out.push_back(target);
        }
    };

    checkInDirection(-7);
    checkInDirection(7);
    checkInDirection(-9);
    checkInDirection(9);
}

void Board::rookLegalMoves(const int sourceIndex, std::vector<int>& out, const int piece)
{
    bool white = whiteOccupied(sourceIndex);

    auto checkInDirection = [&](int direction)
    {
        int target = sourceIndex;
        while (true)
        {
            target += direction;

            if (target < 0 || target >= 64) break;

            if (direction == -1 && target % 8 == 7) break; // moved left off board
            if (direction == 1 && target % 8 == 0) break;  // moved right off board
            const bool opponent = white ? blackOccupied(target) : whiteOccupied(target);
            const bool empty = !occupied(target);
            
            if (!empty)
            {
                if (opponent)
                {
                    if (!causesCheck(sourceIndex, target, piece)) out.push_back(target);
                }
                break;
            }
            if (!causesCheck(sourceIndex, target, piece)) out.push_back(target);
        }
    };

    checkInDirection(-1);  // left
    checkInDirection(1);   // right
    checkInDirection(-8);  // up
    checkInDirection(8);   // down


    // THIS NEEDS TO MOVE TO THE KING (will need some modifications to work)
    // castling rules: rook & king never moved, rook can see king, king doesnt move through or into check
    if (!kingMoved(white))
    {
        // we know king hasnt moved now

        if (white)
        {
            // check if the back left white rook has moved ever
            if (sourceIndex == 0 && !whiteRooksMoved[0])
            {
                // we can castle queenside if we can see the king, so loop to the right and see if anything is occupying
                for (int i = 1; i < 4; i++)
                {
                    if (occupied(i))
                    {
                        return;
                    }
                }
                
                // we can castle UNLESS it causes check
                if (!(causesCheck(0, 3, Rook) || causesCheck(4, 3, King) || causesCheck(4, 2, King))) 
                {
                    // we can castle (covers rook move)
                    out.push_back(3);
                }            
            }
            // same process on back right
            else if (sourceIndex == 7 && !whiteRooksMoved[1])
            {
                for (int i = 5; i < 7; i++)
                {
                    if (occupied(i))
                    {
                        return;
                    }
                }
    
                // we can castle unless it causes check:
                if (!(causesCheck(7, 5, Rook) || causesCheck(4, 5, King) || causesCheck(4, 6, King))) 
                {
                    // we can castle (covers rook move)
                    out.push_back(5);
                }
            }    

        }

        // repeat for black rooks
        else
        {
            if (sourceIndex == 56 && !blackRooksMoved[0])
            {
                for (int i = 57; i < 60; i++)
                {
                    if (occupied(i))
                    {
                        return;
                    }
                }
                
                // we can castle UNLESS it causes check
                if (!(causesCheck(56, 59, Rook) || causesCheck(60, 59, King) || causesCheck(60, 58, King))) 
                {
                    // we can castle (covers rook move)
                    out.push_back(59);
                }            
            }
     
            else if (sourceIndex == 63 && !blackRooksMoved[1])
            {
                for (int i = 61; i < 63; i++)
                {
                    if (occupied(i))
                    {
                        return;
                    }
                }
    
                // we can castle unless it causes check:
                if (!(causesCheck(63, 61, Rook) || causesCheck(60, 61, King) || causesCheck(60, 62, King))) 
                {
                    // we can castle (covers rook move)
                    out.push_back(61);
                }
            }

        }


    }    

}

void Board::knightLegalMoves(const int sourceIndex, std::vector<int>& out) 
{
    bool white = whiteOccupied(sourceIndex);
    const int file = sourceIndex % 8;
    const int rank = sourceIndex / 8;

    static constexpr int knightOffsets[8] = {17, 15, 10, 6, -6, -10, -15, -17};

    for (int offset : knightOffsets)
    {
        int target = sourceIndex + offset;
        if (target < 0 || target >= 64) continue;

        int targetFile = target % 8;
        int targetRank = target / 8;

        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);

        if (!((fileDiff == 1 && rankDiff == 2) || (fileDiff == 2 && rankDiff == 1))) continue;

        // can move if empty or capture opponent
        if (!occupied(target) || (white ? blackOccupied(target) : whiteOccupied(target)))
        {
            if (!causesCheck(sourceIndex, target, Knight)) out.push_back(target);
        }
    }
}

void Board::kingLegalMoves(const int sourceIndex, std::vector<int>& out)
{
    const bool white = whiteOccupied(sourceIndex);
    const int file = sourceIndex % 8;
    const int rank = sourceIndex / 8;

    static constexpr int kingOffsets[8] = { 1, -1, 8, -8, 9, 7, -7, -9 };

    for (int offset : kingOffsets)
    {
        int target = sourceIndex + offset;
        if (target < 0 || target >= 64) continue;

        int targetFile = target % 8;
        int targetRank = target / 8;

        int fileDiff = abs(targetFile - file);
        int rankDiff = abs(targetRank - rank);

        if (fileDiff > 1 || rankDiff > 1) continue;

        bool isOpponent = white ? blackOccupied(target) : whiteOccupied(target);
        bool isEmpty = !occupied(target);
        if (!(isEmpty || isOpponent)) continue; // blocked by own piece

        // Don't move into check
        if (!causesCheck(sourceIndex, target, King))
        {
            out.push_back(target);
        }
    }

    // CASTLING: handled below (if you want castling support, see next section)
}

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

    const int king = getPieces(King, white)[0];
    bool inCheck = isIndexAttacked(king);

    // undo changes
    *moverBitboard = moverCopy;
    if (capturedBitboard) *capturedBitboard = capturedCopy;
    if (epCaptured && epCapturedBitboard) *epCapturedBitboard = epCapturedCopy;

    return inCheck; // true means illegal.
    
}

std::vector<int> Board::legalMoves(const int type, const int sourceIndex) 
{
    std::vector<int> moves;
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

    return moves;
}

std::vector<int> Board::legalMoves(const int sourceIndex)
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
