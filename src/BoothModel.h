#ifndef BOOTH_MODEL_H
#define BOOTH_MODEL_H

#define GLEW_STATIC
#include <GL/glew.h>
#ifdef _WIN32
#include <GL/wglew.h>
#endif

#define FREEGLUT_STATIC
#include <GL/freeglut.h>
#include "CubeMesh.h"
#include "TextureLoader.h"

class BoothModel {
public:
    BoothModel();
    ~BoothModel();
    
    void drawBottomPanel();
    void drawTopPanel();
    void drawLeftPanel();
    void drawRightPanel();
    void setBottomPanelVisible(bool visible) { bottomPanelVisible = visible; }
    bool isBottomPanelVisible() const { return bottomPanelVisible; }

    void setTopPanelTexture(GLuint texID) { topPanelTextureID = texID; }
    void setRestBoothTexture(GLuint texID) { restBoothTextureID = texID; }


private:
    // Dimensions
    float bottomPanelWidth;
    float bottomPanelLength;
    float bottomPanelDepth;
    float sidePanelLength;
    float sidePanelWidth;
    float sidePanelDepth;
    float topPanelWidth;
    float topPanelLength;
    float topPanelDepth;

    // Texturing
    CubeMesh* boothCubeMesh;
    GLuint topPanelTextureID;
    GLuint restBoothTextureID;
    bool hasTexture;
    
    // Visibility flags
    bool bottomPanelVisible;
    
    // Material properties for top panel (white)
    GLfloat topPanel_mat_ambient[4];
    GLfloat topPanel_mat_diffuse[4];
    GLfloat topPanel_mat_specular[4];
    GLfloat topPanel_mat_shininess[1];
    
    // Material properties for booth (red)
    GLfloat booth_mat_ambient[4];
    GLfloat booth_mat_diffuse[4];
    GLfloat booth_mat_specular[4];
    GLfloat booth_mat_shininess[1];
    
};

#endif