#ifndef SCORE_DISPLAY_H
#define SCORE_DISPLAY_H

#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#define FREEGLUT_STATIC
#include <GL/freeglut.h>
#include "ShaderUtils.h"

class ScoreDisplay {
public:
    ScoreDisplay();
    ~ScoreDisplay();
    
    void draw();
    void setScore(int newScore) { score = newScore; }
    int getScore() const { return score; }
    void incrementScore(int points = 1) { score += points; }
    void resetScore() { score = 0; }
    
    static void initShader();
    static GLuint scoreShaderProgram;
    
private:
    int score;
    float displayWidth;
    float displayHeight;
    float displayDepth;
    
    void drawDigit(int digitPosition, float xOffset);
};

#endif