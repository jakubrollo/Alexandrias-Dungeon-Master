uniform sampler2D texture;
uniform bool hasTexture;

uniform float radius;
uniform vec2 screenSize; // Assuming screenSize contains the width and height of the screen

void main()
{
    vec4 ambient = vec4(0.00, 0.00, 0.0, 0);

    // Calculate the center of the screen
    vec2 centerScreen = screenSize / 2.0;

    // Calculate distance from fragment to the center of the screen
    vec2 fragToCenter = centerScreen - gl_FragCoord.xy;
    float distance = length(fragToCenter);

    // Define the radius of the light effect

    // Calculate the light intensity based on distance
    float intensity = 1.0 - clamp(distance / radius, 0.0, 1.0);

    vec4 pixel = texture2D(texture, gl_TexCoord[0].xy);

    if (hasTexture == true)
    {
        // Apply lighting effect with attenuation
        gl_FragColor = gl_Color * pixel * (ambient + vec4(intensity, intensity, intensity, 1.0));
    }
    else
    {
        gl_FragColor = gl_Color;
    }
}