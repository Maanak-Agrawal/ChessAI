#include"texture.h"

GLuint Texture::boundTextures[GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS] = {};

Texture::Texture(const char* imagePath, GLenum format, GLenum wrap, GLenum filter)
{
    glGenTextures(1, &ID);
    
    // activate slot 31
    glActiveTexture(GL_TEXTURE31);

    // bind to slot 31:
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    // load and upload image
    unsigned char* bytes = stbi_load(imagePath, &size[0], &size[1], &channels, 0);
    if (bytes)
    {
        GLenum dataFormat = (channels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, size[0], size[1], 0, dataFormat, GL_UNSIGNED_BYTE, bytes);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "FAILED TO LOAD TEXTURE: " << imagePath << '\n';
    }
    stbi_image_free(bytes);

    // since we are at slot 31 (but we want something else there), rebind what is thought to be there back there (confusing but it works)
    glBindTexture(GL_TEXTURE_2D, boundTextures[31]);
}

Texture::Texture(int width, int height, GLenum wrap, GLenum filter)
{
    // SEE THE ABOVE FUNCTION FOR DOCUMENTATION (this function operates almost the exact same)
    size[0] = width;
    size[1] = height;
    channels = 4;
    glGenTextures(1, &ID);

    // activate slot 31, and get the texture there
    glActiveTexture(GL_TEXTURE31);

    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    // since we are at slot 31 (but we want something else there), rebind what is thought to be there back there (confusing but it works)
    glBindTexture(GL_TEXTURE_2D, boundTextures[31]);
}

Texture::Texture(const int width, const int height, const unsigned char r, const unsigned char g, const unsigned char b, const unsigned char a, GLenum format, GLenum wrap, GLenum filter)
{
    // SEE THE ABOVE FIRST FUNCTION FOR DOCUMENTATION (this function operates almost the exact same)
    size[0] = width;
    size[1] = height;
    channels = 4;
    glGenTextures(1, &ID);

    // activate slot 31, and get the texture there
    glActiveTexture(GL_TEXTURE31);

    glBindTexture(GL_TEXTURE_2D, ID);


    // fill buffer with the color
    std::vector<unsigned char> pixels(width * height * 4);
    for (int i = 0; i < width * height; i++)
    {
        pixels[i * 4 + 0] = r;
        pixels[i * 4 + 1] = g;
        pixels[i * 4 + 2] = b;
        pixels[i * 4 + 3] = a;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, (void*)(pixels.data()));

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    // since we are at slot 31 (but we want something else there), rebind what is thought to be there back there (confusing but it works)
    glBindTexture(GL_TEXTURE_2D, boundTextures[31]);
}

void Texture::bind(GLuint slot) const
{
    if (boundTextures[slot] != ID)
    {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, ID);
        boundTextures[slot] = ID;
    }
}

void Texture::unbind() const
{
    for (int i = 0; i < GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS; i++)
    {
        if (boundTextures[i] == ID)
        {
            boundTextures[i] = 0;
            break;
        }
    }
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::release()
{
    for (int i = 0; i < GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS; i++)
    {
        if (boundTextures[i] == ID)
        {
            boundTextures[i] = 0;
            break;
        }
    }
    glDeleteTextures(1, &ID);
}
