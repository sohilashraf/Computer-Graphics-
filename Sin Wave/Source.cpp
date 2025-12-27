#include <iostream>
#include <vector>
#include <cmath>
#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;
using namespace sf;

GLuint InitShader(const char* vFile, const char* fFile);

const int WIDTH = 600;
const int HEIGHT = 600;

GLuint ProgramId;
GLuint VBO_Lines;

struct Vertex {
    float x, y;
};

vector<Vertex> lineVertices;

int Init()
{
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        cout << "GLEW init error\n";
        return 1;
    }

    ProgramId = InitShader("VShader.glsl", "FShader.glsl");
    glUseProgram(ProgramId);

    // 🔹 Generate straight horizontal line
    const int POINTS = 500;
    for (int i = 0; i < POINTS; i++)
    {
        float x = -1.0f + 2.0f * i / (POINTS - 1);
        lineVertices.push_back({ x, 0.0f });
    }

    glGenBuffers(1, &VBO_Lines);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Lines);
    glBufferData(GL_ARRAY_BUFFER,
        lineVertices.size() * sizeof(Vertex),
        lineVertices.data(),
        GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glClearColor(1.f, 1.f, 1.f, 1.f);
    glDisable(GL_DEPTH_TEST);

    return 0;
}

void Render(float time)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(ProgramId);

    GLint timeLoc = glGetUniformLocation(ProgramId, "uTime");
    glUniform1f(timeLoc, time);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_Lines);
    glDrawArrays(GL_LINE_STRIP, 0, lineVertices.size());
}

int main()
{
    ContextSettings context;
    context.depthBits = 24;

    Window window(VideoMode(WIDTH, HEIGHT),
        "Sin Wave - Vertex Shader",
        Style::Close,
        context);

    window.setFramerateLimit(60);
    window.setActive(true);

    if (Init()) return 1;

    Clock clock;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        float time = clock.getElapsedTime().asSeconds();
        Render(time);
        window.display();
    }

    return 0;
}
