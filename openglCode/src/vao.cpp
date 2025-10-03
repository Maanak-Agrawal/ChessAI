#include"vao.h"


VAO::VAO()
{
    glGenVertexArrays(1, &ID);
}

void VAO::linkAttrib(const GLuint layout, const GLuint numComponents, const GLenum type, const GLsizeiptr stride, const void* offset) const
{
    glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(layout);
}

void VAO::setAttribDivisor(const GLuint layout, const GLuint divisor) const
{
    glVertexAttribDivisor(layout, divisor);
}

void VAO::bind() const
{
    glBindVertexArray(ID);
}

void VAO::unbind() const
{
    glBindVertexArray(0);
}

void VAO::release()
{
    glDeleteVertexArrays(1, &ID);
}
