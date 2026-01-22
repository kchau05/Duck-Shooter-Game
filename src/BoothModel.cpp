#include "BoothModel.h"

BoothModel::BoothModel() {
    // Initialize dimensions
    bottomPanelWidth = 9.0;
    bottomPanelLength = 2.0;
    bottomPanelDepth = 2.0;
    sidePanelLength = 5.0;
    sidePanelWidth = 0.8;
    sidePanelDepth = 1.0;
    topPanelWidth = 9.; 
    topPanelLength = 1.5;
    topPanelDepth = 2.5;

    // Texturing 
    boothCubeMesh = new CubeMesh();
    topPanelTextureID = 0;
    restBoothTextureID = 0;
    hasTexture = false;
    
    // Initialize visibility
    bottomPanelVisible = true;
    
    // Top panel white material
    topPanel_mat_ambient[0] = 0.25f;
    topPanel_mat_ambient[1] = 0.25f;
    topPanel_mat_ambient[2] = 0.25f;
    topPanel_mat_ambient[3] = 1.0f;
    
    topPanel_mat_diffuse[0] = 0.4f;
    topPanel_mat_diffuse[1] = 0.4f;
    topPanel_mat_diffuse[2] = 0.4f;
    topPanel_mat_diffuse[3] = 1.0f;
    
    topPanel_mat_specular[0] = 0.774597f;
    topPanel_mat_specular[1] = 0.774597f;
    topPanel_mat_specular[2] = 0.774597f;
    topPanel_mat_specular[3] = 1.0f;
    
    topPanel_mat_shininess[0] = 90.0F;
    
    // Booth red material
    booth_mat_ambient[0] = 0.0215f;
    booth_mat_ambient[1] = 0.1745f;
    booth_mat_ambient[2] = 0.0215f;
    booth_mat_ambient[3] = 0.55f;
    
    booth_mat_diffuse[0] = 0.3f;
    booth_mat_diffuse[1] = 0.1f;
    booth_mat_diffuse[2] = 0.1f;
    booth_mat_diffuse[3] = 1.0f;
    
    booth_mat_specular[0] = 0.5f;
    booth_mat_specular[1] = 0.5f;
    booth_mat_specular[2] = 0.7f;
    booth_mat_specular[3] = 1.0f;
    
    booth_mat_shininess[0] = 90.0F;
}


BoothModel::~BoothModel() {
    // Delete texture if it was loaded
    if (hasTexture && topPanelTextureID != 0) {
        glDeleteTextures(1, &topPanelTextureID);
    }
    if (hasTexture && restBoothTextureID != 0) {
        glDeleteTextures(1, &restBoothTextureID);
    }
}

void BoothModel::drawBottomPanel() {
    if (bottomPanelVisible) {
        glPushMatrix();
            glMaterialfv(GL_FRONT, GL_AMBIENT, booth_mat_ambient);
            glMaterialfv(GL_FRONT, GL_SPECULAR, booth_mat_specular);
            glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_mat_diffuse);
            glMaterialfv(GL_FRONT, GL_SHININESS, booth_mat_shininess);

            glTranslatef(0.0, -1.0, 0.0);
            glScalef(bottomPanelWidth, bottomPanelLength, bottomPanelDepth);
            
            if (restBoothTextureID != 0) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, restBoothTextureID);
            }
            
            boothCubeMesh->setTextureCrop(0, 0, 1, 1);
            boothCubeMesh->drawCubeMesh();
            
            if (restBoothTextureID != 0) {
                glDisable(GL_TEXTURE_2D);
            }
        glPopMatrix();
    }
}

void BoothModel::drawTopPanel() {
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, topPanel_mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, topPanel_mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, topPanel_mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, topPanel_mat_shininess);   

        glTranslatef(0.0, 6.5, 0.0);
        glScalef(topPanelWidth, topPanelLength, topPanelDepth);
        
        if (topPanelTextureID != 0) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, topPanelTextureID);
        }

        boothCubeMesh->setTextureCrop(0.0, 0.0, 1.0, 1.0);
        boothCubeMesh->drawCubeMesh();
        
        if (topPanelTextureID != 0) {
            glDisable(GL_TEXTURE_2D);
        }
    glPopMatrix();
}

void BoothModel::drawRightPanel() {
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, booth_mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, booth_mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, booth_mat_shininess);
        
        // Position left panel with respect to bottom panel
        glTranslatef(bottomPanelWidth - 0.5, 
                     0.5 * -bottomPanelLength + 0.5 * sidePanelLength + 0.3, 
                     0.0);
        glScalef(sidePanelWidth, sidePanelLength, sidePanelDepth);
        
        if (restBoothTextureID != 0) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, restBoothTextureID);
        }
        
        boothCubeMesh->setTextureCrop(0.4, 0.4, 0.6, 0.6);
        boothCubeMesh->drawCubeMesh();
        
        if (restBoothTextureID != 0) {
            glDisable(GL_TEXTURE_2D);
        }
    glPopMatrix();
}

void BoothModel::drawLeftPanel() {
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, booth_mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, booth_mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, booth_mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, booth_mat_shininess);
        
        // Position right panel with respect to bottom panel
        glTranslatef(-bottomPanelWidth + 0.5, 
                     0.5 * -bottomPanelLength + 0.5 * sidePanelLength + 0.3, 
                     0.0);
        glScalef(sidePanelWidth, sidePanelLength, sidePanelDepth);
        
        if (restBoothTextureID != 0) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, restBoothTextureID);
        }
        
        boothCubeMesh->setTextureCrop(0.4, 0.4, 0.6, 0.6);
        boothCubeMesh->drawCubeMesh();
        
        if (restBoothTextureID != 0) {
            glDisable(GL_TEXTURE_2D);
        }
    glPopMatrix();
}

