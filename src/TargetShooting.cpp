/*******************************************************************
           Carnival Target Shooting Game
********************************************************************/
#define GL_SILENCE_DEPRECATION
#include <Robot.h>

#include "BoothModel.h"
#include "DuckModel.h"
#include "WaterModel.h"
#include "GunModel.h"
#include "QuadMesh.h"
#include "Vectors.h"
#include "ScoreDisplay.h"

const int vWidth = 700;    // Viewport width in pixels
const int vHeight = 550;   // Viewport height in pixels

// ============================================================================
// CAMERA CLASS
// ============================================================================
class Camera {
public:
    Camera() {
        cameraX = 0.0f;
        cameraZ = 20.0f;
        cameraY = 5.0f;
        
        minX = -15.0f;
        maxX = 15.0f;
        minY = -3.0f;
        maxY = 20.0f;
        minZ = 10.0f;
        maxZ = 25.0f;
        
        lookx = 0;
        looky = 2;
        lookz = 18;
    }
    
    void update() {
        lookx = cameraX;
        looky = cameraY;
        lookz = cameraZ;
    }
    
    void move(float dx, float dy) {
        cameraX += dx;
        cameraY += dy;
        clampPosition();
    }
    
    void zoom(float dz) {
        cameraZ += dz;
        clampPosition();
    }
    
    float getLookX() const { return lookx; }
    float getLookY() const { return looky; }
    float getLookZ() const { return lookz; }
    
    float getCameraX() const { return cameraX; }
    float getCameraY() const { return cameraY; }
    float getCameraZ() const { return cameraZ; }
    
private:
    float cameraX, cameraY, cameraZ;
    float minX, maxX, minY, maxY, minZ, maxZ;
    float lookx, looky, lookz;
    
    void clampPosition() {
        if (cameraX < minX) cameraX = minX;
        if (cameraX > maxX) cameraX = maxX;
        if (cameraY < minY) cameraY = minY;
        if (cameraY > maxY) cameraY = maxY;
        if (cameraZ < minZ) cameraZ = minZ;
        if (cameraZ > maxZ) cameraZ = maxZ;
    }
};

// ============================================================================
// SCENE CLASS
// ============================================================================
class Scene {
public:
    Scene() {
        groundMesh = nullptr;
        camera = nullptr;
        boothModel = nullptr;
        numDucks = 5;
        waterModel = nullptr;
        gunModel = nullptr;
        scoreDisplay = nullptr;
        
        meshSize = 60;
        
        // Initialize light properties
        light_position0[0] = -4.0F;
        light_position0[1] = 8.0F;
        light_position0[2] = 8.0F;
        light_position0[3] = 1.0F;
        
        light_position1[0] = 4.0F;
        light_position1[1] = 8.0F;
        light_position1[2] = 8.0F;
        light_position1[3] = 1.0F;
        
        light_diffuse[0] = 1.0;
        light_diffuse[1] = 1.0;
        light_diffuse[2] = 1.0;
        light_diffuse[3] = 1.0;
        
        light_specular[0] = 1.0;
        light_specular[1] = 1.0;
        light_specular[2] = 1.0;
        light_specular[3] = 1.0;
        
        light_ambient[0] = 0.0F;
        light_ambient[1] = 0.0F;
        light_ambient[2] = 0.0F;
        light_ambient[3] = 1.0F;
        
    }
    
    ~Scene() {
        delete groundMesh;
        delete camera;
        delete boothModel;
        for (int i = 0; i < numDucks; i++) {
            delete duckModels[i];
        }
        delete waterModel;
        delete gunModel;
        delete scoreDisplay;
    }
    
    void init(int w, int h) {
        setupLighting();
        
        // Other OpenGL setup
        glEnable(GL_DEPTH_TEST);
        glShadeModel(GL_SMOOTH);
        glClearColor(0.4F, 0.4F, 0.4F, 0.0F);
        glClearDepth(1.0f);
        glEnable(GL_NORMALIZE);
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
        
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        
        groundTexture = loadTexture("grass.jpg");

        // Set up ground quad mesh
        Vector3 origin = Vector3(-16.0f, 0.0f, 16.0f);
        Vector3 dir1v = Vector3(1.0f, 0.0f, 0.0f);
        Vector3 dir2v = Vector3(0.0f, 0.0f, -1.0f);
        groundMesh = new QuadMesh(meshSize, 32.0);
        groundMesh->InitMesh(meshSize, origin, 32.0, 32.0, dir1v, dir2v);
        
        Vector3 ambient = Vector3(0.0f, 0.05f, 0.0f);
        Vector3 diffuse = Vector3(0.4f, 0.8f, 0.4f);
        Vector3 specular = Vector3(0.04f, 0.04f, 0.04f);
        float shininess = 0.2;
        groundMesh->SetMaterial(ambient, diffuse, specular, shininess);
        
        // Create scene objects
        DuckModel::initShader();
        for (int i = 0; i < numDucks; i++) {
            duckModels[i] = new DuckModel();
        }

        ScoreDisplay::initShader();
        scoreDisplay = new ScoreDisplay();

        camera = new Camera();
        waterModel = new WaterModel();
        gunModel = new GunModel();

        

        // Create and texture booth
        boothModel = new BoothModel();
        topPanelTexture = loadTexture("duck-carnival-shoot.png");
        restBoothTexture = loadTexture("red-white-stripes.png");
        
        boothModel->setTopPanelTexture(topPanelTexture);
        boothModel->setRestBoothTexture(restBoothTexture);

        // Set the starting position for all 5 ducks
        duckModels[0]->setStartingPos(-6.3, 2, 0);
        duckModels[1]->setStartingPos(0, 2, 0);
        duckModels[2]->setStartingPos(6.3, 2, 0);
        duckModels[3]->setStartingPos(3.4, -1.6, 2);
        duckModels[4]->setStartingPos(-3.4, -1.6, 2);

    }
    
