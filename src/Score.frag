#version 120

varying vec2 vTexCoord;
uniform int score;
uniform int digitPosition; // 0 = ones, 1 = tens, 2 = hundreds

// Integer modulo function (since % doesn't work in GLSL 1.20)
int imod(int a, int b) {
    return a - (b * (a / b));
}

// Simple 7-segment display style digits
// Each digit is defined as a 5x7 grid
bool getPixel(int digit, int x, int y) {
    // Normalize coordinates (0-4 for x, 0-6 for y)
    if (x < 0 || x > 4 || y < 0 || y > 6) return false;
    
    // Define digits 0-9 as patterns
    if (digit == 0) {
        if (y == 0 || y == 6) return (x >= 1 && x <= 3);
        if (x == 0 || x == 4) return (y >= 1 && y <= 5);
        return false;
    }
    else if (digit == 1) {
        return (x == 2 || (x == 1 && y == 1));
    }
    else if (digit == 2) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        if (y < 3) return (x == 4);
        if (y > 3) return (x == 0);
        return false;
    }
    else if (digit == 3) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        return (x == 4);
    }
    else if (digit == 4) {
        if (y <= 3) return (x == 0 || x == 4);
        if (y == 3) return true;
        return (x == 4);
    }
    else if (digit == 5) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        if (y < 3) return (x == 0);
        if (y > 3) return (x == 4);
        return false;
    }
    else if (digit == 6) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        if (y > 3) return (x == 0 || x == 4);
        if (y < 3) return (x == 0);
        return false;
    }
    else if (digit == 7) {
        if (y == 0) return (x >= 0 && x <= 4);
        return (x == 4);
    }
    else if (digit == 8) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        return (x == 0 || x == 4);
    }
    else if (digit == 9) {
        if (y == 0 || y == 3 || y == 6) return (x >= 0 && x <= 4);
        if (y < 3) return (x == 0 || x == 4);
        if (y > 3) return (x == 4);
        return false;
    }
    
    return false;
}

void main() {
    // Extract the digit to display based on position
    int digit = 0;
    int tempScore = score;
    
    if (digitPosition == 0) {
        digit = imod(tempScore, 10); // Ones place
    } else if (digitPosition == 1) {
        digit = imod(tempScore / 10, 10); // Tens place
    } else if (digitPosition == 2) {
        digit = imod(tempScore / 100, 10); // Hundreds place
    }
    
    // Map texture coordinates to digit grid
    int pixelX = int(vTexCoord.x * 5.0);
    int pixelY = int((1.0 - vTexCoord.y) * 7.0); // Flip Y
    
    // Check if this pixel should be lit
    bool lit = getPixel(digit, pixelX, pixelY);
    
    if (lit) {
        // Bright green/yellow for lit segments
        gl_FragColor = vec4(0.2, 1.0, 0.2, 1.0);
    } else {
        // Dark background
        gl_FragColor = vec4(0.1, 0.1, 0.1, 1.0);
    }
}