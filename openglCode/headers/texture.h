#ifndef TEXTURE_CLASS_HEADER
#define TEXTURE_CLASS_HEADER
#include<glad/glad.h>
#include<stb_image.h>
#include<iostream>
#include<vector>

class Texture
{
    public:
        static GLuint boundTextures[GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS];
        GLuint ID;
        int size[2];
        int channels;
        
        /**
         * @brief Creates a imaged texture using the specefied settings
         * @param imagePath the path to the image being used.
         * @param format The format of texture (GL_RGBA, GL_RGB, GL_GBRA, etc.)
         * @param wrap How the texture will wrap around the texture
         * @param filter How the texture is filtered (NEAREST, BILINEAR, TRILINEAR, etc.)
         */
        Texture(const char* imagePath, GLenum format, GLenum wrap, GLenum filter);

        /**
         * @brief Creates a blank texture of the specified settings
         * @param width The width of the texture
         * @param height The height of the texture
         * @param wrap How the texture will wrap around the texture
         * @param filter How the texture is filtered (NEAREST, BILINEAR, TRILINEAR, etc.)
         */
        Texture(const int width, const int height, GLenum wrap, GLenum filter);
        
        /**
         * @brief Creates a texture with the specified colors. (rgb is combined and spread across all pixels.)
         * @param r red color
         * @param g green color
         * @param b blue color
         * @param a alpha value
         * @param width The width of the texture
         * @param height The height of the texture
         * @param format The format of texture (GL_RGBA, GL_RGB, GL_GBRA, etc.)
         * @param wrap How the texture will wrap around the texture
         * @param filter How the texture is filtered (NEAREST, BILINEAR, TRILINEAR, etc.)
         */
        Texture(const int width, const int height, const unsigned char r, const unsigned char g, const unsigned char b, const unsigned char a, GLenum format, GLenum wrap, GLenum filter);

        /**
         * @brief Binds the texture to the specified slot. Avoid re-binding textures to the same slot often, as it creates serious issues. Make sure that you un-bind textures on the slot BEFORE binding new textures to the same slot.
         * @param slot The slot the texture will be bound to.
         */
        void bind(GLuint slot) const;

        /**
         * @brief Unbinds the texture.
         */
        void unbind() const;

        /**
         * @brief Releases the memory allocated for the texture.
         */
        void release();
};

#endif