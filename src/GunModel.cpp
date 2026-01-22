#include "GunModel.h"
#include <cmath>

GunModel::GunModel() {
    // Initialize gun dimensions
    gunWidth = 0.4;
    gunLength = 0.4;
    gunDepth = 1.5;
    
    // FIXED pivot point
    pivotX = 0.0f;     
    pivotY = 1.0f;     
    pivotZ = 17.0f;    
    
    // Initial rotation angles
    horizontalAngle = 0.0f;  
    verticalAngle = 0.0f;   
    
    // Aiming limits
    maxHorizontalAngle = 20.0f;   
    minVerticalAngle = 1.0f;    
    maxVerticalAngle = 10.0f;    
    
    bulletSpeed = 1.0f;
    maxDistance = 50.0f;
    
    // Gun gray material
    mat_ambient[0] = 0.25f;
    mat_ambient[1] = 0.25f;
    mat_ambient[2] = 0.5f;
    mat_ambient[3] = 1.0f;
    
    mat_diffuse[0] = 0.1f;
    mat_diffuse[1] = 0.1f;
    mat_diffuse[2] = 0.1f;
    mat_diffuse[3] = 1.0f;
    
    mat_specular[0] = 0.1f;
    mat_specular[1] = 0.1f;
    mat_specular[2] = 0.1f;
    mat_specular[3] = 1.0f;
    
    mat_shininess[0] = 90.0F;
}

void GunModel::draw() {
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
        
        // Move to FIXED pivot point
        glTranslatef(pivotX, pivotY, pivotZ);
        
        // Rotate around this FIXED point
        glRotatef(horizontalAngle, 0, 1, 0);  // Yaw (left-right)
        glRotatef(verticalAngle, 1, 0, 0);    // Pitch (up-down)
        
        // Offset gun forward from pivot (so it rotates around your hand position)
        glTranslatef(0, 0, -1.5);  // Gun extends forward from pivot
        
        // Gun barrel
        glPushMatrix();
            glScalef(gunWidth, gunLength, gunDepth);
            glutSolidCube(1.0);
        glPopMatrix();
        
        // Gun handle
        glPushMatrix();
            glTranslatef(0, -0.3, 0.5);
            glScalef(0.25, 0.8, 0.25);
            glutSolidCube(1.0);
        glPopMatrix();

        // Draw crosshair
        glPushMatrix();
            // Position crosshair along gun direction
            glTranslatef(0.0f, 0.0f, -15.0f);
            
            glDisable(GL_LIGHTING);
            glColor3f(0.0f, 1.0f, 0.0f);
            glLineWidth(2.0f);
            
            float chSize = 0.2f;
            glBegin(GL_LINES);
                glVertex3f(-chSize, 0.0f, 0.0f);
                glVertex3f(chSize, 0.0f, 0.0f);
                glVertex3f(0.0f, -chSize, 0.0f);
                glVertex3f(0.0f, chSize, 0.0f);
            glEnd();
            
            glLineWidth(1.0f);
            glEnable(GL_LIGHTING);
            glColor3f(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    glPopMatrix();

    // Draw all bullets
    for (auto& bullet : bullets) {
        if (bullet.active) {
            bullet.draw();
        }
    }
}

void GunModel::gunMovement(int mouseX, int mouseY, int screenWidth, int screenHeight) {
    // Map mouse position to angles
    float centerX = screenWidth / 2.0f;
    float centerY = screenHeight / 2.0f;
    
    // Horizontal angle (yaw) - left/right rotation around FIXED pivot
    float mouseOffsetX = (mouseX - centerX) / centerX;
    horizontalAngle = -mouseOffsetX * maxHorizontalAngle;
    
    // Clamp horizontal angle
    if (horizontalAngle > maxHorizontalAngle) horizontalAngle = maxHorizontalAngle;
    if (horizontalAngle < -maxHorizontalAngle) horizontalAngle = -maxHorizontalAngle;
    
    // Vertical angle (pitch) - up/down rotation around FIXED pivot
    float mouseOffsetY = (mouseY - centerY) / centerY;
    verticalAngle = -mouseOffsetY * 20.0f;  // Negative because mouse Y is inverted
    
    // Clamp vertical angle
    if (verticalAngle > maxVerticalAngle) verticalAngle = maxVerticalAngle;
    if (verticalAngle < minVerticalAngle) verticalAngle = minVerticalAngle;

    
}

void GunModel::getGunDirection(float& dx, float& dy, float& dz) {
    // Calculate direction vector based on rotation angles
    float hAngleRad = horizontalAngle * M_PI / 180.0f;
    float vAngleRad = verticalAngle * M_PI / 180.0f;
    
    // Direction the gun is pointing (after rotation)
    dx = -sin(hAngleRad) * cos(vAngleRad);  // CHANGED: Added negative sign
    dy = sin(vAngleRad);
    dz = -cos(hAngleRad) * cos(vAngleRad);
    
    // Normalize (should already be normalized, but just to be safe)
    float length = sqrt(dx*dx + dy*dy + dz*dz);
    if (length > 0.0f) {
        dx /= length;
        dy /= length;
        dz /= length;
    }
}

void GunModel::getGunPosition(float& x, float& y, float& z) {
    // Calculate the actual gun tip position after rotation
    float hAngleRad = horizontalAngle * M_PI / 180.0f;
    float vAngleRad = verticalAngle * M_PI / 180.0f;
    
    // Gun barrel extends forward from pivot
    float gunTipOffset = 3.0f;
    
    // Apply rotation to get world position
    float offsetX = gunTipOffset * -sin(hAngleRad) * cos(vAngleRad);  // CHANGED: Added negative
    float offsetY = gunTipOffset * sin(vAngleRad);
    float offsetZ = gunTipOffset * -cos(hAngleRad) * cos(vAngleRad);
    
    x = pivotX + offsetX;
    y = pivotY + offsetY;
    z = pivotZ + offsetZ;
}

void GunModel::drawBullets() {
    for (auto& bullet : bullets) {
        if (bullet.active) {
            bullet.draw();
        }
    }
}


void GunModel::shootGun() {
    Bullet newBullet;
    
    // Start bullet at gun position
    getGunPosition(newBullet.x, newBullet.y, newBullet.z);
    
    // Get the crosshair position (where we want to hit)
    float targetX, targetY, targetZ;
    getCrosshairPosition(targetX, targetY, targetZ);
    
    // Calculate direction from gun to crosshair
    float dx = targetX - newBullet.x;
    float dy = targetY - newBullet.y;
    float dz = targetZ - newBullet.z;
    
    // Normalize the direction vector
    float length = sqrt(dx*dx + dy*dy + dz*dz);
    if (length > 0.0f) {
        dx /= length;
        dy /= length;
        dz /= length;
    }
    
    newBullet.dx = dx * bulletSpeed;
    newBullet.dy = dy * bulletSpeed;
    newBullet.dz = dz * bulletSpeed;
    
    newBullet.r = 0.1f; 
    newBullet.active = true;
    newBullet.returning = false;
    
    bullets.push_back(newBullet);
}


void GunModel::updateBullets() {
    for (auto& bullet : bullets) {
        if (!bullet.active) continue;
        
        // Update bullet position
        bullet.x += bullet.dx;
        bullet.y += bullet.dy;
        bullet.z += bullet.dz;
        
        // Calculate distance traveled
        float startX, startY, startZ;
        getGunPosition(startX, startY, startZ);
        
        float dx = bullet.x - startX;
        float dy = bullet.y - startY;
        float dz = bullet.z - startZ;
        float distance = sqrt(dx*dx + dy*dy + dz*dz);
        
        // Deactivate if too far
        if (distance > maxDistance) {
            bullet.active = false;
        }
    }
    
    // Remove inactive bullets
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
            [](const Bullet& b) { return !b.active; }),
        bullets.end()
    );
}


