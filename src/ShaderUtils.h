#ifndef SHADERUTILS_H
#define SHADERUTILS_H

#include <GL/glew.h>
#include <string>

class ShaderUtils {
public:
    static GLuint loadShaders(const char* vertex_file_path, const char* fragment_file_path);
};

#endif