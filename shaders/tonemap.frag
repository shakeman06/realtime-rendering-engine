#version 330 core

in vec2 fragUV;
out vec4 fragColor;

uniform sampler2D myTexture;
uniform float exposure;

// Shoulder tone curve: values below KNEE pass through unchanged, so shadows, mid-tones and colour stay
// as they are with Tone Mapping off; brighter values roll off smoothly towards 1.0 instead of clipping.
// The scene is already in display space, so there is no gamma step.
const float KNEE = 0.8;

vec3 shoulder(vec3 x) {
    vec3 rolled = KNEE + (1.0 - KNEE) * (1.0 - exp(-(x - KNEE) / (1.0 - KNEE)));
    return mix(x, rolled, step(KNEE, x));
}

void main() {
    vec4 scene = texture(myTexture, fragUV);
    vec3 hdr = max(scene.rgb, vec3(0.0)) * exposure;
    fragColor = vec4(shoulder(hdr), scene.a);
}
