#version 330 core

in vec2 fragUV;
out vec4 fragColor;

uniform sampler2D myTexture;
uniform bool horizontal;

void main() {
    vec2 texel = 1.0 / vec2(textureSize(myTexture, 0));
    vec2 axis = horizontal ? vec2(texel.x, 0.0) : vec2(0.0, texel.y);

    vec3 sum = texture(myTexture, fragUV).rgb;
    float totalWeight = 1.0;
    for (int i = 1; i <= 4; ++i) {
        float distance = float(i);
        float weight = exp(-distance * distance / 8.0);
        vec2 offset = axis * (2.0 * distance);
        sum += weight * (texture(myTexture, fragUV + offset).rgb
                       + texture(myTexture, fragUV - offset).rgb);
        totalWeight += 2.0 * weight;
    }
    fragColor = vec4(sum / totalWeight, 1.0);
}
