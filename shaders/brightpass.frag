#version 330 core

in vec2 fragUV;
out vec4 fragColor;

uniform sampler2D myTexture;
uniform float threshold;

void main() {
    vec3 color = texture(myTexture, fragUV).rgb;
    float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
    fragColor = vec4(luminance > threshold ? color : vec3(0.0), 1.0);
}
