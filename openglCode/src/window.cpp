#include"window.h"
#include<iostream>


Window::Window(const int major, const int minor, const int winWidth, const int winHeight, const char* name)
: width(winWidth), height(winHeight)
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(width, height, name, nullptr, nullptr);
    if (!window)
    {
        std::cout << "WINDOW CREATION FAILED\n";
    }

    setContextCurrent();
    gladLoadGL();
    bind();
}

void Window::bind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, width, height);
}

GLFWwindow* Window::get() const
{
    return window;
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(window);
}

std::array<int, 2> Window::getSize() const
{
    return {width, height};
}

const int Window::getWidth() const
{
    return width;
}

const int Window::getHeight() const
{
    return height;
}

void Window::setContextCurrent() const
{
    glfwMakeContextCurrent(window);
}

void Window::swapBuffers() const
{
    glfwSwapBuffers(window);
}

void Window::poll() const
{
    glfwPollEvents();
}

void Window::release()
{
    glfwDestroyWindow(window);
}
