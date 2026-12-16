#version 330 core

in vec2 fragUV;
out vec4 fragColor;

uniform sampler2D myTexture;
uniform sampler2D bloomTexture;
uniform float intensity;

void main() {
    vec4 scene = texture(myTexture, fragUV);
    vec3 glow = texture(bloomTexture, fragUV).rgb;
    fragColor = vec4(scene.rgb + intensity * glow, scene.a);
}
