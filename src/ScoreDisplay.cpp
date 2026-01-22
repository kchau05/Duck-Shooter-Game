#include "ScoreDisplay.h"
#include <iostream>

GLuint ScoreDisplay::scoreShaderProgram = 0;

void ScoreDisplay::initShader() {
    scoreShaderProgram = ShaderUtils::loadShaders("src/Score.vert", "src/Score.frag");
    if (scoreShaderProgram == 0) {
        std::cerr << "Failed to load score shader!" << std::endl;
    }
}

ScoreDisplay::ScoreDisplay() {
    score = 0;
    displayWidth = 0.6f;
    displayHeight = 0.8f;
    displayDepth = 0.1f;
}

ScoreDisplay::~ScoreDisplay() {
}

void ScoreDisplay::drawDigit(int digitPosition, float xOffset) {
    glPushMatrix();
        glTranslatef(xOffset, -0.5f, 0.0f);
        
        // Enable shader
        if (scoreShaderProgram != 0) {
            glUseProgram(scoreShaderProgram);
            
            // Pass uniforms
            GLint scoreLoc = glGetUniformLocation(scoreShaderProgram, "score");
            GLint digitPosLoc = glGetUniformLocation(scoreShaderProgram, "digitPosition");
            
            glUniform1i(scoreLoc, score);
            glUniform1i(digitPosLoc, digitPosition);
        }
        
        glDisable(GL_LIGHTING);
        
        // Draw a quad for the digit
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(-displayWidth/2, -displayHeight/2, displayDepth);
            
            glTexCoord2f(1.0f, 0.0f);
            glVertex3f(displayWidth/2, -displayHeight/2, displayDepth);
            
            glTexCoord2f(1.0f, 1.0f);
            glVertex3f(displayWidth/2, displayHeight/2, displayDepth);
            
            glTexCoord2f(0.0f, 1.0f);
            glVertex3f(-displayWidth/2, displayHeight/2, displayDepth);
        glEnd();
        
        glEnable(GL_LIGHTING);
        
        // Disable shader
        glUseProgram(0);
    glPopMatrix();
}

void ScoreDisplay::draw() {
    glPushMatrix();
        glTranslatef(0.0f, 0.5f, 3.0f);
        
        // Draw background panel
        glDisable(GL_LIGHTING);
        glColor3f(0.2f, 0.2f, 0.2f);
        glBegin(GL_QUADS);
            glVertex3f(-2.0f, -1.0f, 0.0f);
            glVertex3f(2.0f, -1.0f, 0.0f);
            glVertex3f(2.0f, 0.0f, 0.0f);
            glVertex3f(-2.0f, 0.0f, 0.0f);
        glEnd();
        glEnable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 1.0f);
        
        // Draw three digits (hundreds, tens, ones)
        drawDigit(2, -1.0f);  // Hundreds
        drawDigit(1, 0.0f);   // Tens
        drawDigit(0, 1.0f);   // Ones
        
    glPopMatrix();
}