    void display() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glLoadIdentity();
        
        // Set up camera
        gluLookAt(camera->getLookX(), camera->getLookY(), camera->getLookZ(),
                  0.0, 2.0, 0.0,
                  0.0, 1.0, 0.0);
        
        drawScene();
        
        glutSwapBuffers();
    }
    
    void reshape(int w, int h) {
        glViewport(0, 0, (GLsizei)w, (GLsizei)h);
        
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(60.0, (GLdouble)w / h, 0.2, 140.0);
        
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        
        gluLookAt(camera->getLookX(), camera->getLookY(), camera->getLookZ(),
                  0.0, 2.0, 0.0,
                  0.0, 1.0, 0.0);
    }
    

    void update() {
        waterModel->update();
        for (int i = 0; i < numDucks; i++) {
            duckModels[i]->update();
        }
        gunModel->updateBullets();
        for (int i = 0; i < numDucks; i++) {
             gunModel->checkCollisions(duckModels[i], scoreDisplay);
        }
    }

 

    Camera* getCamera() { return camera; }
    WaterModel* getWaterModel() { return waterModel; }
    BoothModel* getBoothModel() { return boothModel; }
    GunModel* getGunModel() { return gunModel; }
    int getNumDucks() { return numDucks; }
    DuckModel** getDuckModels() { return duckModels; }
    DuckModel* getDuckModel(int index) { 
        if (index >= 0 && index < numDucks) {
            return duckModels[index];
        }
        return nullptr;
    }
    ScoreDisplay* getScoreDisplay() { return scoreDisplay; }
   
    
private:
    QuadMesh* groundMesh;
    Camera* camera;
    BoothModel* boothModel;
    int numDucks;
    DuckModel* duckModels[5]; 
    WaterModel* waterModel;
    GunModel* gunModel;
    ScoreDisplay* scoreDisplay;
    
    GLuint topPanelTexture = 0;
    GLuint restBoothTexture = 0;

    GLuint groundTexture = 0;


    int meshSize;
    
    GLfloat light_position0[4];
    GLfloat light_position1[4];
    GLfloat light_diffuse[4];
    GLfloat light_specular[4];
    GLfloat light_ambient[4];
    
    void setupLighting() {
        glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);
        
        glLightfv(GL_LIGHT0, GL_POSITION, light_position0);
        glLightfv(GL_LIGHT1, GL_POSITION, light_position1);
        
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_LIGHT1);
    }
    
    void drawScene() {
        // Draw booth with all components
        glPushMatrix();
            glPushMatrix();
            boothModel->drawTopPanel();
            boothModel->drawBottomPanel();
            boothModel->drawRightPanel();
            boothModel->drawLeftPanel();
            scoreDisplay->draw();

            waterModel->draw();
            for (int i = 0; i < numDucks; i++) {
                duckModels[i]->draw();
            }
       
            gunModel->draw();
            gunModel->drawBullets();
        glPopMatrix();
        
        // Draw ground mesh
        glPushMatrix();
            glTranslatef(0.0, -5.0, 0.0);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, groundTexture);
            groundMesh->DrawMesh(meshSize);
            glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    }
};

// ============================================================================
// INPUT HANDLER CLASS
// ============================================================================
class InputHandler {
public:
    InputHandler(Camera* cam, DuckModel** ducks, int numDucks, WaterModel* water, BoothModel* booth, GunModel* gun)
        : camera(cam), duckModels(ducks), numDucks(numDucks), waterModel(water), boothModel(booth), gunModel(gun) {
        prevMouseX = 0;
        prevMouseY = 0;
        mouseLeftDown = false;
        mouseRightDown = false;
        currentButton = 0;
    }
    
