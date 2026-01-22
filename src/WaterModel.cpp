#include "WaterModel.h"
#include <cmath>

WaterModel::WaterModel() {
    // Initialize flat water dimensions
    waterWidth = 13.0;
    waterLength = 3.0;
    waterDepth = 0.2;
    
    // Initialize wave parameters
    wavesOn = true;
    waveTime = 0.1;
    waveSpeed = 0.05;
    waveAmp = 0.5;
    waveFreq = 1.67;
    waveWidth = waterWidth;
    segments = 100;
    
    // Water blue material
    water_mat_ambient[0] = 0.1f;
    water_mat_ambient[1] = 0.2f;
    water_mat_ambient[2] = 0.4f;
    water_mat_ambient[3] = 1.0f;
    
    water_mat_diffuse[0] = 0.2f;
    water_mat_diffuse[1] = 0.4f;
    water_mat_diffuse[2] = 0.7f;
    water_mat_diffuse[3] = 1.0f;
    
    water_mat_specular[0] = 0.3f;
    water_mat_specular[1] = 0.5f;
    water_mat_specular[2] = 0.7f;
    water_mat_specular[3] = 1.0f;
    
    water_mat_shininess[0] = 50.0F;
}

void WaterModel::draw() {
    glPushMatrix();
        glTranslatef(0.0, -0.5, 0.0);
        
        
        
        if (wavesOn) {
            drawWaves();
        }
        else {
            drawFlatWater();
        }
    glPopMatrix();
}

void WaterModel::drawFlatWater() {
    glPushMatrix();
        glTranslatef(0.0, 0.6, -0.2);
        glColor3f(0.2f, 0.4f, 0.8f);
        
        glDisable(GL_LIGHTING);
        glMaterialfv(GL_FRONT, GL_AMBIENT, water_mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, water_mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, water_mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, water_mat_shininess);
        
        glScalef(waterWidth, waterLength, waterDepth);
        glutSolidCube(1.0);
        
        glEnable(GL_LIGHTING);
    glPopMatrix();
}

void WaterModel::drawWaves() {
    glPushMatrix();
        drawFlatWater();
    glPopMatrix();

    glPushMatrix();
        glTranslatef(0.0, 2.6, 0.0);
        glLineWidth(1.5);
        
        glDisable(GL_LIGHTING);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
        
        glColor3f(0.2f, 0.4f, 0.8f);
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segments; i++) {
            float x = -waveWidth/2 + (waveWidth/segments) * i;
            float y = sin(x * waveFreq) * waveAmp;
            glVertex3f(x, y, 0.0);
            glVertex3f(x, -1.0, 0.0);
        }
        glEnd();
        
        glEnable(GL_LIGHTING);
        glDisable(GL_COLOR_MATERIAL);
    glPopMatrix();
}

void WaterModel::update() {
    if (wavesOn) {
        waveTime += waveSpeed;
    }
}