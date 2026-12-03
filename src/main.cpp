
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// Cube vertices: position (x,y,z) and color (r,g,b)
float vertices[] = {
    // Front face - Red
    -0.5f,-0.5f, 0.5f, 1,0,0,
     0.5f,-0.5f, 0.5f, 1,0,0,
     0.5f, 0.5f, 0.5f, 1,0,0,
     0.5f, 0.5f, 0.5f, 1,0,0,
    -0.5f, 0.5f, 0.5f, 1,0,0,
    -0.5f,-0.5f, 0.5f, 1,0,0,

    // Back face - Green
    -0.5f,-0.5f,-0.5f, 0,1,0,
    -0.5f, 0.5f,-0.5f, 0,1,0,
     0.5f, 0.5f,-0.5f, 0,1,0,
     0.5f, 0.5f,-0.5f, 0,1,0,
     0.5f,-0.5f,-0.5f, 0,1,0,
    -0.5f,-0.5f,-0.5f, 0,1,0,

    // Left face - Blue
    -0.5f, 0.5f, 0.5f, 0,0,1,
    -0.5f, 0.5f,-0.5f, 0,0,1,
    -0.5f,-0.5f,-0.5f, 0,0,1,
    -0.5f,-0.5f,-0.5f, 0,0,1,
    -0.5f,-0.5f, 0.5f, 0,0,1,
    -0.5f, 0.5f, 0.5f, 0,0,1,

    // Right face - Yellow
     0.5f, 0.5f, 0.5f, 1,1,0,
     0.5f,-0.5f,-0.5f, 1,1,0,
     0.5f, 0.5f,-0.5f, 1,1,0,
     0.5f,-0.5f,-0.5f, 1,1,0,
     0.5f, 0.5f, 0.5f, 1,1,0,
     0.5f,-0.5f, 0.5f, 1,1,0,

    // Top face - Cyan
    -0.5f, 0.5f,-0.5f, 0,1,1,
    -0.5f, 0.5f, 0.5f, 0,1,1,
     0.5f, 0.5f, 0.5f, 0,1,1,
     0.5f, 0.5f, 0.5f, 0,1,1,
     0.5f, 0.5f,-0.5f, 0,1,1,
    -0.5f, 0.5f,-0.5f, 0,1,1,

    // Bottom face - Magenta
    -0.5f,-0.5f,-0.5f, 1,0,1,
     0.5f,-0.5f, 0.5f, 1,0,1,
    -0.5f,-0.5f, 0.5f, 1,0,1,
     0.5f,-0.5f, 0.5f, 1,0,1,
    -0.5f,-0.5f,-0.5f, 1,0,1,
     0.5f,-0.5f,-0.5f, 1,0,1
};

// Vertex shader
const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 ourColor;

uniform float time;

void main()
{
    vec3 pos = aPos;

    // Rotate around Y axis
    float c = cos(time);
    float s = sin(time);

    pos = vec3(
        c * pos.x + s * pos.z,
        pos.y,
        -s * pos.x + c * pos.z
    );

    // Rotate around X axis
    float cx = cos(time * 0.7);
    float sx = sin(time * 0.7);

    pos = vec3(
        pos.x,
        cx * pos.y - sx * pos.z,
        sx * pos.y + cx * pos.z
    );

    // Move cube away from camera
    pos.z -= 3.0;

    // Perspective projection
    gl_Position = vec4(
        pos.x * 1.6,
        pos.y * 1.6,
        -1.002002 * pos.z - 0.2002002,
        -pos.z
    );

    ourColor = aColor;
}
)";

// Fragment shader
const char* fragmentShaderSource = R"(
#version 330 core

in vec3 ourColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(ourColor, 1.0);
}
)";

// Compile shader
unsigned int createShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "Shader compilation failed:\n"
                  << infoLog << std::endl;
    }

    return shader;
}

int main()
{
    if (!glfwInit())
    {
        std::cout << "GLFW initialization failed!" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        800, 600, "My First 3D OpenGL Cube", NULL, NULL
    );

    if (!window)
    {
        std::cout << "Window creation failed!" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "GLAD initialization failed!" << std::endl;
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL Version: "
              << glGetString(GL_VERSION) << std::endl;

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Create and compile shaders
    unsigned int vertexShader =
        createShader(GL_VERTEX_SHADER, vertexShaderSource);

    unsigned int fragmentShader =
        createShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    // Create shader program
    unsigned int shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    int success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "Shader linking failed:\n"
                  << infoLog << std::endl;
        return -1;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Create VAO and VBO
    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    // Position attribute
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0
    );

    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    // Rendering loop
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        glUseProgram(shaderProgram);

        float time = (float)glfwGetTime();

        glUniform1f(
            glGetUniformLocation(shaderProgram, "time"),
            time
        );

        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
