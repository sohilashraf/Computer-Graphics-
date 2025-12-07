#include <iostream>
#include <vector>
#include <cmath>
#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;
using namespace sf;

GLuint InitShader(const char* vFile, const char* fFile);

// ----------- Globals -----------
const int WIDTH = 600;
const int HEIGHT = 600;

GLuint ProgramId;
GLuint VBO_Lines;

struct Vertex {
    float x, y;
};

vector<vector<Vertex>> strokes;
vector<Vertex> currentStroke;

bool isDrawing = false;

Vertex ScreenToNDC(int px, int py)
{
    
    float x = (2.0f * px / WIDTH) - 1.0f;
    float y = 1.0f - (2.0f * py / HEIGHT);

    return { x, y };
}



int Init()
{
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        cout << "GLEW init error\n";
        return 1;
    }

    cout << "Using GLEW " << glewGetString(GLEW_VERSION) << endl;

    ProgramId = InitShader("VShader.glsl", "FShader.glsl");
    if (!ProgramId)
    {
        cout << "Shader program failed!\n";
        return 1;
    }
    glUseProgram(ProgramId);

    glGenBuffers(1, &VBO_Lines);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Lines);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glClearColor(1.f, 1.f, 1.f, 1.f); 
    glDisable(GL_DEPTH_TEST);

    return 0;
}

void Render()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_Lines);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glLineWidth(2.0f);

    // 1) Draw all finished strokes
    for (const auto& stroke : strokes)
    {
        if (stroke.empty()) continue;

        glBufferData(GL_ARRAY_BUFFER,
            stroke.size() * sizeof(Vertex),
            stroke.data(),
            GL_DYNAMIC_DRAW);

        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(stroke.size()));
    }

    if (!currentStroke.empty())
    {
        glBufferData(GL_ARRAY_BUFFER,
            currentStroke.size() * sizeof(Vertex),
            currentStroke.data(),
            GL_DYNAMIC_DRAW);

        glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(currentStroke.size()));
    }
}


int main()
{
    ContextSettings context;
    context.depthBits = 24;

    Window window(VideoMode(WIDTH, HEIGHT),
        "Free-hand line drawing",
        Style::Close,
        context);

    window.setFramerateLimit(60);
    window.setActive(true); 

    if (Init()) return 1;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            switch (event.type)
            {
            case Event::Closed:
                window.close();
                break;

            case Event::MouseButtonPressed:
                if (event.mouseButton.button == Mouse::Left)
                {
                    isDrawing = true;
                    currentStroke.clear(); 
                    Vertex v = ScreenToNDC(event.mouseButton.x, event.mouseButton.y);
                    currentStroke.push_back(v);
                }
                break;

            case Event::MouseButtonReleased:
                if (event.mouseButton.button == Mouse::Left)
                {
                    isDrawing = false;
                    if (!currentStroke.empty())
                    {
                        strokes.push_back(currentStroke);
                    }
                }
                break;

            case Event::MouseMoved:
                if (isDrawing)
                {
                    Vertex v = ScreenToNDC(event.mouseMove.x, event.mouseMove.y);
                    currentStroke.push_back(v);
                }
                break;

            default:
                break;
            }
        }
        Render();
        window.display();
    }

    return 0;
}
