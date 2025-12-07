#include <iostream>
#include <vector>
#include <cmath>

#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;
using namespace sf;

GLuint InitShader(const char* vFile, const char* fFile);

// ---------- Globals ----------
const int WIDTH = 600;
const int HEIGHT = 600;

GLuint ProgramId;
GLuint VBO_Sierpinski;
int VertexCount = 0;

struct Vertex {
    float x, y;
};

vector<Vertex> vertices;

// ---------- Add triangle outline ----------
void AddTriangleLines(float x1, float y1,
    float x2, float y2,
    float x3, float y3)
{
    vertices.push_back({ x1, y1 }); vertices.push_back({ x2, y2 });
    vertices.push_back({ x2, y2 }); vertices.push_back({ x3, y3 });
    vertices.push_back({ x3, y3 }); vertices.push_back({ x1, y1 });
}

void Sierpinski(float x1, float y1,
    float x2, float y2,
    float x3, float y3,
    int depth)
{
    if (depth == 0)
    {
        AddTriangleLines(x1, y1, x2, y2, x3, y3);
        return;
    }

    // Midpoints
    float m12x = (x1 + x2) * 0.5f;
    float m12y = (y1 + y2) * 0.5f;

    float m23x = (x2 + x3) * 0.5f;
    float m23y = (y2 + y3) * 0.5f;

    float m31x = (x3 + x1) * 0.5f;
    float m31y = (y3 + y1) * 0.5f;

    // 3 corner triangles
    Sierpinski(x1, y1, m12x, m12y, m31x, m31y, depth - 1);
    Sierpinski(m12x, m12y, x2, y2, m23x, m23y, depth - 1);
    Sierpinski(m31x, m31y, m23x, m23y, x3, y3, depth - 1);
}

void CreateSierpinskiVBO()
{
    vertices.clear();

    float ax = 0.0f, ay = 0.9f;
    float bx = -0.9f, by = -0.9f;
    float cx = 0.9f, cy = -0.9f;

    int depth = 6;   

    Sierpinski(ax, ay, bx, by, cx, cy, depth);

    VertexCount = vertices.size();

    glGenBuffers(1, &VBO_Sierpinski);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Sierpinski);

    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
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
    glUseProgram(ProgramId);

    CreateSierpinskiVBO();

    glClearColor(1, 1, 1, 1);  
    glDisable(GL_DEPTH_TEST);

    return 0;
}

void Render()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_Sierpinski);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glDrawArrays(GL_LINES, 0, VertexCount);
}

int main()
{
    ContextSettings context;
    context.depthBits = 24;

    Window window(VideoMode(WIDTH, HEIGHT),
        "Sierpinski Triangle",
        Style::Close,
        context);

    window.setFramerateLimit(60);

    if (Init()) return 1;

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
