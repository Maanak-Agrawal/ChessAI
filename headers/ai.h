#ifndef AI_CLASS_HEADER
#define AI_CLASS_HEADER

#include"board.h"
#include"fileapi.h"

/*
What needs to be done:
    1 - evalutaion 
    2 - search
    3 - UCI (so we can take in a bigass dat file with gm games for our ai to study, and for the telemetry stuff (i forget what its called))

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

class AI
{
    public:
        Board board;
        
        std::string encodeFen();
        Board& decodeFen(std::string fen);
        void runPlayer();
        void runSelf();

    private:
        // eval heatmaps

        double eval();
        void search();
};




#endif
