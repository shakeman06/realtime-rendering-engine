#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

out vec3 worldPos;
out vec3 worldNormal;

uniform mat4 modelMatrix;

uniform mat4 projMatrix;
uniform mat4 viewMatrix;

void main() {
    worldPos = vec3(modelMatrix * vec4(position, 1.0));
    worldNormal = normalize(mat3(transpose(inverse(modelMatrix))) * normal);

    gl_Position = projMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);

}
