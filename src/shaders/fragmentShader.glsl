#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FracColor;

uniform sampler2D texture1;

void main()
{

    FracColor = texture(texture1, texCoord);
}
