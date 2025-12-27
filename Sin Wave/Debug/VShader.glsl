#version 330 core

layout(location = 0) in vec2 position;

uniform float uTime;

void main()
{
    float amplitude = 0.3;
    float frequency = 10.0;

    float y = amplitude * sin(frequency * position.x + uTime);

    gl_Position = vec4(position.x, y, 0.0, 1.0);
}
