#ifndef GUN_MODEL_H
#define GUN_MODEL_H

#define GLEW_STATIC
#include <GL/glew.h>

#define FREEGLUT_STATIC
#include <GL/freeglut.h>
#include "DuckModel.h"
#include "Bullet.h"
#include "ScoreDisplay.h"
#include <vector>

class GunModel {
public:
    GunModel();
    
    void draw();
    void gunMovement(int mouseX, int mouseY, int screenWidth, int screenHeight);

    void shootGun();
    void drawBullets();
    void updateBullets();
    void checkCollisions(DuckModel* duck, ScoreDisplay* scoreDisplay = nullptr);
    
    // Get gun direction for bullets
    void getGunDirection(float& dx, float& dy, float& dz);
    void getGunPosition(float& x, float& y, float& z);
    void getCrosshairPosition(float& x, float& y, float& z);
    
private:
    // Gun model dimensions
    float gunWidth;
    float gunLength;
    float gunDepth;

    // Fixed pivot point (hand/shoulder position)
    float pivotX, pivotY, pivotZ;
    
    // Rotation angles from pivot
    float horizontalAngle;     // Yaw (left-right rotation)
    float verticalAngle;       // Pitch (up-down rotation)
    
    // Aiming limits
    float maxHorizontalAngle;
    float minVerticalAngle;
    float maxVerticalAngle;

    std::vector<Bullet> bullets;
    float bulletSpeed;
    float maxDistance;
    
    // Material properties
    GLfloat mat_ambient[4];
    GLfloat mat_diffuse[4];
    GLfloat mat_specular[4];
    GLfloat mat_shininess[1];
};

#endif