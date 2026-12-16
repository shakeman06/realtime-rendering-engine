#pragma once

#include "GL/glew.h"
#include <QFile>
#include <iostream>
#include <stdexcept>
#include <QTextStream>
class ShaderLoader{
public:
    static GLuint createShaderProgram(const char * vertex_file_path, const char * fragment_file_path){
        GLuint vertexShaderID = createShader(GL_VERTEX_SHADER, vertex_file_path);
        GLuint fragmentShaderID = createShader(GL_FRAGMENT_SHADER, fragment_file_path);
        GLuint programID = glCreateProgram();
        if (programID == 0) {
            glDeleteShader(vertexShaderID);
            glDeleteShader(fragmentShaderID);
            throw std::runtime_error("glCreateProgram returned 0");
        }
        glAttachShader(programID, vertexShaderID);
        glAttachShader(programID, fragmentShaderID);
        glLinkProgram(programID);
        GLint status = GL_FALSE;
        glGetProgramiv(programID, GL_LINK_STATUS, &status);
        if (status == GL_FALSE) {
            GLint length = 0;
            glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &length);
            std::string log(length, '\0');
            if (length > 0) glGetProgramInfoLog(programID, length, nullptr, log.data());
            glDeleteProgram(programID);
            glDeleteShader(vertexShaderID);
            glDeleteShader(fragmentShaderID);
            throw std::runtime_error(std::string("Failed to link ") + vertex_file_path + " with " +
                                     fragment_file_path + ": " +
                                     (log.empty() || log.front() == '\0' ? "OpenGL returned no linker log" : log.c_str()));
        }
        glDeleteShader(vertexShaderID);
        glDeleteShader(fragmentShaderID);
        return programID;
    }
private:
    static GLuint createShader(GLenum shaderType, const char *filepath){
        GLuint shaderID = glCreateShader(shaderType);
        if (shaderID == 0) {
            throw std::runtime_error(std::string("glCreateShader returned 0 for ") + filepath);
        }
        std::string code;
        QString filepathStr = QString(filepath);
        QFile file(filepathStr);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            code = stream.readAll().toStdString();
        }else{
            throw std::runtime_error(std::string("Failed to open shader: ")+filepath);
        }
        const char *codePtr = code.c_str();
        glShaderSource(shaderID, 1, &codePtr, nullptr);
        glCompileShader(shaderID);
        GLint status = GL_FALSE;
        glGetShaderiv(shaderID, GL_COMPILE_STATUS, &status);
        if (status == GL_FALSE) {
            GLint length = 0;
            glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &length);
            std::string log(length, '\0');
            if (length > 0) glGetShaderInfoLog(shaderID, length, nullptr, log.data());
            glDeleteShader(shaderID);
            throw std::runtime_error(std::string("Failed to compile ") + filepath + ": " +
                                     (log.empty() || log.front() == '\0' ? "OpenGL returned no compiler log" : log.c_str()));
        }
        return shaderID;
    }
};
