#include"vbo.h"

VBO::VBO(const void* data, const GLsizeiptr size, const GLenum vboUsage)
: bytesSize(size), usage(vboUsage)
{

    glGenBuffers(1, &ID);
    glBindBuffer(GL_ARRAY_BUFFER, ID);
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

VBO::VBO()
{
    std::cerr << "DO NOT USE THE DEFAULT CONSTRUCTOR OF VBO!!";
}

void VBO::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, ID);
}

void VBO::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::release()
{
    glDeleteBuffers(1, &ID);
}

void VBO::orphan(const GLsizeiptr size)
{
    bytesSize = size;
    bind();
    glBufferData(GL_ARRAY_BUFFER, size, nullptr, usage);
}

void VBO::replace(const void* data, const GLsizeiptr size)
{
    bind();
    glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
}

bool VBO::fits(const GLsizeiptr dataSize) const
{
    return dataSize < bytesSize;
}




