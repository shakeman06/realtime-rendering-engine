#version 330 core
in vec2 uvCoords;
in vec4 particleColor;
out vec4 fragColor;

void main()
{
    // temp soft circle generated with Claude (start)
    float d = length(uvCoords - vec2(0.5)) * 2.0;    // 0 at the center, 1 at the edge
    if (d > 1.0) discard;                      // cut the square into a circle
    float fade = 1.0 - smoothstep(0.5, 1.0, d);
    fragColor = vec4(particleColor.rgb, particleColor.a * fade);
    // generated with Claude
}