#include <iostream>
#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;
using namespace sf;

GLuint InitShader(const char* vFile, const char* fFile);

GLuint ProgramId;
GLuint VAO, VBO;

const int WIDTH = 600;
const int HEIGHT = 600;

int Init()
{
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        cout << "GLEW error\n";
        return 1;
    }

    ProgramId = InitShader("VShader.glsl", "FShader.glsl");
    if (!ProgramId)
    {
        cout << "Shader failed\n";
        return 1;
    }

    glUseProgram(ProgramId);

    // Full screen quad
    float quad[] =
    {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glClearColor(0, 0, 0, 1);
    glDisable(GL_DEPTH_TEST);

    return 0;
}

void Render()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(ProgramId);
    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

int main()
{
    ContextSettings settings;
    settings.depthBits = 24;
    settings.majorVersion = 3;
    settings.minorVersion = 3;

    Window window(VideoMode(WIDTH, HEIGHT),
        "Mandelbrot - Fragment Shader",
        Style::Close,
        settings);

    window.setActive(true);

    if (Init())
        return -1;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

        Render();
        window.display();
    }

    return 0;
}
