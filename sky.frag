#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform vec3 lightDirection;   // Sun direction
uniform mat4 invView;          // Inverse view matrix
uniform mat4 invProjection;    // Inverse projection matrix
uniform vec3 camPos;
uniform float duskFactor;      // 0 = day, 1 = dusk
uniform float nightFactor;     // 0 = day, 1 = night

// Sky gradient colors
const vec3 skyTop     = vec3(0.32, 0.55, 1.00);
const vec3 skyHorizon = vec3(0.66, 0.80, 1.00);

// Sun parameters
const vec3 sunColor    = vec3(1.0, 0.95, 0.2);
const vec3 sunHaloColor = vec3(1.0, 0.4, 0.2);
const float sunSize    = 0.04; // angular radius of sun
const float haloSize   = 3.14; // angular radius of halo

// Stars
const int NUM_STARS = 100;  // Number of stars

// Hash function to generate pseudo-random number [0,1] from float
float rand(float n) {
    return fract(sin(n) * 43758.5453123);
}

// Generate a unit vector direction for a star based on its index
vec3 randomStarDir(float index) {
    float theta = rand(index) * 6.2831853; // 0..2*pi
    float phi = acos(2.0 * rand(index + 1.0) - 1.0); // 0..pi
    return normalize(vec3(
        sin(phi) * cos(theta),
        cos(phi),
        sin(phi) * sin(theta)
    ));
}

// Convert UV coordinates to world-space ray
vec3 getWorldRay(vec2 uv) {
    vec4 ndc = vec4(uv * 2.0 - 1.0, 1.0, 1.0); // NDC
    vec4 viewDir = invProjection * ndc;         // View space
    viewDir /= viewDir.w;
    viewDir.w = 0.0;
    vec3 worldRay = normalize((invView * viewDir).xyz);
    return worldRay;
}

void main() {
    vec3 ray = getWorldRay(vUV);

    // Base sky gradient
    float t = clamp(ray.y * 0.5 + 0.5, 0.0, 1.0);
    vec3 sky = mix(skyHorizon, skyTop, t);

    // Sun
    vec3 sunDir = normalize(-lightDirection);
    float cosAngle = dot(ray, sunDir);
    float angle = acos(clamp(cosAngle, -1.0, 1.0));

    // Sun halo
    float haloFactor = clamp(1.0 - angle / haloSize, 0.0, 1.0);
    haloFactor = pow(haloFactor * duskFactor, 8.0);

    vec3 finalColor;
    if (angle < sunSize) {
        finalColor = sunColor;
    } else {
        finalColor = mix(sky, sunHaloColor, haloFactor * duskFactor);
    }

    // Apply night factor to darken the sky
    finalColor = mix(finalColor, vec3(0.0, 0.0, 0.05), nightFactor);

    // ------------------------
    // Stars
    // ------------------------
    if (nightFactor > 0.0) { // only visible at night
        for (int i = 0; i < NUM_STARS; i++) {
            vec3 starDir = randomStarDir(float(i));
            float starCosAngle = dot(ray, starDir);
            if (starCosAngle > 0.999999) { // angle threshold ~2-3 degrees
                float brightness = 0.5 + 0.5 * rand(float(i) + 2.0); // random brightness
                finalColor += vec3(brightness);
            }
        }
    }

    FragColor = vec4(finalColor, 1.0);
}
