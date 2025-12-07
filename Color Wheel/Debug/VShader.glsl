
#version 330 core

layout (location = 0) in vec3 position;   // vertex position
layout (location = 1) in vec3 inColor;    // vertex color

out vec3 vColor;                          // send color to fragment shader

uniform float angle;                      // rotation angle (in radians)

void main()
{
    // 2D rotation matrix
    mat2 rot = mat2( cos(angle), -sin(angle),
                     sin(angle),  cos(angle) );

    vec2 rotated = rot * position.xy;

    gl_Position = vec4(rotated, position.z, 1.0);
    vColor = inColor;
}
