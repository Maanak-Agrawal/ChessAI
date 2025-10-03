#ifndef PROGRAM_CLASS_HEADER
#define PROGRAM_CLASS_HEADER
#include<glad/glad.h>
#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<unordered_map>
#include<glm/vec2.hpp>
#include<glm/vec3.hpp>
#include<glm/vec4.hpp>

std::string getFileContents(const char* filename);


class Program
{
    public:
        GLuint ID;

        Program(const char* vertexFile, const char* fragmentFile);

        /**
         * @brief Uses the programs attatched shaders and uniforms.
         */
        void bind() const;

        /**
         * @brief Releases the program from memory
         */
        void release();

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const float value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const int value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::vec2& value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::vec3& value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::vec4& value);
    
        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::ivec2& value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::ivec3& value);

        /**
         * @brief Sets a uniform to the specified value.
         * @param uniform The uniform being modified
         * @param value The new value being assigned to the uniform.
         */
        void setUniform(const char* uniform, const glm::ivec4& value);

        void unbind();

    private:

        /**
         * @brief Scans a shader for errors.
         * @param shader The id of the shader being checked
         * @param type The type of shader being scanned for errors
         */
        void compileErrors(unsigned int shader, const char* type) const;

        /**
         * @brief finds a unfiorm location and caches it into the hashmap
         * @param uniform the name of the uniform
         */
        void findAndStoreUniform(const char* uniform);

        std::unordered_map<const char*, GLuint> uniforms;
};






#endif