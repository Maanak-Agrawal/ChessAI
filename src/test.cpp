#define _CRTDBG_MAP_ALLOC
#include "test.h"

#define OFFSETX Test::tilesize + Test::tilesize / 2
#define OFFSETY Test::tilesize + Test::tilesize / 2


void Test::toScreen(uint64_t& pieces, std::vector<std::array<float, 2>> &out)
{
    uint64_t bitboard = pieces;

    while (bitboard) {
        unsigned long index;  // DWORD, 32-bit, but MSVC uses this param
        _BitScanForward64(&index, bitboard);  // index = position of least significant set bit
        
        float x = static_cast<float>((index % 8) * tilesize + OFFSETX);
        float y = static_cast<float>((index / 8) * tilesize + OFFSETY);
        out.push_back({x, y});
        
        bitboard &= bitboard - 1;  // clear the least significant bit
    }
}

void Test::renderPieces(uint64_t& pieces, VBO& vbo, const int& tilesize)
{
    std::vector<std::array<float, 2>> data;
    toScreen(pieces, data);

    vbo.replace((void*)data.data(), (GLsizeiptr)(data.size()* sizeof(std::array<float, 2>)));

    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<int>(data.size()));
}

Test::Test() 
:   window(4, 3, 10 * tilesize, 10 * tilesize, "Chess Engine"),
    program("../openglCode/shaders/vertex.vert", "../openglCode/shaders/fragment.frag"),
    vao(),
    globalVbo((void*)quadData, (GLsizeiptr)sizeof(quadData), GL_STATIC_DRAW),
    instanceVbo((void*)0, (GLsizeiptr)(sizeof(float) * 128), GL_DYNAMIC_DRAW),
    whitePawnTexture("../images/wP.png", format, wrap, filter),
    whiteKnightTexture("../images/wN.png", format, wrap, filter),
    whiteBishopTexture("../images/wB.png", format, wrap, filter),
    whiteRookTexture("../images/wR.png", format, wrap, filter),
    whiteQueenTexture("../images/wQ.png", format, wrap, filter),
    whiteKingTexture("../images/wK.png", format, wrap, filter),
    blackPawnTexture("../images/bP.png", format, wrap, filter),
    blackKnightTexture("../images/bN.png", format, wrap, filter),
    blackBishopTexture("../images/bB.png", format, wrap, filter),
    blackRookTexture("../images/bR.png", format, wrap, filter),
    blackQueenTexture("../images/bQ.png", format, wrap, filter),
    blackKingTexture("../images/bK.png", format, wrap, filter),
    whiteSquare(1, 1, 0.95 * 255, 0.85 * 255, 0.71 * 255, 255, format, wrap, filter),
    blackSquare(1, 1, 0.71 * 255, 0.53 * 255, 0.39 * 255, 255, format, wrap, filter),
    opaqueGreenSquare(1, 1, 0.46 * 255, 0.59 * 255, 0.35 * 255, 255, format, wrap, filter)
{
    window.setContextCurrent();
    window.bind();

    program.bind();
    program.setUniform("screenSize", glm::vec2({window.getWidth(), window.getHeight()}));
    program.setUniform("size", glm::vec2(tilesize));
    program.setUniform("tex", 0);

    vao.bind();
    globalVbo.bind();

    vao.linkAttrib(0, 2, GL_FLOAT, sizeof(float) * 4, (void*)0);
    vao.linkAttrib(1, 2, GL_FLOAT, sizeof(float) * 4, (void*)(sizeof(float) * 2));

    vao.setAttribDivisor(0, 0);
    vao.setAttribDivisor(1, 0);

    globalVbo.unbind();

    instanceVbo.bind();

    vao.linkAttrib(2, 2, GL_FLOAT, sizeof(float) * 2, (void*)0);
    vao.setAttribDivisor(2, 1);

    instanceVbo.unbind();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);    
}

