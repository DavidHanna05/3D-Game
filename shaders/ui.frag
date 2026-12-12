#version 430 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D buttonTex;
uniform bool isActive;

void main()
{
    vec4 color = texture(buttonTex, TexCoord);
    if (isActive)
        color.rgb *= 1.4;
    FragColor = color;
}
