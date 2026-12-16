#version 330 core

in vec2 fragUV;
out vec4 fragColor;

uniform sampler2D myTexture;
uniform float exposure;

void main() {
    vec4 scene = texture(myTexture, fragUV);
    vec3 hdr = max(scene.rgb, vec3(0.0));
    vec3 mapped = vec3(1.0) - exp(-hdr * exposure);
    fragColor = vec4(pow(mapped, vec3(1.0 / 2.2)), scene.a);
}
