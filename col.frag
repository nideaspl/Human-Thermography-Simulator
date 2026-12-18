#version 330 core

in vec3 col;
in vec3 nor;
in vec3 FragPos;
in float hasHeatValue;

uniform vec3 directionalLightDirection;
uniform vec3 directionalLightColour;

uniform vec3 positionalLightPos;
uniform vec3 positionalLightColour;

uniform vec3 spotLightPos;
uniform vec3 spotLightDirection;
uniform vec3 spotLightColour;

uniform vec3 camPos;

uniform bool isPositionalLightOn;
uniform bool isSpotLightOn;

uniform float sunFactor;   // 0 = night, 1 = day

uniform float time;
uniform float baseTemperature;
uniform sampler2D Texture;


out vec4 fragColour;

vec3 CalculateDirectionalLight()
{
    vec3 N = normalize(nor);
    vec3 L = normalize(-directionalLightDirection);
    vec3 V = normalize(camPos - FragPos);
    vec3 R = reflect(-L, N);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(V, R), 0.0), 128.0);

    float amb = mix(0.5, 0.2, 1 - sunFactor);

    return (amb + diff + spec) * directionalLightColour;
}



vec3 CalculatePositionalLight()
{
    if (!isPositionalLightOn) return vec3(0.0);

    vec3 N = normalize(nor);
    vec3 L = normalize(positionalLightPos - FragPos);
    vec3 V = normalize(camPos - FragPos);
    vec3 R = reflect(-L, N);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(V, R), 0.0), 128.0);
    float amb = 0.2;

    float d = length(positionalLightPos - FragPos);
    float att = 1.0 / (1.0 + 0.02 * d + 0.005 * d * d);

    return (amb + diff + spec) * att * positionalLightColour;
}

vec3 CalculateSpotLight()
{
    if (!isSpotLightOn) return vec3(0.0);

    vec3 N = normalize(nor);
    vec3 L = normalize(spotLightPos - FragPos);
    vec3 V = normalize(camPos - FragPos);
    vec3 R = reflect(-L, N);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(V, R), 0.0), 128.0);
    float amb = 0.15;

    float d = length(spotLightPos - FragPos);
    float att = 1.0 / (1.0 + 0.02 * d + 0.005 * d * d);

    float cutoff = cos(radians(30.0));
    float theta = dot(normalize(-L), normalize(spotLightDirection));

    if (theta < cutoff)
        return amb * att * spotLightColour;

    return (amb + diff + spec) * att * spotLightColour;
}

vec3 ThermalColor(float t)
{
    t = clamp(t, 0.0, 1.0);

    // Smooth false-color thermal palette
    if (t < 0.25)
        return mix(vec3(0.0, 0.0, 0.5), vec3(0.0, 1.0, 1.0), t / 0.25); // blue 2 cyan
    else if (t < 0.5)
        return mix(vec3(0.0, 1.0, 1.0), vec3(0.0, 1.0, 0.0), (t - 0.25) / 0.25); // cyan 2 green
    else if (t < 0.75)
        return mix(vec3(0.0, 1.0, 0.0), vec3(1.0, 1.0, 0.0), (t - 0.5) / 0.25); // green 2 yellow
    else
        return mix(vec3(1.0, 1.0, 0.0), vec3(1.0, 0.0, 0.0), (t - 0.75) / 0.25); // yellow 2 red
}


void main()
{
/*
	if (hasHeatValue > 0.5f) {
		fragColour = vec4(col, 1.0);
		return;
	}
    */

/*
    if (hasHeatValue > 0.5)
    {
        // Fake heat value (choose ONE source)

        // Option A: use grayscale intensity
        float heat = col.r;
        vec3 thermal = ThermalColor(heat);

        fragColour = vec4(thermal, 1.0);
        return;
    }
*/

    if (hasHeatValue > 0.5)
    {
        // --- Remap heat to a sub-range ---
        float heatMin = baseTemperature;        // start of the thermal section
        float heatMax = min(baseTemperature + 0.5, 1.0); // width of the section (e.g., 0.5)
    
        float heat = col.r; // original heat value [0,1]
        heat = mix(heatMin, heatMax, heat); // remap into [heatMin, heatMax]

        // --- Edge enhancement ---
        vec3 N = normalize(nor);
        vec3 V = normalize(camPos - FragPos);
        float edgeFactor = 1.0 - max(dot(N, V), 0.0); // more oblique = hotter
        heat = clamp(heat + 0.2 * edgeFactor, 0.0, 1.0);

        // --- Apply thermal color mapping ---
        vec3 thermal = ThermalColor(heat);
        fragColour = vec4(thermal, 1.0);
        return;
    }


    // --- Lighting accumulation ---
    vec3 lighting = vec3(0.0);

    lighting += CalculateDirectionalLight() * sunFactor;
    lighting += CalculatePositionalLight();
    lighting += CalculateSpotLight();

    // Global ambient so scene never goes black
    lighting += 0.05 * col;

    fragColour = vec4(lighting * col, 1.0);
}
 