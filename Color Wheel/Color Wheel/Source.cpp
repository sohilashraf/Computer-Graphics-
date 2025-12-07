#include <iostream>
#include <vector>
#include <cmath>

#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;

GLuint InitShader(const char* vertex_shader_file_name,
    const char* fragment_shader_file_name);


const int   WIDTH = 600;
const int   HEIGHT = 600;
const int   NUM_SEGMENTS = 60;  

GLuint ProgramId;
GLuint VBO_Wheel;
GLint  ThetaLocation;

struct Vertex
{
    float x, y;
    float r, g, b;
};

void CreateColorWheel()
{
    vector<Vertex> vertices;

    vertices.push_back({ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f });

    for (int i = 0; i <= NUM_SEGMENTS; ++i)
    {
        float angle = 2.0f * 3.1415926f * i / NUM_SEGMENTS;
        float x = cos(angle) * 0.8f;
        float y = sin(angle) * 0.8f;

        float r = (cos(angle) + 1.0f) * 0.5f;   
        float g = (sin(angle) + 1.0f) * 0.5f;   
        float b = 0.0f;

        vertices.push_back({ x, y, r, g, b });
    }

    glGenBuffers(1, &VBO_Wheel);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Wheel);
    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW);

    // layout(location = 0) = position (2 floats)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    // layout(location = 1) = color (3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

int Init()
{
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        cout << "GLEW init error\n";
        return -1;
    }

    cout << "Using GLEW " << glewGetString(GLEW_VERSION) << endl;

    ProgramId = InitShader("VShader.glsl", "FShader.glsl");
    glUseProgram(ProgramId);

    CreateColorWheel();

    ThetaLocation = glGetUniformLocation(ProgramId, "theta");

    glClearColor(1, 1, 1, 1);       
    glEnable(GL_DEPTH_TEST);

    return 0;
}

float theta = 0.0f;

void Update()
{
    theta += 0.01f;
    glUniform1f(ThetaLocation, theta);
}

void Render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_Wheel);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glDrawArrays(GL_TRIANGLE_FAN, 0, NUM_SEGMENTS + 2);
}

int main()
{
    sf::ContextSettings context;
    context.depthBits = 24;
    sf::Window window(sf::VideoMode(WIDTH, HEIGHT),
        "Rotating Color Wheel",
        sf::Style::Close,
        context);

    window.setFramerateLimit(60);

    if (Init() != 0) return -1;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        Update();
        Render();
        window.display();
    }

    return 0;
}