    void handleKeyboard(unsigned char key, int x, int y) {
        switch (key) {   
            case 'e':
            case 'E':
                gunModel->shootGun();
                break;
            case 'r':
            case 'R':
                for (int i = 0; i < numDucks; i++) {
                    duckModels[i]->startAnimation();
                }
                break;
                
            case 'w':
            case 'W':
                waterModel->setWavesEnabled(!waterModel->areWavesEnabled());
                for (int i = 0; i < numDucks; i++) {
                    duckModels[i]->setWavesEnabled(waterModel->areWavesEnabled());
                }
                break;
                
            case 'd':
            case 'D':
                boothModel->setBottomPanelVisible(!boothModel->isBottomPanelVisible());
                break;
        }
        
        glutPostRedisplay();
    }
    

    void handleFunctionKeys(int key, int x, int y) {
        if (key == GLUT_KEY_F1) {
            // Help information
        }
        glutPostRedisplay();
    }
    

    void handleMouse(int button, int state, int x, int y) {
        currentButton = button;
        
        switch (button) {
            case GLUT_LEFT_BUTTON:

                break;
                
            case GLUT_RIGHT_BUTTON:
                /*
                if (state == GLUT_DOWN) {
                    mouseRightDown = true;
                    prevMouseY = y;
                } else if (state == GLUT_UP) {
                    mouseRightDown = false;
                }
                */
                
                break;
        }
        
        glutPostRedisplay();
    }
    

    void handleMouseMotion(int xMouse, int yMouse) {
        /*
        if (mouseLeftDown) {
            int deltaX = xMouse - prevMouseX;
            int deltaY = yMouse - prevMouseY;
            
            camera->move(-deltaX * 0.2, -deltaY * 0.2);
            
            prevMouseX = xMouse;
            prevMouseY = yMouse;
        }
        else if (mouseRightDown) {
            int deltaY = yMouse - prevMouseY;
            float zoomChange = -deltaY * 0.2 * 0.1;
            
            camera->zoom(zoomChange);
            
            prevMouseY = yMouse;
        }
        */
       gunModel->gunMovement(xMouse, yMouse, vWidth, vHeight);
    }

    /*
    void handlePassiveMouseMotion(int xMouse, int yMouse) {
        gunModel->gunMovement(xMouse, yMouse, vWidth, vHeight);
        glutPostRedisplay();
    }
    */
    

private:
    Camera* camera;
    DuckModel** duckModels;  // Array of duck pointers
    int numDucks;
    WaterModel* waterModel;
    BoothModel* boothModel;
    GunModel* gunModel;
    
    int prevMouseX;
    int prevMouseY;
    bool mouseLeftDown;
    bool mouseRightDown;
    int currentButton;
};


// ============================================================================
// GLOBAL OBJECTS AND CALLBACKS
// ============================================================================
Scene* scene = nullptr;
InputHandler* inputHandler = nullptr;

void display(void) {
    scene->display();
}

void reshape(int w, int h) {
    scene->reshape(w, h);
}

void mouse(int button, int state, int x, int y) {
    inputHandler->handleMouse(button, state, x, y);
}

void mouseMotionHandler(int xMouse, int yMouse) {
    inputHandler->handleMouseMotion(xMouse, yMouse);
}

/*
void passiveMouseMotionHandler(int xMouse, int yMouse) {
    inputHandler->handlePassiveMouseMotion(xMouse, yMouse);
}
*/

void keyboard(unsigned char key, int x, int y) {
    inputHandler->handleKeyboard(key, x, y);
}

void functionKeys(int key, int x, int y) {
    inputHandler->handleFunctionKeys(key, x, y);
}

void animationTimer(int param) {
    scene->update();
    glutPostRedisplay();
    glutTimerFunc(10, animationTimer, 0);
}


// ============================================================================
// MAIN
// ============================================================================
int main(int argc, char **argv)
{
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(vWidth, vHeight);
    glutInitWindowPosition(200, 30);
    glutCreateWindow("Carnival Target Shoot");

    // Initialize GLEW AFTER creating the OpenGL context
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error initializing GLEW: " << glewGetErrorString(err) << std::endl;
        return 1;
    }
    
    // Create scene and input handler
    scene = new Scene();
    scene->init(vWidth, vHeight);
    
    inputHandler = new InputHandler(
        scene->getCamera(),
        scene->getDuckModels(),      // Pass array of ducks
        scene->getNumDucks(),  
        scene->getWaterModel(),
        scene->getBoothModel(),
        scene->getGunModel()
    );
    
    // Register callback functions
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotionHandler);
    //glutPassiveMotionFunc(passiveMouseMotionHandler);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(functionKeys);
    
    // Start animation timer
    glutTimerFunc(10, animationTimer, 0);
    
    // Start event loop
    glutMainLoop();
    
    // Cleanup
    delete inputHandler;
    delete scene;
    
    return 0;
}