void GunModel::checkCollisions(DuckModel* duck, ScoreDisplay* scoreDisplay) {
    if (!duck || duck->getIsFlipped()) return;
    
    float duckX = duck->getTargetX();
    float duckY = duck->getTargetY();
    float duckZ = 0.0f;
    float duckRadius = 1.5f;
    
    for (auto& bullet : bullets) {
        if (!bullet.active) continue;
        
        float dx = bullet.x - duckX;
        float dy = bullet.y - duckY;
        float dz = bullet.z - duckZ;
        
        float distance = sqrt(dx*dx + dy*dy + dz*dz);
        
        if (distance < (duckRadius + bullet.r)) {
            bullet.active = false;
            duck->flip();
            
            // Increment score
            if (scoreDisplay) {
                scoreDisplay->incrementScore(1);  
            }
            
            break;
        }
    }
}


void GunModel::getCrosshairPosition(float& x, float& y, float& z) {
    // The crosshair is positioned at a fixed distance along the gun direction
    float crosshairDistance = 15.0f; // Same as your crosshair translate distance
    
    // Get gun direction
    float dx, dy, dz;
    getGunDirection(dx, dy, dz);
    
    // Get gun position
    float gunX, gunY, gunZ;
    getGunPosition(gunX, gunY, gunZ);
    
    // Calculate crosshair position by extending along gun direction
    x = gunX + dx * crosshairDistance;
    y = gunY + dy * crosshairDistance;
    z = gunZ + dz * crosshairDistance;
}