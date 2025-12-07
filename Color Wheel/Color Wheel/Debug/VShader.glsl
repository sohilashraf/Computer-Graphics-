#version 330 core

layout (location = 0) in vec2 vertex_position;
layout (location = 1) in vec3 vertex_color;

uniform float theta;

out vec3 Frag_Color;

void main()
{
    mat2 rot = mat2(
        cos(theta), -sin(theta),
        sin(theta),  cos(theta)
    );

    vec2 pos = rot * vertex_position;
    gl_Position = vec4(pos, 0.0, 1.0);

    Frag_Color = vertex_color;
}
