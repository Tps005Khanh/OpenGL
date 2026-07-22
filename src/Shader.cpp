#include <Project/Shader.hpp>


Shader::Shader()
{
    // 1. Get Shader source
    const char *vShaderCode = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "out vec4 vertexColor;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos, 1.0);\n"
    "   vertexColor = vec4(0.5, 0.0, 0.0, 1.0);\n"
    "}\0";
    const char *fShaderCode = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec4 vertexColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vertexColor;\n"
    "}\n\0";
    // 2. compile shaders
    unsigned int vertex, fragment;
    // vertex shader
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");
    // fragment Shader
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");
    // shader Program
    m_Id = glCreateProgram();
    glAttachShader(m_Id, vertex);
    glAttachShader(m_Id, fragment);
    glLinkProgram(m_Id);
    checkCompileErrors(m_Id, "PROGRAM");
    // delete the shaders as they're linked into our program now and no longer necessary
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

/// <summary> Constructor generates shader </summary>
/// <param name="_pVertexPath"> The path of file containt vertext source </param>
/// <param name="_pFragmentPath"> The path of file containt fragment source </param>
Shader::Shader(const char* _pVertexPath, const char* _pFragmentPath)
{
    std::string vertexCode;
    std::string fragmentCode;

    try
    {
        std::ifstream vShaderFile(_pVertexPath);
        std::ifstream fShaderFile(_pFragmentPath);

        if (!vShaderFile.is_open() || !fShaderFile.is_open())
        {
            throw std::runtime_error(
                "Failed to open shader file."
            );
        }

        std::stringstream vShaderStream;
        std::stringstream fShaderStream;

        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();

        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (const std::exception& e)
    {
        std::cerr
            << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: "
            << e.what()
            << std::endl;

        throw;
    }
    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();
    // --------------------------------------------------
    // Compile Vertex Shader
    // --------------------------------------------------
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex,1,&vShaderCode,nullptr);
    glCompileShader(vertex);
    checkCompileErrors(vertex,"VERTEX");
    // --------------------------------------------------
    // Compile Fragment Shader
    // --------------------------------------------------
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment,1,&fShaderCode,nullptr);
    glCompileShader(fragment);
    checkCompileErrors(fragment,"FRAGMENT");
    // --------------------------------------------------
    // Create Shader Program
    // --------------------------------------------------
    m_Id = glCreateProgram();
    glAttachShader(m_Id, vertex);
    glAttachShader(m_Id, fragment);
    glLinkProgram(m_Id);
    checkCompileErrors(m_Id,"PROGRAM");
    // --------------------------------------------------
    // Delete Shader Objects
    // --------------------------------------------------
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

/// <summary> Active shader </summary>
void Shader::use()
{
    glUseProgram(m_Id); 
}

/// <summary> Uniform function for bool type </summary>
/// <param name="_rName"> The name of the uniform variable </param>
/// <param name="_value"> The bool value to assign to the uniform variable </param>
void Shader::setBool(const std::string & _rName, bool _value) const
{
    glUniform1i(glGetUniformLocation(m_Id, _rName.c_str()), (int)_value); 
}

/// <summary> Uniform function for int type </summary>
/// <param name="_rName"> The name of the uniform variable </param>
/// <param name="_value"> The int value to assign to the uniform variable </param>
void Shader::setInt(const std::string & _rName, int _value) const
{
    glUniform1i(glGetUniformLocation(m_Id, _rName.c_str()), _value); 
}

/// <summary> Uniform function for float type </summary>
/// <param name="_rName"> The name of the uniform variable </param>
/// <param name="_value"> The float value to assign to the uniform variable </param>
void Shader::setFloat(const std::string & _rName, float _value) const
{
    glUniform1f(glGetUniformLocation(m_Id, _rName.c_str()), _value); 
}

/// <summary> Utility function for checking shader compilation and program linking errors. </summary>
/// <param name="_shader"> The ID of the shader or shader program to check. </param>
/// <param name="_type"> The type of object to check, such as a shader type or "PROGRAM" for a shader program. </param>
void Shader::checkCompileErrors(unsigned int _shader, std::string _type)
{
    int success;
    char infoLog[1024];
    if (_type != "PROGRAM")
    {
        glGetShaderiv(_shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(_shader, 1024, NULL, infoLog);
            std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << _type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
    else
    {
        glGetProgramiv(_shader, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(_shader, 1024, NULL, infoLog);
            std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << _type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}