void Test::main()
{
    AI ai;
    Board& board = ai.getBoard();
    // board.test = this;

    auto last_frame_time = std::chrono::high_resolution_clock::now();
    while(!window.shouldClose())
    {
        if (!paused)
        {
            // FIND THE PLAYERS MOVE:
            if (human)
            {
                if (glfwGetMouseButton(window.get(), GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
                {
                    double mx;
                    double my;
                    glfwGetCursorPos(window.get(), &mx, &my);
                    my = window.getHeight() - my;
                    mx = (int)((mx - OFFSETX - tilesize / 2) / tilesize);
                    my = (int)((my - OFFSETY - tilesize / 2) / tilesize);
                    if (!(mx > 7 || my > 7 || mx < 0 || my < 0))
                    {
                        // convert to an index
                        int moveIndex = board.indexOf(mx, my);
                        if (selectedPiece != -1)
                        {
                            // check if we can move to the selected index:
                            for (Move &move : legalMoves)
                            {
                                if (move.destinationIndex == moveIndex)
                                {
                                    // we CAN move, so move player, move ai, then unselect
                                    ai.runPlayer(move, true);
                                    ai.runPlayer(move, false);
                                    selectedPiece = -1;
                                    break;
                                }
                            }
        
                            if (selectedPiece != moveIndex)
                            {
                                selectedPiece = -1;
                            }
                        }
                        else
                        {
                            legalMoves = board.legalMoves(moveIndex);
                            if (legalMoves.size() > 0)
                            {
                                selectedPiece = moveIndex;
                            }
                            else
                            {
                                moveData.clear();
                                selectedPiece = -1;
                            }
                        }
                    }
                }
            }    
            else 
            {
                if (glfwGetMouseButton(window.get(), GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
                {
                    ai.runSelf();
                }
            }
            
            draw(board);

            window.poll();

            auto current_frame_time = std::chrono::high_resolution_clock::now();
            auto elapsed_time = current_frame_time - last_frame_time;

            if (elapsed_time <= FRAME_DURATION)
            {
                std::this_thread::sleep_until(last_frame_time + FRAME_DURATION);
            }

        }
        else if (glfwGetMouseButton(window.get(), GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
        {
            paused = false;
        }
    }

    instanceVbo.release();
    globalVbo.release();
    vao.release();
    window.release();

    whitePawnTexture.release();
    whiteKnightTexture.release();
    whiteBishopTexture.release();
    whiteRookTexture.release();
    whiteQueenTexture.release();
    whiteKingTexture.release();
    
    blackPawnTexture.release();
    blackKnightTexture.release();
    blackBishopTexture.release();
    blackRookTexture.release();
    blackQueenTexture.release();
    blackKingTexture.release();

    whiteSquare.release();
    blackSquare.release();
    opaqueGreenSquare.release();

    std::cout << ai.transpositionTable.size();            
}

void Test::draw(Board& b)
{
    // render stuff
    glClearColor(0.46f, 0.59f, 0.35f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    blackSquare.bind(0);
    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            if (((x + y) % 2 == 0))
            data.push_back({(float)x * tilesize + OFFSETX, (float)y * tilesize + OFFSETY});
        }
    }
    instanceVbo.replace((void*)data.data(), (GLsizeiptr)(data.size() * sizeof(std::array<float, 2>)));
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<int>(data.size()));
    data.clear();

    whiteSquare.bind(0);
    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            if (((x + y) % 2 != 0))
            data.push_back({(float)x * tilesize + OFFSETX, (float)y * tilesize + OFFSETY});
        }
    }
    instanceVbo.replace((void*)data.data(), (GLsizeiptr)(data.size() * sizeof(std::array<float, 2>)));
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<int>(data.size()));
    data.clear();

    whitePawnTexture.bind(0);
    renderPieces(b.whitePawns, instanceVbo, tilesize);

    blackPawnTexture.bind(0);
    renderPieces(b.blackPawns, instanceVbo, tilesize);

    whiteKnightTexture.bind(0);
    renderPieces(b.whiteKnights, instanceVbo, tilesize);

    blackKnightTexture.bind(0);
    renderPieces(b.blackKnights, instanceVbo, tilesize);

    whiteBishopTexture.bind(0);
    renderPieces(b.whiteBishops, instanceVbo, tilesize);

    blackBishopTexture.bind(0);
    renderPieces(b.blackBishops, instanceVbo, tilesize);

    whiteRookTexture.bind(0);
    renderPieces(b.whiteRooks, instanceVbo, tilesize);

    blackRookTexture.bind(0);
    renderPieces(b.blackRooks, instanceVbo, tilesize);

    whiteQueenTexture.bind(0);
    renderPieces(b.whiteQueens, instanceVbo, tilesize);

    blackQueenTexture.bind(0);
    renderPieces(b.blackQueens, instanceVbo, tilesize);

    whiteKingTexture.bind(0);
    renderPieces(b.whiteKings, instanceVbo, tilesize);

    blackKingTexture.bind(0);
    renderPieces(b.blackKings, instanceVbo, tilesize);

    // render the moves:
    if (legalMoves.size() > 0)
    {
        program.setUniform("size", glm::vec2(tilesize / 5));
        opaqueGreenSquare.bind(0);
        moveData.clear();
        for (Move &move : legalMoves)
        {
            std::array<float, 2> pos = {
                (float)(move.destinationIndex % 8) * tilesize + OFFSETX,
                (float)(move.destinationIndex / 8) * tilesize + OFFSETY
            };
            moveData.push_back(pos);
        }
        instanceVbo.replace((void*)moveData.data(), (GLsizeiptr)(moveData.size() * sizeof(std::array<float, 2>)));
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<int>(moveData.size()));
        program.setUniform("size", glm::vec2(tilesize));
    }

    window.swapBuffers();
}

void Test::pauseDraw(Board* b)
{
    draw(*b);
    paused = true;
}



