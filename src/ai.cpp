#include"ai.h"


Board& AI::decodeFen(std::string fen)
{
    /*
        rnbqkbnr\pppppppp\8\8\8\8\PPPPPPPP\RNBQKBNR w KQkq - 0 1

        lowercase - black
        uppercase - white
        \ - new rank
        numbers - skip x files to the right
        w - turn (white turn)
        KQ - white can castle king and queenside
        kq - ^ black
        '-' - no en passant, if there is en passant than itd be the square - 8 (so a2 -> a3 would be a3)

        NOT BEING CONSIDERED
        0 - halfmove clock
        1 - fullmove number    
    */

    Board b;
    b.wipeBoard();
    int rank = 7;
    int file = 0;
    bool whiteTurn;
    for (char c : fen)
    {
        //
        if (isdigit(c))
        {
            // this will just incrament the file UNLESS rank == 0?
            if (rank != 0)
            {
                file += c - '0';
            }
        }
        else
        {
            switch (c)
            {
                case ('/'):
                    /* code */
                    file = 0;
                    rank += 1;
                    break;

                default:
                    std::cerr << "\n\nDECODING FEN HAS BROKEN (probably an encoded one that u made)\nPLEASE VIEW THE 'decodeFen' METHOD INSIDE OF 'ai.cpp'\n\n";
                    exit(-1);
            }
            
        }
    }
    
}

