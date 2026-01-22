#include "DuckModel.h"
#include <cmath>
#include <iostream>

GLuint DuckModel::bullseyeShaderProgram = 0;

void DuckModel::initShader() {
    // Load the shaders from files
    bullseyeShaderProgram = ShaderUtils::loadShaders("src/Target.vert", "src/Target.frag");
}




DuckModel::DuckModel() {
    // Initialize position
    targetX = -6.5;      //-6.5;
    targetY = 2;      //2;
    duckRotation = 0.0;
    duckFlipAngle = 0.0;
    duckRotateZ = 0.0;
    
    // Initialize animation state
    animationTime = 0.0;
    animationPhase = 0;
    circularRad = 1.8;
    targetRotation = 0.0;
    currentRotation = 0.0;
    rotationSpeed = 1.0;
    stop = true;
    
    // Initialize flip animation
    flipFlag = false;
    isFlipped = false;
    flipAnimationTime = 0.0;
    tiltSpeed = 7.0f;
    pivotHeight = 0.2f;
    
    // Initialize wave parameters
    wavesOn = true;
    waveTime = 0.1;
    waveSpeed = 0.05;
    waveAmp = 0.5;
    waveFreq = 1.67;
    waterWidth = 13.0;
    
    // Initialize previous position
    prevX = targetX;
    prevY = targetY;

    // Initialize target dimensions
    targetWidth = 3.0;
	targetLength = 2.0;
	targetDepth = 1.0;
    
    // Duck yellow material
    mat_ambient[0] = 0.25f;
    mat_ambient[1] = 0.25f;
    mat_ambient[2] = 0.5f;
    mat_ambient[3] = 1.0f;
    
    mat_diffuse[0] = 0.5f;
    mat_diffuse[1] = 0.5f;
    mat_diffuse[2] = 0.1f;
    mat_diffuse[3] = 1.0f;
    
    mat_specular[0] = 0.5f;
    mat_specular[1] = 0.5f;
    mat_specular[2] = 0.7f;
    mat_specular[3] = 1.0f;
    
    mat_shininess[0] = 90.0F;
}



void DuckModel::draw() {
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

        // Transformations to animate duck movement
        glTranslatef(targetX, targetY, 0.0);
        if (animationPhase == 2) {
            glRotatef(180, 0.0, 0.0, 1.0);
        }
        else {
            glRotatef(duckRotation, 0.0, 0.0, 1.0);
        }

        // Flips duck around x axis
        glRotatef(duckFlipAngle, 1.0, 0.0, 0.0);

        glPushMatrix();
            // Duck body
            glPushMatrix();
                glScalef(1.1f, 0.8f, 0.1f);
                glutSolidSphere(0.7, 15, 10);
            glPopMatrix();
            
            // Target using fragment shader
            glPushMatrix();
                if (bullseyeShaderProgram != 0) {
                    glUseProgram(bullseyeShaderProgram);
                }
                
                glPushMatrix();
                    
                    //Set bullseye to front of duck
                    glScalef(0.3f, 0.3f, 1.0f);
                    glTranslatef(0.0f, 0.0f, 0.2);
                    
                    glDisable(GL_LIGHTING);
        
                    //Radius of Bullseye
                    float radius = 0.5f * targetWidth; 
                    
                    // Use quad shader
                    glBegin(GL_QUADS);
                        glNormal3f(0, 0, 1);
                        glVertex3f(-radius, -radius, 0);
                        glVertex3f(radius, -radius, 0);
                        glVertex3f(radius, radius, 0);
                        glVertex3f(-radius, radius, 0);
                    glEnd();

                    glEnable(GL_LIGHTING);

                glPopMatrix();
                // Turn off shader
                glUseProgram(0);
            glPopMatrix();
                    

            // Duck tail
            glPushMatrix();
                glTranslatef(-0.45, 0.16, 0.0);
                glRotatef(270, 0.0, 0.0, 0.0);
                glRotatef(45, 0.0, -0.1, 0.0);
                glScalef(1.0f, 0.1f, 1.0f);
                glutSolidCone(0.4, 0.55, 10, 10);
            glPopMatrix();

            // Duck head
            glPushMatrix();
                glTranslatef(0.5, 0.7, 0.0);
                glScalef(1.0f, 1.0f, 0.1f);
                glutSolidSphere(0.35, 12, 10);

                // Duck beak
                glPushMatrix();
                    glTranslatef(0.0, 0.0, 0.2);
                    glRotatef(270, 0.0, 0.0, 0.0);
                    glRotatef(270, 0.0, -0.1, 0.0);
                    glutSolidCone(0.2, 0.5, 10, 10);
                glPopMatrix();
            glPopMatrix();
        glPopMatrix();
    glPopMatrix();
}


void DuckModel::update() {
    if (!stop) {
        updateAnimation();
    }
    updateFlipAnimation();
}

void DuckModel::updateAnimation() {
    float speed = 0.08;
    float circularSpeed = 0.04;
    
    switch(animationPhase) {
        case 0: // Left to right
            targetX += speed;
            waveTime += waveSpeed;

            // Wave movement
            if (wavesOn) {
                float currentPhase = targetX * waveFreq;
                targetY = 2.0 + sin(currentPhase) * waveAmp;
            } else {
                targetY = 2.0;
            }

            // Send to next phase when duck reaches border
            if (targetX >= waterWidth/2 - 0.9) {
                animationPhase = 1;
                animationTime = 0.0;
                waveTime = 0.0;
            }
            break;

        case 1: // Right curve
            animationTime += circularSpeed;
            targetX = waterWidth/2 - 0.9 + sin(animationTime) * circularRad;
            targetY = 2.0 - (1.0 - cos(animationTime)) * circularRad;

            if (animationTime >= M_PI) {
                animationPhase = 2;
            }
            break;

        case 2: // Right to left
            targetX -= speed;

            if (targetX <= -waterWidth/2 + 1.0) {
                animationPhase = 3;
                animationTime = 0.0;
            }
            break;

        case 3: // Left curve
            animationTime += circularSpeed;
            targetX = -waterWidth/2 + 1.0 - sin(animationTime) * circularRad;
            targetY = 0.2 - cos(animationTime) * circularRad;

            if (animationTime >= M_PI) {
                animationPhase = 0;
                targetX = -waterWidth/2 + 1.0;
            }
            break;
    }

    // Calculate duck rotation based on movement direction
    float dx = targetX - prevX;
    float dy = targetY - prevY;
    if ((animationPhase == 1 || animationPhase == 3) && (fabs(dx) > 0.001 || fabs(dy) > 0.001)) {
        duckRotation = atan2(dy, dx) * (180.0 / M_PI);
    }
    
    prevX = targetX;
    prevY = targetY;
}

void DuckModel::updateFlipAnimation() {
    // Animate duck flipping down
    if (flipFlag && !isFlipped) {
        if (duckFlipAngle > -90.0) {
            duckFlipAngle -= tiltSpeed;  
        } else {
            duckFlipAngle = -90.0;  
            isFlipped = true;
            flipFlag = false;
        }
    }
    
    // Automatically flip duck back up if previously flipped and in phase 1
    if (isFlipped && animationPhase == 1) {
        if (duckFlipAngle < 0.0) {
            duckFlipAngle += tiltSpeed;
        } else {
            duckFlipAngle = 0.0;
            isFlipped = false;
        }
    }
}

void DuckModel::startAnimation() {
    stop = false;
}

void DuckModel::flip() {
    if (!isFlipped) {  // Only flip if not already flipped
        flipFlag = true;
        flipAnimationTime = 0.0;
    }
}