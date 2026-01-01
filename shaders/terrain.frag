#version 330 core
in VS_OUT {
    vec3 fragPos;
    vec4 FragPosLightSpace;
} fs_in;

out vec4 FragColor;

uniform vec3 cameraPos;
uniform vec3 lightPos;
uniform float gridSize;
uniform float gridSpacing;
uniform sampler2D shadowMap;

float ShadowCalculation(vec4 fragPosLightSpace)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    if(projCoords.z > 1.0)
        return 0.0;
        
    float closestDepth = texture(shadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;

    // Use a constant bias
    float bias = 0.005;

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;
    return shadow;
}

// Procedural grid pattern with anti-aliasing
float gridPattern(vec3 pos)
{
    // Calculate grid coordinates
    vec2 coord = pos.xz / gridSpacing;
    vec2 grid = abs(fract(coord) - 0.5);
    
    // Use derivatives for anti-aliasing
    vec2 derivative = fwidth(coord);
    
    // Super thick, bold grid lines
    float lineWidth = 0.2;  // Very thick for maximum visibility
    vec2 lines = smoothstep(derivative * 2.5, derivative * 0.2, grid - lineWidth);
    
    return max(lines.x, lines.y);
}

void main()
{
    // Get grid pattern - scale it up for even more visibility
    float gridLine = gridPattern(fs_in.fragPos);
    
    // Very dark base for maximum contrast
    vec3 baseColor = vec3(0.05, 0.25, 0.05);  // Almost black-green
    
    // Bright white grid for maximum visibility
    vec3 gridColor = vec3(1.0, 1.0, 1.0);
    
    // Maximum grid visibility
    vec3 finalColor = mix(baseColor, gridColor, gridLine);

    // Apply shadow darkening
    float shadow = ShadowCalculation(fs_in.FragPosLightSpace);
    finalColor *= mix(1.0, 0.4, shadow);
    
    // Minimal fog to see far grid
    float dist = length(fs_in.fragPos - cameraPos);
    float fog = exp(-0.001 * dist * dist);
    
    finalColor = mix(vec3(0.3, 0.4, 0.5), finalColor, fog);
    
    FragColor = vec4(finalColor, 1.0);
}
