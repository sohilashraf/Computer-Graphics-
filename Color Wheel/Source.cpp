#include <iostream>
#include <vector>
#include <cmath>
#include <gl/glew/glew.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>

using namespace std;

GLuint InitShader(const char* vertex_shader_file_name,
    const char* fragment_shader_file_name);

int main()
{
    sf::Window window(sf::VideoMode(600, 600), "Rotating Color Wheel",
        sf::Style::Default, sf::ContextSettings(24));

    window.setFramerateLimit(60);

    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        cout << "GLEW init error\n";
        return -1;
    }

    GLuint shaderProgram = InitShader("VShader.glsl", "FShader.glsl");
    glUseProgram(shaderProgram);

    const int SEGMENTS = 64;      
    const float RADIUS = 0.8f;

    vector<float> vertices;       
    int SizeOFVector = (SEGMENTS + 2) * 6;
    vertices.reserve(SizeOFVector);

    vertices.push_back(0.0f); // x
    vertices.push_back(0.0f); // y
    vertices.push_back(0.0f); // z

    vertices.push_back(0.0f); // r
    vertices.push_back(0.0f); // g
    vertices.push_back(0.0f); // b

    for (int i = 0; i <= SEGMENTS; ++i) 
    {
        float a = (float)i / (float)SEGMENTS * 2.0f * 3.14159265f;

        float x = cos(a) * RADIUS;
        float y = sin(a) * RADIUS;

        float r = max(cos(a), 0.0f);
        float g = max(sin(a), 0.0f);
        float b = 0.0f;

        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(0.0f);

        vertices.push_back(r);
        vertices.push_back(g);
        vertices.push_back(b);
    }

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glClearColor(1.f, 1.f, 1.f, 1.f);

    GLint angleLoc = glGetUniformLocation(shaderProgram, "angle");

    sf::Clock clock; 

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float t = clock.getElapsedTime().asSeconds();
        float angle = t;                 
        glUniform1f(angleLoc, angle);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, SEGMENTS + 2);

        window.display();
    }
    return 0;
}

