#version 120

varying vec3 vObjectPos;

void main() {
    // Calculate distance from center (0,0) in the x-y plane
    float dist = sqrt(vObjectPos.x * vObjectPos.x + vObjectPos.y * vObjectPos.y);
    
    // Define Colors
    vec4 red = vec4(0.85, 0.12, 0.16, 1.0);
    vec4 white = vec4(0.93, 0.93, 0.93, 1.0);
    
    // Ring Logic (Radius 1.5 total)
    if (dist < 0.3) {
        gl_FragColor = red; // Bullseye
    }
    else if (dist < 0.6) {
        gl_FragColor = white; // Inner Ring
    }
    else if (dist < 0.9) {
        gl_FragColor = red; // Middle Ring
    }
    else if (dist < 1.2) {
        gl_FragColor = white; // Outer Ring
    }
    else if (dist < 1.5) {
        gl_FragColor = red; // Edge Ring
    }
    else {
        // Discard pixels outside the radius to create a circle
        discard; 
    }
}