#ifndef AI_CLASS_HEADER
#define AI_CLASS_HEADER

#include"chrono"
#include "assert.h"

#include"vao.h"
#include"vbo.h"
#include"window.h"
#include"texture.h"
#include"shaderProgram.h"


#include"board.h"

/*
What needs to be done:
    1 - evalutaion 
    2 - search
    3 - FEN

Evaluation
    1 - heatmaps for each piece type
    2 - heatmaps for each STAGE of the game
    3 - way to determine what stage the game is in
    4 - needs to be quick

Search
    1 - dfs
    2 - Move/unmove (this should be easy given move)
    3 - alpha/beta pruning (basically, if the current eval is worse than the next eval STOP)
    4 - Logging games into a file to optimize

FEN
    1 - encoder:
        1 - take in board
        2 - decode each board into coordinates FROM the uint64_t
        3 - combine the various arrays into 1 array
        4 - take this array and convert to a string
    2 - decoder
        1 - take in string
        2 - traverse array character by character
        3 - store each position of each piece type into an array
        4 - convert arrays to bitboards
*/



struct TTEntry
{
    double eval;
    int depth;
    enum Type { EXACT, LOWERBOUND, UPPERBOUND } type;
};

class AI
{
    public:
        // transposition table (basically we just store the eval of a given position)
        std::unordered_map<uint64_t, TTEntry> transpositionTable;
        bool playerWhite = false;

        // std::string encodeFen();
        Board decodeFen(std::string fen);
        Board& getBoard();

        void runSelf();
        void runPlayer(Move& playerMove, const bool movePlayer);

    private:
        Board board;

        const double PAWN_VALUE     = 100.0;
        const double KNIGHT_VALUE   = 320.0;
        const double BISHOP_VALUE   = 330.0;
        const double ROOK_VALUE     = 500.0;
        const double QUEEN_VALUE    = 900.0;
        
        // piece square tables go here
        // ♙ Pawn
        static constexpr int PST_PAWN[64] =
        {
        0,   0,   0,   0,   0,   0,   0,   0,
        5,  10,  10, -10, -10,  10,  10,   5,
        5,  -5, -10,   0,   0, -10,  -5,   5,
        0,   0,   0,  20,  20,   0,   0,   0,
        5,   5,  10,  25,  25,  10,   5,   5,
        10,  10,  20,  30,  30,  20,  10,  10,
        50,  50,  50,  50,  50,  50,  50,  50,
        0,   0,   0,   0,   0,   0,   0,   0
        };

        // ♞ Knight
        static constexpr int PST_KNIGHT[64] =
        {
        -50,-40,-30,-30,-30,-30,-40,-50,
        -40,-20,  0,  5,  5,  0,-20,-40,
        -30,  5, 10, 20, 20, 10,  5,-30,
        -30,  0, 15, 25, 25, 15,  0,-30,
        -30,  0, 15, 25, 25, 15,  0,-30,
        -30,  5, 10, 20, 20, 10,  5,-30,
        -40,-20,  0,  5,  5,  0,-20,-40,
        -50,-40,-30,-30,-30,-30,-40,-50
        };

        // ♝ Bishop
        static constexpr int PST_BISHOP[64] =
        {
        -20,-10,-10,-10,-10,-10,-10,-20,
        -10,  5,  0,  0,  0,  0,  5,-10,
        -10, 10, 10, 10, 10, 10, 10,-10,
        -10,  0, 10, 12, 12, 10,  0,-10,
        -10,  5,  5, 10, 10,  5,  5,-10,
        -10,  0,  5, 10, 10,  5,  0,-10,
        -10,  0,  0,  0,  0,  0,  0,-10,
        -20,-10,-10,-10,-10,-10,-10,-20
        };

        // ♜ Rook
        static constexpr int PST_ROOK[64] =
        {
            0,  0,  0,  0,  0,  0,  0,  0,
            25, 25, 25, 25, 25, 25, 25, 25,
            0,  0, 10, 15, 15, 10,  0,  0,
            0,  0, 10, 15, 15, 10,  0,  0,
            0,  0, 10, 15, 15, 10,  0,  0,
            0,  0, 10, 15, 15, 10,  0,  0,
            -5,  0,  0,  0,  0,  0,  0, -5,
            0,  0,  0,  5,  5,  0,  0,  0
        };

        // ♛ Queen
        static constexpr int PST_QUEEN[64] =
        {
        -20,-10,-10, -5, -5,-10,-10,-20,
        -10,  0,  0,  0,  0,  0,  0,-10,
        -10,  0,  5,  5,  5,  5,  0,-10,
        -5,  0,  5,  5,  5,  5,  0, -5,
        0,  0,  5,  5,  5,  5,  0, -5,
        -10,  5,  5,  5,  5,  5,  0,-10,
        -10,  0,  0,  0,  0,  0,  0,-10,
        -20,-10,-10, -5, -5,-10,-10,-20
        };

        // ♚ King (midgame)
        static constexpr int PST_KING[64] =
        {
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -20,-30,-30,-40,-40,-30,-30,-20,
        -10,-20,-20,-20,-20,-20,-20,-10,
        20, 20,  0,  0,  0,  0, 20, 20,
        30, 30, 10,  0,  0, 10, 30, 30,
        30, 40, 20,  0,  0, 20, 40, 30
        };

        
        const int SEARCH_DEPTH = 5;

        double eval();
        double pieceValue(const int piece, int index, const bool white);
        Move search(const bool whiteToMove);
        double minimax(int depth, bool maximizingPlayer, Move& bestMoveAtRoot, double alpha, double beta);
};

#endif