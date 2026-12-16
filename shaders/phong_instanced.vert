#version 330 core

layout(location = 0) in vec3 position3d;
layout(location = 1) in vec3 normal3d;
layout(location = 2) in mat4 instanceMatrix;   // takes slots 2, 3, 4 and 5

out vec3 worldNormal;
out vec3 worldPos;

uniform mat4 viewMatrix;
uniform mat4 projMatrix;

void main() {
    vec4 world4 = instanceMatrix * vec4(position3d, 1.0);
    worldPos = vec3(world4);

    // Instances only use rotation, translation and uniform scale, so the matrix itself rotates
    // normals correctly once normalized (no per-vertex inverse needed)
    worldNormal = normalize(mat3(instanceMatrix) * normal3d);

    gl_Position = projMatrix * viewMatrix * world4;
}