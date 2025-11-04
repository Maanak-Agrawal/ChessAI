#include "iostream"
#include"glad/glad.h"
#include"GLFW/glfw3.h"
#include"chrono"
#include"thread"

#include"vao.h"
#include"vbo.h"
#include"window.h"
#include"texture.h"
#include"shaderProgram.h"

#include"board.h"

#define OFFSETX tilesize + tilesize / 2
#define OFFSETY tilesize + tilesize / 2

void toScreen(uint64_t& pieces, const int& tilesize, std::vector<std::array<float, 2>> &out)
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

void renderPieces(uint64_t& pieces, VBO& vbo, const int& tilesize)
{
    std::vector<std::array<float, 2>> data;
    toScreen(pieces, tilesize, data);

    vbo.replace((void*)data.data(), (GLsizeiptr)(data.size()* sizeof(std::array<float, 2>)));

    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<int>(data.size()));
}

int main()
{
    const int tilesize = 64;
    const double TARGET_FPS = 4.0;
    const std::chrono::nanoseconds FRAME_DURATION = std::chrono::nanoseconds(static_cast<long long>(1000000000 / TARGET_FPS));
    auto last_frame_time = std::chrono::high_resolution_clock::now();

    glfwInit();
    
    Window window(4, 3, 10 * tilesize, 10 * tilesize, "Chess Engine");
    window.setContextCurrent();
    window.bind();
    
    Program program("../openglCode/shaders/vertex.vert", "../openglCode/shaders/fragment.frag");
    program.bind();
    program.setUniform("screenSize", glm::vec2({window.getWidth(), window.getHeight()}));
    program.setUniform("size", glm::vec2(tilesize));
    program.setUniform("tex", 0);
    
    // global vbo (data wise)
    VAO vao;
    vao.bind();
    
    GLfloat quadData[] = {
        //   quadPos,    aUv
        -1.0, 1.0, 0.0, 0.0,  // top      left
        1.0, 1.0, 1.0, 0.0,   // top      right
        -1.0, -1.0, 0.0, 1.0, // bottom   left
        1.0, -1.0, 1.0, 1.0,  // bottom   right
    };

    VBO globalVbo((void*)quadData, (GLsizeiptr)sizeof(quadData), GL_STATIC_DRAW);
    globalVbo.bind();

    vao.linkAttrib(0, 2, GL_FLOAT, sizeof(float) * 4, (void*)0);
    vao.linkAttrib(1, 2, GL_FLOAT, sizeof(float) * 4, (void*)(sizeof(float) * 2));
    
    vao.setAttribDivisor(0, 0);
    vao.setAttribDivisor(1, 0);
    
    globalVbo.unbind();
    
    // each piece shares this vbo, they just replace the data, or i have 1 vbo PER piece type?, 1 vbo global its easier.
    VBO instanceVbo((void*)0, (GLsizeiptr)(sizeof(float) * 128), GL_DYNAMIC_DRAW);
    instanceVbo.bind();
    
    vao.linkAttrib(2, 2, GL_FLOAT, sizeof(float) * 2, (void*)0);
    vao.setAttribDivisor(2, 1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // OKAY DONE WITH ALL THE OPENGL SETUP! NOW MOVING ONTO THE CHESS SETUP!
    Board board;

    // make textures here
    const GLenum filter = GL_NEAREST;
    const GLenum format = GL_RGBA;
    const GLenum wrap = GL_CLAMP_TO_EDGE;

    Texture whitePawnTexture("../images/wP.png", format, wrap, filter);
    Texture whiteKnightTexture("../images/wN.png", format, wrap, filter);
    Texture whiteBishopTexture("../images/wB.png", format, wrap, filter);
    Texture whiteRookTexture("../images/wR.png", format, wrap, filter);
    Texture whiteQueenTexture("../images/wQ.png", format, wrap, filter);
    Texture whiteKingTexture("../images/wK.png", format, wrap, filter);

    Texture blackPawnTexture("../images/bP.png", format, wrap, filter);
    Texture blackKnightTexture("../images/bN.png", format, wrap, filter);
    Texture blackBishopTexture("../images/bB.png", format, wrap, filter);
    Texture blackRookTexture("../images/bR.png", format, wrap, filter);
    Texture blackQueenTexture("../images/bQ.png", format, wrap, filter);
    Texture blackKingTexture("../images/bK.png", format, wrap, filter);

    Texture whiteSquare(1, 1, 0.95 * 255, 0.85 * 255, 0.71 * 255, 255, format, wrap, filter);
    Texture blackSquare(1, 1, 0.71 * 255, 0.53 * 255, 0.39 * 255, 255, format, wrap, filter);
    Texture opaqueGreenSquare(1, 1, 0.46 * 255, 0.59 * 255, 0.35 * 255, 255, format, wrap, filter);
    std::vector<std::array<float, 2>> data;
    std::vector<std::array<float, 2>> moveData; // used for overlay
    // int moveIndex = -1;
    bool overlayOn = false;

    int selectedPiece = -1;
    std::vector<Move> legalMoves;

    // // temp moves for testing
    // board.whitePawns    &= ~(1ULL << 11);
    // board.whitePawns    |= (1ULL << 27);
    
    // board.whitePawns    &= ~(1ULL << 9);
    // board.whitePawns    |= (1ULL << 25);

    // board.whiteBishops &= ~(1ULL << 2);
    // board.whiteBishops |= (1ULL << 18);

    // board.whiteQueens &= ~(1ULL << 3);
    // board.whiteQueens |= (1ULL << 19);

    // board.whiteKnights &= ~(1ULL << 1);
    // board.whiteKnights |= (1ULL << 16);

    // main loop
    while (!window.shouldClose())
    {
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
        renderPieces(board.whitePawns, instanceVbo, tilesize);
        
        blackPawnTexture.bind(0);
        renderPieces(board.blackPawns, instanceVbo, tilesize);
        
        whiteKnightTexture.bind(0);
        renderPieces(board.whiteKnights, instanceVbo, tilesize);
        
        blackKnightTexture.bind(0);
        renderPieces(board.blackKnights, instanceVbo, tilesize);
        
        whiteBishopTexture.bind(0);
        renderPieces(board.whiteBishops, instanceVbo, tilesize);
        
        blackBishopTexture.bind(0);
        renderPieces(board.blackBishops, instanceVbo, tilesize);
        
        whiteRookTexture.bind(0);
        renderPieces(board.whiteRooks, instanceVbo, tilesize);
        
        blackRookTexture.bind(0);
        renderPieces(board.blackRooks, instanceVbo, tilesize);

        whiteQueenTexture.bind(0);
        renderPieces(board.whiteQueens, instanceVbo, tilesize);
        
        blackQueenTexture.bind(0);
        renderPieces(board.blackQueens, instanceVbo, tilesize);
        
        whiteKingTexture.bind(0);
        renderPieces(board.whiteKings, instanceVbo, tilesize);
        
        blackKingTexture.bind(0);
        renderPieces(board.blackKings, instanceVbo, tilesize);

        // re-writing the human playable stuff (because it needs work)
        bool held = glfwGetMouseButton(window.get(), GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        double mx;
        double my;
        glfwGetCursorPos(window.get(), &mx, &my);
        my = window.getHeight() - my;
        mx = (int)((mx - OFFSETX - tilesize / 2) / tilesize);
        my = (int)((my - OFFSETY - tilesize / 2) / tilesize);

        if (held)
        {

            // std::cout << "(" << mx << ", " << my << ")\n";

            // demorgans law this later on (i think compiler auto does that)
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
                            // we CAN move, so make it and then unselect the piece.
                            board.movePiece(move);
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
                    legalMoves = board.legalMovesRef(moveIndex);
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
        // else
        // {
        //     std::cout << "Selected piece (index) " << selectedPiece << '\n';
        // }

        // always draw all the legal move dots.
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
        window.poll();


        auto current_frame_time = std::chrono::high_resolution_clock::now();
        auto elapsed_time = current_frame_time - last_frame_time;

        if (elapsed_time <= FRAME_DURATION)
        {
            std::this_thread::sleep_until(last_frame_time + FRAME_DURATION);
        }
        
        if (board.checkmate(true))
        {
            std::cout << "\n\n\n\nBlack won!";
            break;
        }
        if (board.checkmate(false))
        {
            std::cout << "\n\n\n\nWhite won!";
            break;
        }

        if (board.stalemate(false) || board.stalemate(true))
        {
            std::cout << "\n\n\n\nDraw! nobody wins.";
            break;
        }
    }
    window.release();
    vao.release();
    globalVbo.release();
    glfwTerminate();
    return 0;
}
