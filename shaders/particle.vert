#version 330 core
layout (location = 0) in vec2 vertex; // <vec2 position, vec2 texCoords>

uniform vec3 offset;
uniform vec4 color;

// uniform mat4's for the view and projection matrix
uniform mat4 projMatrix;
uniform mat4 viewMatrix;

out vec2 uvCoords;
out vec4 particleColor;

void main()
{
    float scale = 0.2f;
    particleColor = color;

    // generated with Claude (start)
    vec3 camRight = vec3(viewMatrix[0][0], viewMatrix[1][0], viewMatrix[2][0]);
    vec3 camUp    = vec3(viewMatrix[0][1], viewMatrix[1][1], viewMatrix[2][1]);
    // generated with Claude (end)

    vec3 worldPos = offset + (camRight * vertex.x + camUp * vertex.y) * scale;
    uvCoords = vertex + 0.5;

    gl_Position = projMatrix * viewMatrix * vec4(worldPos, 1.0);

}