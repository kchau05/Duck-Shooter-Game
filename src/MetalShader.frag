#version 120

varying vec3 Normal;
varying vec3 FragPos;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 metalColor;

void main() {
    vec3 normal = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    
    // Diffuse component (very low for metals)
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = metalColor * diff * 0.1;
    
    // Specular component (high for metals)
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64.0);
    vec3 specular = lightColor * spec * 0.8;
    
    // Rim lighting for metallic edge glow
    float rim = 1.0 - max(dot(normal, viewDir), 0.0);
    rim = pow(rim, 3.0);
    vec3 rimLight = metalColor * rim * 0.3;
    
    // Combine all components
    vec3 result = diffuse + specular + rimLight;
    
    gl_FragColor = vec4(result, 1.0);
}