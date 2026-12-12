#version 330 core
// M2: 2D buttons - sample the button image, brighten the active one
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D buttonTex;
uniform bool isActive;

void main()
{
    vec4 color = texture(buttonTex, TexCoord);
    if (isActive)
        color.rgb *= 1.4; // highlight the active view button
    FragColor = color;
}