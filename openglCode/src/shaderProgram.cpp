#include"shaderProgram.h"

std::string getFileContents(const char *filename)
{
	std::FILE *fp = std::fopen(filename, "rb");
	if (fp)
	{
		std::string contents;
		std::fseek(fp, 0, SEEK_END);
		contents.resize(std::ftell(fp));
		std::rewind(fp);
		std::fread(&contents[0], 1, contents.size(), fp);
		std::fclose(fp);
		return(contents);
	}
	throw std::runtime_error("Failed to open shader file: " + std::string(filename));
}

Program::Program(const char* vertexFile, const char* fragmentFile)
{
	std::string vertexCode = getFileContents(vertexFile);
	std::string fragmentCode = getFileContents(fragmentFile);

	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource = fragmentCode.c_str();


	// get id, read, then compile shader
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexSource, nullptr);
	glCompileShader(vertexShader);
	compileErrors(vertexShader, "VERTEX");

	// get id, read, then compile shader
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
	glCompileShader(fragmentShader);
	compileErrors(fragmentShader, "FRAGMENT");

	// program (and attatch)
	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	
	glLinkProgram(ID);

	// delets cpu side copies.
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void Program::bind() const
{
	glUseProgram(ID);
}

void Program::release()
{
	glUseProgram(0);
}


void Program::setUniform(const char* uniform, const float value)
{
	findAndStoreUniform(uniform);
	glUniform1f(uniforms[uniform], value);
}

void Program::setUniform(const char* uniform, const int value)
{
	findAndStoreUniform(uniform);
	glUniform1i(uniforms[uniform], value);
}

void Program::setUniform(const char* uniform, const glm::vec2& value)
{
	findAndStoreUniform(uniform);
	glUniform2f(uniforms[uniform], value.x, value.y);
}

void Program::setUniform(const char* uniform, const glm::vec3& value)
{
	findAndStoreUniform(uniform);
	glUniform3f(uniforms[uniform], value.x, value.y, value.z);
}

void Program::setUniform(const char* uniform, const glm::vec4& value)
{
	findAndStoreUniform(uniform);
	glUniform4f(uniforms[uniform], value.x, value.y, value.z, value.w);
}

void Program::setUniform(const char* uniform, const glm::ivec2& value)
{
	findAndStoreUniform(uniform);
	glUniform2i(uniforms[uniform], value.x, value.y);
}

void Program::setUniform(const char* uniform, const glm::ivec3& value)
{
	findAndStoreUniform(uniform);
	glUniform3i(uniforms[uniform], value.x, value.y, value.z);
}

void Program::setUniform(const char* uniform, const glm::ivec4& value)
{
	findAndStoreUniform(uniform);
	glUniform4i(uniforms[uniform], value.x, value.y, value.z, value.w);
}

void Program::unbind()
{
	glUseProgram(0);
}

void Program::compileErrors(unsigned int shader, const char* type) const
{
    GLint hasCompiled;
    char infoLog[1024];
    if (type != "PROGRAM")
    {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
        if (hasCompiled == GL_FALSE)
        {
			glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
			std::cerr << "SHADER_COMPILATION_ERROR for: " << type << '\n';
		}
    }
	else
	{
        glGetProgramiv(shader, GL_LINK_STATUS, &hasCompiled);
        if (hasCompiled == GL_FALSE)
        {
			glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
			std::cerr << "SHADER_LINKING_ERROR for: " << type << '\n';
		}

	}
}

void Program::findAndStoreUniform(const char* uniform)
{
	if (!uniforms.contains(uniform))
	{
		GLuint uniformID = glGetUniformLocation(ID, uniform);
		uniforms[uniform] = uniformID;
	}
}