#ifndef TEST_CLASS_HEADER
#define TEST_CLASS_HEADER

#include "crtdbg.h"
#include <intrin.h>

#include"iostream"
#include"glad/glad.h"
#include"GLFW/glfw3.h"
#include"chrono"
#include"thread"

#include"ai.h"



#include"vao.h"
#include"vbo.h"
#include"window.h"
#include"texture.h"
#include"shaderProgram.h"


struct Board;

class Test
{
    public:
        Window window;
        Program program;
        VAO vao;
        const GLfloat quadData[16] = {
            //   quadPos,    aUv
            -1.0, 1.0, 0.0, 0.0,  // top      left
            1.0, 1.0, 1.0, 0.0,   // top      right
            -1.0, -1.0, 0.0, 1.0, // bottom   left
            1.0, -1.0, 1.0, 1.0,  // bottom   right
        };
        VBO globalVbo;
        VBO instanceVbo;

        const GLenum filter = GL_NEAREST;
        const GLenum format = GL_RGBA;
        const GLenum wrap = GL_CLAMP_TO_EDGE;

        // Textures
        Texture whitePawnTexture;
        Texture whiteKnightTexture;
        Texture whiteBishopTexture;
        Texture whiteRookTexture;
        Texture whiteQueenTexture;
        Texture whiteKingTexture;

        Texture blackPawnTexture;
        Texture blackKnightTexture;
        Texture blackBishopTexture;
        Texture blackRookTexture;
        Texture blackQueenTexture;
        Texture blackKingTexture;

        Texture whiteSquare;
        Texture blackSquare;

        // HUMAN PLAYER STUFF
        Texture opaqueGreenSquare;
        std::vector<std::array<float, 2>> data;
        std::vector<std::array<float, 2>> moveData; // used for overlay
        // int moveIndex = -1;
        bool human = false;
        int selectedPiece = -1;
        std::vector<Move> legalMoves;


        Test();
        void main();
        void draw(Board& b);
        void pauseDraw(Board* b);

    private:
        static const int tilesize = 64;
        const double TARGET_FPS = 40.0;
        const std::chrono::nanoseconds FRAME_DURATION = std::chrono::nanoseconds(static_cast<long long>(1000000000 / TARGET_FPS));
        bool paused = false;

        void toScreen(uint64_t& pieces, std::vector<std::array<float, 2>> &out);
        void renderPieces(uint64_t& pieces, VBO& vbo, const int& tilesize);

};


#endif