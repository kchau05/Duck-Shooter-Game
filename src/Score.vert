#version 120

varying vec2 vTexCoord;

void main() {
    // Pass texture coordinates to fragment shader
    vTexCoord = gl_MultiTexCoord0.xy;
    
    // Transform vertex position
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}