#include"ai.h"


Board& AI::getBoard()
{
    return board;
}

Board AI::decodeFen(std::string fen)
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
    b.disableCastling();

    int rank = 7;
    int file = 0;
    bool doneReadingPieces = false;

    bool startReadingTurn = false;
    bool doneReadingTurn = false;

    int castleSpaceCount = 0;
    bool startReadingCastle = false;
    bool doneReadingCastle = false;

    bool enPassantStart = false;
    bool enPassantDone = false;
    int enPassantFile = 0;
    int enPassantRank = 0;
    int enPassantIndex = -1;

    bool whiteTurn;
    for (char c : fen)
    {
        if (isdigit(c))
        {
            // this will just incrament the file UNLESS rank == 0?
            if (!doneReadingPieces)
            {
                file += c - '0';
            }
            if (enPassantStart && !enPassantDone)
            {
                enPassantRank = c - '0'; 
                               
                // convert everything to indexes
                enPassantIndex = board.indexOf(enPassantFile, enPassantRank);
            }
        }
        else
        {
            if (!doneReadingPieces)
            {
                int piece;
                bool skip = false;
                switch (c)
                {
                    case ('/'):
                        /* code */
                        file = 0;
                        rank += 1;
                        skip = true;
                        break;

                    case('n'):
                        piece = board.Knight;
                        break;
                    case('b'):
                        piece = board.Bishop;
                        break;
                    case('r'):
                        piece = board.Rook;
                        break;
                    case('q'):
                        piece = board.Queen;
                        break;
                    case('k'):
                        piece = board.King;
                        break;

                    case('N'):
                        piece = board.Knight;
                        break;
                    case('B'):
                        piece = board.Bishop;
                        break;
                    case('R'):
                        piece = board.Rook;
                        break;
                    case('Q'):
                        piece = board.Queen;
                        break;
                    case('K'):
                        piece = board.King;
                        break;
    
    
                    default:
                        std::cerr << "\n\nDECODING FEN HAS BROKEN (probably an encoded one that u made)\nPLEASE VIEW THE 'decodeFen' METHOD INSIDE OF 'ai.cpp'\n\n";
                        exit(-1);
                        break;
                }

                if (!skip)
                {
                    board.addPiece(board.indexOf(file, rank), piece, false);
                    file += 1;
                }
            }
            else if (startReadingTurn && !doneReadingTurn)
            {
                if (c == ' ')
                {
                    continue;
                }
                // we know the character is whoevers turn it is:
                whiteTurn = c == 'w';
                doneReadingTurn = true;
                startReadingCastle = true;
            }
            else if (startReadingCastle && !doneReadingCastle)
            {
                if (c == ' ')
                {
                    if (castleSpaceCount == 1)
                    {
                        doneReadingCastle = true;
                        enPassantStart = true;
                    }
                    castleSpaceCount++;
                    continue;
                }
                switch (c)
                {
                    case 'K':
                        board.whiteRooksMoved[1] = false;
                        break;
                    case 'Q':
                        board.whiteRooksMoved[0] = false;
                        break;
                        
                    case 'k':
                        board.blackRooksMoved[1] = false;
                        break;
                    case 'q':
                        board.blackRooksMoved[0] = false;
                        break;

                    case '-':
                        board.disableCastling();
                        break;

                    default:
                        std::cerr << "\n\nDECODING FEN HAS BROKEN (probably an encoded one that u made)\nPLEASE VIEW THE 'decodeFen' METHOD INSIDE OF 'ai.cpp'\n\n";
                        exit(-1);
                        break;                
                }
            }
            else if (enPassantStart && !enPassantDone)
            {
                switch(c)
                {
                    case 'a':
                        enPassantFile = 0;
                        break;
                    case 'b':
                        enPassantFile = 1;
                        break;
                    case 'c':
                        enPassantFile = 2;
                        break;
                    case 'd':
                        enPassantFile = 3;
                        break;
                    case 'e':
                        enPassantFile = 4;
                        break;
                    case 'f':
                        enPassantFile = 5;
                        break;
                    case 'g':
                        enPassantFile = 6;
                        break;
                    case 'h':
                        enPassantFile = 7;
                        break;
                    case '-':
                        enPassantDone = true;
                        break;
                    default:
                        std::cerr << "\n\nDECODING FEN HAS BROKEN (probably an encoded one that u made)\nPLEASE VIEW THE 'decodeFen' METHOD INSIDE OF 'ai.cpp'\n\n";
                        exit(-1);
                        break;

                }
            }
        }

        doneReadingPieces = file == 7 && rank == 0;
        startReadingTurn = !doneReadingPieces;
    }

    return b;
}

double AI::pieceValue(const int piece, const int index)
{
    switch (piece)
    {
        case board.Pawn:   return PST_PAWN[index];
        case board.Knight: return PST_KNIGHT[index];
        case board.Bishop: return PST_BISHOP[index];
        case board.Rook:   return PST_ROOK[index];
        case board.Queen:  return PST_QUEEN[index];
        default: return 0;
    }

}

