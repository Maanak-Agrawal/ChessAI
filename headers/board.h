#ifndef BOARD_STRUCT_HEADER
#define BOARD_STRUCT_HEADER

#include"iostream"
#include"vector"
#include"algorithm"
#include"intrin.h"

#include"move.h"

struct Board
{
    uint64_t whitePawns   = 0x000000000000FF00ULL;
    uint64_t whiteBishops = 0x0000000000000024ULL;
    uint64_t whiteKnights = 0x0000000000000042ULL;
    uint64_t whiteRooks   = 0x0000000000000081ULL;
    uint64_t whiteQueens  = 0x0000000000000008ULL;
    uint64_t whiteKings   = 0x0000000000000010ULL;
    
    uint64_t blackPawns   = 0x00FF000000000000ULL;
    uint64_t blackKnights = 0x4200000000000000ULL;
    uint64_t blackBishops = 0x2400000000000000ULL;
    uint64_t blackRooks   = 0x8100000000000000ULL;
    uint64_t blackQueens  = 0x0800000000000000ULL;
    uint64_t blackKings   = 0x1000000000000000ULL;

    static constexpr int Pawn = 0;
    static constexpr int Knight = 1;
    static constexpr int Bishop = 2;
    static constexpr int Rook = 3;
    static constexpr int Queen = 4;
    static constexpr int King = 5;

    bool whiteKingMoved = false;
    bool whiteRooksMoved[2] = {false, false};

    bool blackKingMoved = false;
    bool blackRooksMoved[2] = {false, false};


    int enPassantSquare = -1; // this will be set to the index of a pawn that can be en passanted.
    bool whiteTurn = true;

    static std::vector<int> bitboardToIndices(uint64_t bitboard);

    std::vector<int> getPieces(int pieceType, bool white) const;

    uint64_t* getBitboardRef(int piece, bool white);

    uint64_t allWhite() const;

    uint64_t allBlack() const;

    uint64_t allPieces() const;

    bool kingMoved(bool white) const;

    
    bool occupied(const int index) const;

    bool whiteOccupied(const int index) const;

    bool blackOccupied(const int index) const;

    bool isIndexAttacked(const int index) const;

    bool detectCapture(int destinationIndex, bool moverWhite, int &capturedPieceType);

    int indexOf(int x, int y) const;

    
    // BEFORE REFACTORING
    void movePiece(uint64_t& bitboard, const int sourceIndex, const int destinationIndex);

    void movePiece(const int sourceIndex, const int destinationIndex);

    // AFTER REFACTORING
    void movePiece(Move move);

    // BEFORE REFACTORING
    void pawnLegalMoves(const int sourceIndex, std::vector<int>& out);

    void bishopLegalMoves(const int sourceIndex, std::vector<int>& out, const int piece);

    void rookLegalMoves(const int sourceIndex, std::vector<int>& out, const int piece);

    void knightLegalMoves(const int sourceIndex, std::vector<int>& out);

    void kingLegalMoves(const int sourceIndex, std::vector<int>& out);

    // AFTER REFACTORING
    void pawnLegalMovesRef(const int sourceIndex, std::vector<Move>& out);

    void bishopLegalMovesRef(const int sourceIndex, std::vector<Move>& out, const int piece);

    void rookLegalMovesRef(const int sourceIndex, std::vector<Move>& out, const int piece);

    void knightLegalMovesRef(const int sourceIndex, std::vector<Move>& out);

    void kingLegalMovesRef(const int sourceIndex, std::vector<Move>& out);

    bool causesCheck(const int sourceIndex, const int destinationIndex, const int piece);

    bool stalemateInternal(const bool white);
    bool stalemate(const bool white);
    bool checkmate(const bool white);

    // BEFORE REFACTORING
    std::vector<int> legalMoves(const int type, const int sourceIndex);

    std::vector<int> legalMoves(const int sourceIndex);
    
    // AFTER REFACTORING
    std::vector<Move> legalMovesRef(const int type, const int sourceIndex);

    std::vector<Move> legalMovesRef(const int sourceIndex);

    Move generateMove(const int sourceIndex, const int destIndex, const int pieceType, bool white, Move::MoveType moveType);
    Move generateMove(const int sourceIndex, const int destIndex, const int pieceType, bool white, Move::MoveType moveType, const int capturedType);

    // FOR THE FEN DECODING
    void addPiece(const int index);
    void wipeBoard();

};

#endif