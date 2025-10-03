#ifndef VAO_CLASS_HEADER
#define VAO_CLASS_HEADER
#include<glad/glad.h>
#include<vector>
#include<sstream>
#include<string>
#include<utility>
#include<stdexcept>
#include"vbo.h"

class VAO
{
    public:
        GLuint ID;
        VAO();

        /**
         * @brief Links a vertex attribute to this VAO
         * @param layout index of the attribute (1, 2, 3, etc.). This is specified wherever the 'in' is in the vertex shader.
         * @param numComponents Number of components (2 for vec2, 3 for vec3, etc.)
         * @param type Data type (GL_FLOAT, GL_INT, etc.)
         * @param stride Stride in bytes (essentially how much data the vbo will be storing. if a vbo stores 6 floats, then itll be sizeof(float) * 6.)
         * @param offset Pointer offset from the start of each vertex (the number of bytes ahead this is located. So if we have 2 floats before this attribute, itd be (void*) 2 * sizeof(float))
         */
        void linkAttrib(const GLuint layout, const GLuint numComponents, const GLenum type, const GLsizeiptr stride, const void* offset) const;

        /**
         * @brief This specifies how many instances will share an 'in' value.
         * @param layout The attribute index in the 'in' (so 0 means the 0th attribute will be modified)
         * @param divisor How many instances share this (1 means every instance has a unique value, 0 means all share, N means every nth instance shares)
         */
        void setAttribDivisor(const GLuint layout, const GLuint divisor) const;

        /**
         * @brief Binds the VAO for usage (so the GPU uses the formats specified in this VAO)
         */
        void bind() const;

        /**
         * @brief Unbinds the VAO for usage
         */
        void unbind() const;

        /**
         * @brief Cleans the memory up.
         */
        void release();
};


#endif