double AI::eval()
{
    // double eval = 0;
    // for (int p = board.Pawn; p < board.King; p++)
    // {
    //     // white addition
    //     for (int idx : board.getPieces(p, true))
    //     {
    //         eval += pieceValue(p, idx);
    //     }
    //     // black subtraction
    //     for (int idx : board.getPieces(p, false))
    //     {
    //         eval -= pieceValue(p, idx);
    //     }
    // }

    // return eval;

    static const double materialValue[] = {0, 1.0, 3.0, 3.0, 5.0, 9.0};
    double eval = 0;
    for (int p = board.Pawn; p < board.King; ++p) {
        double matVal = materialValue[p];
        // Sum white pieces
        uint64_t bbW = *board.getBitboardRef(p, true);
        while (bbW) {
#ifdef _MSC_VER
            unsigned long idx;
            _BitScanForward64(&idx, bbW);
#else
            int idx = __builtin_ctzll(bbW);
#endif
            bbW &= (bbW - 1);
            eval += matVal + pieceValue(p, idx);  // material + PST
        }
        // Sum black pieces
        uint64_t bbB = *board.getBitboardRef(p, false);
        while (bbB) {
#ifdef _MSC_VER
            unsigned long idx;
            _BitScanForward64(&idx, bbB);
#else
            int idx = __builtin_ctzll(bbB);
#endif
            bbB &= (bbB - 1);
            eval -= matVal + pieceValue(p, idx);
        }
    }
    return eval;
}

double AI::minimax(int depth, bool white, Move& bestMoveAtRoot, double alpha, double beta)
{
    if (depth == 0 || board.isOver())
    {
        return eval();
    }

    double bestEval = !white ? INFINITY : -INFINITY;
    Move localBestMove(-1, -1, -1, false);
    std::vector<Move> moves;
    moves.reserve(64);

    for (int p = board.Pawn; p <= board.King; p++)
    {
        for (int sq : board.getPieces(p, white))
        {
            std::vector<Move> moves = board.legalMoves(p, sq);
            for (Move m : moves)
            {
                // moves.push_back(m);
                Undo undo;
                board.movePiece(m, &undo);
                Move dummy(-1,-1,-1,false);
                double eval = minimax(depth - 1, !white, dummy, alpha, beta);
                board.unmove(undo);

                if (white)
                {
                    if (eval > bestEval)
                    {
                        bestEval = eval;
                        localBestMove = m;
                    }
                    alpha = std::max(alpha, eval);
                }
                else 
                {
                    if (eval < bestEval)
                    {
                        bestEval = eval;
                        localBestMove = m;
                    }
                    beta = std::min(beta, eval);
                }

                if (beta <= alpha)
                {
                    break;
                }

            }
        }
    }

    // if (moves.empty())
    // {
    //     const int sq = board.getKingIndex(white);
    //     bool inCheck = board.causesCheck(sq, sq, board.King);
    //     if (inCheck)
    //     {
    //         const double MATE_SCORE = 10000000000.0;
    //         return white ? -MATE_SCORE - (SEARCH_DEPTH - depth) : MATE_SCORE + (SEARCH_DEPTH - depth);
    //     }
    //     return 0.0;
    // }

    // now we can search through EACH move and minimax again (alpha beta pruning!)
    // for (Move& move : moves)
    // {
    //     Undo undo;
    //     board.movePiece(move, &undo);
    //     Move dummy(-1,-1,-1,false);
    //     double eval = minimax(depth - 1, !white, dummy, alpha, beta);
    //     board.unmove(undo);

    //     if (white)
    //     {
    //         if (eval > bestEval)
    //         {
    //             bestEval = eval;
    //             localBestMove = move;
    //         }
    //         alpha = std::max(alpha, eval);
    //     }
    //     else 
    //     {
    //         if (eval < bestEval)
    //         {
    //             bestEval = eval;
    //             localBestMove = move;
    //         }
    //         beta = std::min(beta, eval);
    //     }

    //     if (beta <= alpha)
    //     {
    //         break;
    //     }
    // }

    if (depth == SEARCH_DEPTH)
    {
        bestMoveAtRoot = localBestMove;
    }

    return bestEval;
}


Move AI::search(bool whiteToMove)
{
    Move move(-1,-1,-1,false);
    minimax(SEARCH_DEPTH, whiteToMove, move, -INFINITY, INFINITY);
    return move;
}

void AI::runSelf()
{
    std::cout << "PRETEND LIKE THIS IS RUNNING A GAME!!\n";
}

void AI::runPlayer(Move& playerMove, bool movePlayer)
{
    Undo undo;
    if (movePlayer)
    {
        board.movePiece(playerMove, &undo);
    }
    else
    {
        std::cout << "Begginning search\n";
        auto start = std::chrono::high_resolution_clock::now();
        Move move = search(board.whiteTurn);
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Search Complete in " << duration << "milliseconds\n";
        if (move.sourceIndex == -1)
        {
            return;
        }
        board.movePiece(move, &undo);
    }
}
