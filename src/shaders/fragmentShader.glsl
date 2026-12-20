#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FracColor;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
    if(texCoord.x > 0.5f)
        FracColor = texture(texture2, texCoord);
    else
        FracColor = texture(texture1, texCoord);
}
