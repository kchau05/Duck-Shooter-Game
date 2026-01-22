#ifndef WATER_MODEL_H
#define WATER_MODEL_H

#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#define FREEGLUT_STATIC
#include <GL/freeglut.h>

class WaterModel {
public:
    WaterModel();
    
    void draw();
    void setWavesEnabled(bool enabled) { wavesOn = enabled; }
    bool areWavesEnabled() const { return wavesOn; }
    
    void update();
    
private:
    // Flat water dimensions
    float waterWidth;
    float waterLength;
    float waterDepth;
    
    // Wave parameters
    bool wavesOn;
    float waveTime;
    float waveSpeed;
    float waveAmp;
    float waveFreq;
    float waveWidth;
    int segments;
    
    // Material properties for water (blue)
    GLfloat water_mat_ambient[4];
    GLfloat water_mat_diffuse[4];
    GLfloat water_mat_specular[4];
    GLfloat water_mat_shininess[1];
    
    void drawFlatWater();
    void drawWaves();
};

#endif