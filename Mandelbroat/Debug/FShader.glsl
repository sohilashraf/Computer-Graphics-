#version 330 core

in vec2 fragPos;
out vec4 color;

void main()
{
    // Convert screen coords to complex plane
    vec2 c = vec2(
        fragPos.x * 1.5 - 0.5,
        fragPos.y * 1.5
    );

    vec2 z = vec2(0.0);
    int i;
    const int MAX_ITER = 100;

    for (i = 0; i < MAX_ITER; i++)
    {
        float x = z.x * z.x - z.y * z.y + c.x;
        float y = 2.0 * z.x * z.y + c.y;

        if (x * x + y * y > 4.0)
            break;

        z = vec2(x, y);
    }

    float t = float(i) / float(MAX_ITER);
    color = vec4(vec3(t), 1.0);
}
