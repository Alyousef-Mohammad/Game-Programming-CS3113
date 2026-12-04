#version 330

const float RED_LUM_CONSTANT   = 0.2126;
const float GREEN_LUM_CONSTANT = 0.7152;
const float BLUE_LUM_CONSTANT  = 0.0722;

uniform sampler2D texture0;
uniform int   roomColour;   // 1 red, 2 green, 3 blue, 4 white
uniform float strength;     // 0 = normal, 0.75 = full tint

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord);

    if (strength <= 0.0)
    {
        finalColor = color;
        return;
    }

    vec3 tintColour = vec3(1.0, 1.0, 1.0);                        // white
    if      (roomColour == 1) tintColour = vec3(1.0, 0.35, 0.35); // red
    else if (roomColour == 2) tintColour = vec3(0.35, 1.0, 0.35); // green
    else if (roomColour == 3) tintColour = vec3(0.35, 0.35, 1.0); // blue

    float luminance = dot(vec3(RED_LUM_CONSTANT, GREEN_LUM_CONSTANT, BLUE_LUM_CONSTANT), color.rgb);
    vec3  tinted    = clamp(luminance * 1.6, 0.0, 1.0) * tintColour;

    finalColor = vec4(mix(color.rgb, tinted, strength), color.a);
}