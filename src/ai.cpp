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

double AI::pieceValue(const int piece, int index, const bool white)
{
    if (!white)
    {
        index = 63 - index;
    }

    switch (piece)
    {
        case board.Pawn:   return PST_PAWN[index] + PAWN_VALUE;
        case board.Knight: return PST_KNIGHT[index] + KNIGHT_VALUE;
        case board.Bishop: return PST_BISHOP[index] + BISHOP_VALUE;
        case board.Rook:   return PST_ROOK[index] + ROOK_VALUE;
        case board.Queen:  return PST_QUEEN[index] + QUEEN_VALUE;
        case board.King:   return PST_KING[index];
        default: return 0;
    }

}

double AI::eval()
{
    double eval = 0;
    for (int p = board.Pawn; p <= board.King; p++)
    {
        // white addition
        for (int idx : board.getPieces(p, true))
        {
            eval += pieceValue(p, idx, true);
        }
        // black subtraction
        for (int idx : board.getPieces(p, false))
        {
            eval -= pieceValue(p, idx, false);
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

    // auto it = transpositionTable.find(board.zobristHash);
    // if (it != transpositionTable.end() && it->second.depth >= depth)
    // {
    //     TTEntry entry = it->second;
    //     if (entry.type == TTEntry::EXACT)
    //     {
    //         return entry.eval;
    //     }
    //     else if (entry.type == TTEntry::LOWERBOUND && entry.eval > alpha)
    //     {
    //         alpha = entry.eval;
    //     }
    //     else if (entry.type == TTEntry::UPPERBOUND && entry.eval < beta)
    //     {
    //         beta = entry.eval;
    //     }

    //     if (alpha >= beta)
    //     {
    //         return entry.eval;
    //     }
    // }

    double bestEval = white ? -INFINITY : INFINITY;
    double originalAlpha = alpha;
    double originalBeta = beta;

    Move localBest(-1, -1, -1, false);
    Move dummy(-1, -1, -1, false);
    for (int p = board.Pawn; p <= board.King; p++)
    {
        for (int sq : board.getPieces(p, white))
        {
            std::vector<Move> moves = board.legalMoves(p, sq);
            if (moves.size() == 0)
            {
                continue;
            }
            int i = 0;
            for (Move& m : moves)
            {
                // if (m.white != board.whiteTurn || m.sourceIndex != sq || board.whiteOccupied(m.sourceIndex) != m.white)
                if (m.white != board.whiteTurn)
                {
                    i++;
                    continue;
                }
            }
            if (i == moves.size())
            {
                std::cout << "INCORRECT PIECE COLOR\n";
                std::cout << "\tpiece: " << p << '\n';
                std::cout << "\tsq: " << sq << '\n';
                std::cout << "Correct color: " << board.whiteTurn << "\tColor recieved: " << moves[0].white << '\n';
                std::cout << "Color requested: " << white << "\tColor we SHOULD have requested: " << board.whiteTurn << '\n';

                std::cout << "Move at index 0\n";
                std::cout << "\tSource: " << moves[0].sourceIndex << "\n";
                std::cout << "\tDestination: " << moves[0].destinationIndex << "\n";
                std::cout << "\tPiece: " << moves[0].piece << "\n";
                std::cout << "\tMove Type: " << moves[0].type << "\n";
                std::cout << "\tColor " << (moves[0].white ? "white" : "black") << "\n";
            }

            

            // prioritize captures and checks
            std::sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
                if (a.type == Move::Capture && b.type != Move::Capture) return true;
                if (a.type != Move::Capture && b.type == Move::Capture) return false;
                if (a.type == Move::Check && b.type != Move::Check) return true;
                return false;
            });

            for (Move& m : moves)
            {
                Undo undo;
                uint64_t before = board.zobristHash;
                board.movePiece(m, &undo);
                // if this triggers then the move generated is the wrong color
                if (!(undo.movedPiece == board.Pawn || undo.movedPiece == board.Knight || undo.movedPiece == board.Bishop || undo.movedPiece == board.Rook || undo.movedPiece == board.Queen ||undo.movedPiece == board.King))
                {
                    std::cout << "test\n";
                    continue;
                }
                double eval = minimax(depth - 1, board.whiteTurn, dummy, alpha, beta);
                if (undo.capturedPiece)
                {
                    eval -= undo.capturedPiece - m.piece;
                }
                board.unmove(undo);

                assert(board.zobristHash == before && "zobrist hash failed to be reconstructed.");

                if (white)
                {
                    if (eval > bestEval)
                    {
                        bestEval = eval;
                        localBest = m;
                    }

                    alpha = std::max(alpha, eval);
                }
                else
                {
                    if (eval < bestEval)
                    {
                        bestEval = eval;
                        localBest = m;
                    }

                    beta = std::min(beta, eval);
                }

                if (alpha >= beta)
                {
                    break;
                }
            }
        }
    }

    // TTEntry::Type type = TTEntry::EXACT;
    // if (bestEval <= originalAlpha) 
    // {
    //     type = TTEntry::UPPERBOUND;
    // }
    // else if (bestEval >= originalBeta)
    // {
    //     type = TTEntry::LOWERBOUND;
    // } 
    // transpositionTable[board.zobristHash] = {bestEval, depth, type};

    if (depth == SEARCH_DEPTH)
    {
        bestMoveAtRoot = localBest;
    }

    return bestEval;
}


Move AI::search(const bool whiteToMove)
{
    Move move(-1,-1,-1,false);
    minimax(SEARCH_DEPTH, whiteToMove, move, -INFINITY, INFINITY);
    return move;
}

void AI::runSelf()
{
    Undo undo;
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

void AI::runPlayer(Move& playerMove, const bool movePlayer)
{
    Undo undo;
    if (movePlayer)
    {
        std::cout << "Moving player\n";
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
