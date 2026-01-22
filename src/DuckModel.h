#ifndef DUCK_MODEL_H
#define DUCK_MODEL_H

#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#define FREEGLUT_STATIC
#include <GL/freeglut.h>
#include "TextureLoader.h"
#include "ShaderUtils.h"


class DuckModel {
public:
    DuckModel();
    
    void draw();
    void update();
    void startAnimation();
    void flip();
    
    // Getters
    bool getIsFlipped() { return isFlipped; }
    float getTargetX() const { return targetX; }
    float getTargetY() const { return targetY; }
    
    // Setters
    void setStartingPos(float x, float y, int phase) { targetX = x, targetY = y, animationPhase = phase; }
    void setWavesEnabled(bool enabled) { wavesOn = enabled; }
    bool areWavesEnabled() const { return wavesOn; }
    
    static GLuint bullseyeShaderProgram;
    static void initShader();

    static void initMetalShader();
    void drawMetalPart();

private:   
    // Position and rotation
    float targetX;
    float targetY;
    float duckRotation;
    float duckFlipAngle;
    float duckRotateZ;
    
    // Animation state
    float animationTime;
    int animationPhase;
    float circularRad;
    float targetRotation;
    float currentRotation;
    float rotationSpeed;
    bool stop;
    
    // Flip animation
    bool flipFlag;
    bool isFlipped;
    float flipAnimationTime;
    float tiltSpeed;
    float pivotHeight;
    
    // Wave parameters
    bool wavesOn;
    float waveTime;
    float waveSpeed;
    float waveAmp;
    float waveFreq;
    float waterWidth;
    
    // Previous position for rotation calculation
    float prevX;
    float prevY;

    // Target dimensions
    float targetWidth;
	float targetLength;
	float targetDepth;
    
    // Material properties
    GLfloat mat_ambient[4];
    GLfloat mat_diffuse[4];
    GLfloat mat_specular[4];
    GLfloat mat_shininess[1];

    static GLuint metalShaderProgram;
    GLfloat metal_mat_ambient[4];
    GLfloat metal_mat_diffuse[4];
    GLfloat metal_mat_specular[4];
    GLfloat metal_mat_shininess[1];
    
    void updateAnimation();
    void updateFlipAnimation();

};

#endif