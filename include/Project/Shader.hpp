#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader
{
private:
    unsigned int m_Id;
public:
    Shader();
    Shader(const char* _pVertexPath, const char* _pFragmentPath);// constructor generates the shader on the fly
    void use();// activate the shader

    // utility uniform functions
    void setBool(const std::string & _rName, bool _value) const;
    void setInt(const std::string & _rName, int _value) const;
    void setFloat(const std::string & _rName, float _value) const;

private:
    void checkCompileErrors(unsigned int shader, std::string type);
};
#endif