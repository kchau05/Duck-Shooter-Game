#version 120

attribute vec3 aVertexPosition;
attribute vec3 aVertexNormal;

varying vec3 Normal;
varying vec3 FragPos;

uniform mat4 uMVMatrix;
uniform mat4 uPMatrix;
uniform mat3 uNMatrix;

void main() {
    FragPos = vec3(uMVMatrix * vec4(aVertexPosition, 1.0));
    Normal = uNMatrix * aVertexNormal;
    gl_Position = uPMatrix * uMVMatrix * vec4(aVertexPosition, 1.0);
}