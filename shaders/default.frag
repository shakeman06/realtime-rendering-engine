#version 330 core

in vec3 worldPos;
in vec3 worldNormal;

out vec4 fragColor;

uniform float k_a;
uniform float k_d;
uniform float k_s;
uniform vec3 camPos;

// material
uniform vec3 cAmbient;
uniform vec3 cDiffuse;
uniform vec3 cSpecular;
uniform vec3 cEmissive;   // glow, added after lighting so it can go above 1 for bloom
uniform float shininess;

// DEPTH!
uniform float depthNear;
uniform float depthFar;
uniform float depthDim;

// light struct
struct Light {
    int type;
    vec3 color;
    vec3 pos;
    vec3 dir;
    vec3 att;
    float angle;
    float penumbra;
};

uniform Light lights[8];
uniform int numLights;
uniform bool useHDRLighting;

const float PI = 3.14159265;

// genertaed with Claude (start)
float calcAttenuation(Light light, float d) {
    if (useHDRLighting) {
        return 1.0 / max(d * d, 0.0001);
    }
    vec3 f = light.att;
    return min(1.0, 1.0 / (f.x + f.y * d + f.z * d * d));
}
// generated with Claude (end)

// using falloff from Raytrace
float spotFalloff(Light light, vec3 L) {
    float x = acos(clamp(dot(normalize(-L), normalize(light.dir)), -1.0, 1.0));
    float outer = light.angle;
    float inner = light.angle - light.penumbra;

    if (x <= inner) return 1.0;
    if (x >= outer) return 0.0;
    float t = (x - inner) / (outer - inner);
    return 1.0 - (-2.0 * t * t * t + 3.0 * t * t);
}

void main() {
    vec3 N = normalize(worldNormal);
    vec3 camNorm = normalize(camPos - worldPos);

    // add ambient component to output color
    vec3 color = k_a * cAmbient / (useHDRLighting ? PI : 1.0);

    // for each light
    for (int i = 0; i < numLights; i++) {
        Light light = lights[i];
        float intensity = 1.0;
        vec3 lightVec = light.pos - worldPos;
        float lightLength = length(lightVec);
        vec3 L;

        if (light.type == 0) {
            // point light
            L = normalize(lightVec);
            intensity = calcAttenuation(light, lightLength);
        } else if (light.type == 1) {
            L = normalize(-light.dir);
        } else if (light.type == 2) {
            // spot lgiht
            L = normalize(lightVec);
            intensity = calcAttenuation(light, lightLength) * spotFalloff(light, L);
        } else {
            continue;
        }

        // add diffuse component to output color
        float NL = clamp(dot(N, L), 0.0, 1.0);
        vec3 diffIntensity = k_d * NL * cDiffuse;

        // add specular component to output color

        vec3 R = 2.0 * dot(N, L) * N - L; // generated with Claude

        float specIntensity = clamp(dot(R, camNorm), 0.0, 1.0);
        float reflIntensity = 0.0;

        // generated with Claude
        if (specIntensity > 0.0 && NL > 0.0 && (!useHDRLighting || shininess > 0.0)) {
            reflIntensity = k_s * pow(specIntensity, shininess);
        }
        // generated with Claude
        if (useHDRLighting) {
            intensity *= 40.0;
            diffIntensity /= PI;
            reflIntensity *= (shininess + 2.0) / (2.0 * PI) * NL;
        }
        color += intensity * light.color * (diffIntensity + reflIntensity * cSpecular);
    }

    float depthT = smoothstep(depthNear, max(depthFar, depthNear + 0.01), length(camPos - worldPos));
    color *= mix(1.0, 1.0 - depthDim, depthT);

    vec3 lit = useHDRLighting ? max(color, vec3(0.0)) : clamp(color, 0.0, 1.0);
    fragColor = vec4(lit + cEmissive, 1.0);
}
