#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#include <iostream>
#define FREEGLUT_STATIC
#include <GL/freeglut.h>


class Bullet
{
public:
    // Position/Radius
    float x;
    float y;
    float z;
    float r; // Radius

    // Direction Vector 
    float dx;
    float dy;
    float dz;

    bool active;
    bool returning;

    Bullet();
    void draw(); // Handles its own drawing now
};