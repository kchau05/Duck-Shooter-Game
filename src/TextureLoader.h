#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#define FREEGLUT_STATIC
#include <GL/freeglut.h>



// Load a texture from file and return OpenGL texture ID
GLuint loadTexture(const char* filename);

#endif