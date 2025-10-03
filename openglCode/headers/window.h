#ifndef WINDOW_CLASS_HEADER
#define WINDOW_CLASS_HEADER
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<array>

class Window
{
    public:

        /**
         * @brief Creates a window using GLFW and defines the version opengl uses along with the window's name.
         * @param major The major version opengl uses (the first number. like 4 in 4.3
         * @param minor The minor version opengl uses (the second number. like 3 in 4.3)
         * @param winWidth The width of the window
         * @param winHeight The height of the window
         * @param name The name of the window.
         */
        Window(const int major, const int minor, const int winWidth, const int winHeight, const char* name);
        
        /**
         * @brief Binds the window.
         */
        void bind();

        /**
         * @brief Gets the window
         */
        GLFWwindow* get() const;

        /**
         * @brief Returns whether or not the window should close
         */
        bool shouldClose() const;

        /**
         * @brief Gets the size of the window
         */
        std::array<int,2> getSize() const;

        /**
         * @brief Gets the width of the window
         */
        const int getWidth() const;

        /**
         * @brief Gets the height of the window
         */
        const int getHeight() const;

        /** 
         * @brief Sets the window to be the current context and fixes rendering.
         */
        void setContextCurrent() const;

        /** 
         * @brief swaps the buffer being used.
         */
        void swapBuffers() const;

        /** 
         * @brief polls events
         */
        void poll() const;

        /** 
         * @brief cleans up memory from the window
         */
        void release();

    private:
        GLFWwindow* window;
        const int width;
        const int height;
};




#endif