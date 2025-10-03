#ifndef VBO_CLASS_HEADER
#define VBO_CLASS_HEADER
#include<glad/glad.h>
#include<iostream>

class VBO
{
    public:
        GLuint ID;
        
        /**
         * @brief Creates a VBO object
         * @param data The data you want to send to the gpu to boot
         * @param VBOUsage how you plan to use the VBO. (see GLenum documentation)
         */
        VBO(const void* data, const GLsizeiptr size, const GLenum VBOUsage);

        /**
         * @brief This will error. Do not utilize the default constructor of the VBO class.
         */
        VBO();

        /**
         * @brief tells the gpu to use this VBO when executing any functions.
         */
        void bind() const;
        /**
         * @brief tells the gpu to stop using this VBO when executing any functions.
         */
        void unbind() const;
        /**
         * @brief clears the memory from VRAM and also cleans up opengl IDs.
         */
        void release();

        /**
         * @brief allocates new memory on the gpu for a buffer
         * @param size The size (in bytes) of the allocated memory.
         */
        void orphan(const GLsizeiptr size);
        
        /**
         * @brief replaces all the data in the buffer
         * @param data The data that you want the buffer to contain. This can be any data, as long as it is encompossed into 1 single type (struct, int, float, etc.)
         * @param size The size in bytes of the data you send.
         */
        void replace(const void* data, const GLsizeiptr size);

        /**
         * @brief tells you if a number of bytes will fit into the buffer.
         * @param dataSize the number of bytes being compared
         */
        bool fits(GLsizeiptr dataSize) const;

    private:
        GLsizeiptr bytesSize;
        GLenum usage;
};




#endif