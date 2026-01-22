#version 120

// Varying to pass the object space position to fragment shader
varying vec3 vObjectPos;

void main() {
    // Pass the vertex position (in object space) directly to the fragment shader
    // We use this to calculate distance from center (0,0,0)
    vObjectPos = gl_Vertex.xyz;
    
    // Standard transformation
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}