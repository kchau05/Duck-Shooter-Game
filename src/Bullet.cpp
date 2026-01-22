#include "Bullet.h"

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>

Bullet::Bullet()
{
    // Initialize default values to prevent garbage data
    x = 0.0f; y = 0.0f; z = 0.0f;
    dx = 0.0f; dy = 0.0f; dz = 0.0f;
    r = 0.2f; // Default radius (Visible size)
    
    active = false;
    returning = false;
}

void Bullet::draw()
{
    if (!active) return; // Safety check

    glPushMatrix();
        glTranslatef(x, y, z);
        
        // Yellow color for the bullet
        glColor3f(1.0f, 1.0f, 0.0f); 
        
        // Draw sphere

        glutSolidSphere(r, 10, 10);
        
        // Reset color to white so we don't tint other objects
        glColor3f(1.0f, 1.0f, 1.0f); 
    glPopMatrix();
}
