#version 330 core

in vec3 Frag_Color;
out vec4 color;

void main()
{
    color = vec4(Frag_Color, 1.0);
}
