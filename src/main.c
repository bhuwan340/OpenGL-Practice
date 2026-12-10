
#include <stdio.h>
#include <stdlib.h>

#include <epoxy/gl.h>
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
const char* vertexShaderSource =
    "#version 330 core\n"
    "\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;\n"
    "\n"
    "out vec3 ourColor;\n"
    "\n"
    "uniform float time;\n"
    "\n"
    "void main()\n"
    "{\n"
    "    vec3 pos = aPos;\n"
    "\n"
    "    // Rotate around Y axis\n"
    "    float c = cos(time);\n"
    "    float s = sin(time);\n"
    "\n"
    "    pos = vec3(\n"
    "        c * pos.x + s * pos.z,\n"
    "        pos.y,\n"
    "        -s * pos.x + c * pos.z\n"
    "    );\n"
    "\n"
    "    // Rotate around X axis\n"
    "    float cx = cos(time * 0.7);\n"
    "    float sx = sin(time * 0.7);\n"
    "\n"
    "    pos = vec3(\n"
    "        pos.x,\n"
    "        cx * pos.y - sx * pos.z,\n"
    "        sx * pos.y + cx * pos.z\n"
    "    );\n"
    "\n"
    "    // Move cube away from camera\n"
    "    pos.z -= 3.0;\n"
    "\n"
    "    // Perspective projection\n"
    "    gl_Position = vec4(\n"
    "        pos.x * 1.6,\n"
    "        pos.y * 1.6,\n"
    "        -1.002002 * pos.z - 0.2002002,\n"
    "        -pos.z\n"
    "    );\n"
    "\n"
    "    ourColor = aColor;\n"
    "}\n";

// Fragment shader
const char* fragmentShaderSource =
    "#version 330 core\n"
    "\n"
    "in vec3 ourColor;\n"
    "out vec4 FragColor;\n"
    "\n"
    "void main()\n"
    "{\n"
    "    FragColor = vec4(ourColor, 1.0);\n"
    "}\n";

// Compile shader
GLuint createShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetShaderInfoLog(shader, 512, NULL, infoLog);

        printf("Shader compilation failed:\n%s\n", infoLog);

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

// Main function
int main(void)
{
    // Initialize GLFW
    if (!glfwInit())
    {
        printf("GLFW initialization failed!\n");
        return -1;
    }

    // Request OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        800, 600,
        "My First 3D OpenGL Cube",
        NULL, NULL
    );

    if (!window)
    {
        printf("Window creation failed!\n");
        glfwTerminate();
        return -1;
    }

    // Make OpenGL context current
    glfwMakeContextCurrent(window);

    // Enable VSync
    glfwSwapInterval(1);

    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Create and compile shaders
    GLuint vertexShader =
        createShader(GL_VERTEX_SHADER, vertexShaderSource);

    GLuint fragmentShader =
        createShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    if (!vertexShader || !fragmentShader)
    {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Create shader program
    GLuint shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    GLint success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(
            shaderProgram, 512, NULL, infoLog
        );

        printf("Shader linking failed:\n%s\n", infoLog);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    // Delete shaders after linking
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Create VAO and VBO
    GLuint VAO, VBO;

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
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    // Get uniform location once
    GLint timeLocation =
        glGetUniformLocation(shaderProgram, "time");

    // Rendering loop
    while (!glfwWindowShouldClose(window))
    {
        // Get framebuffer size
        int width, height;

        glfwGetFramebufferSize(window, &width, &height);

        glViewport(0, 0, width, height);

        // Clear screen
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        // Use shader program
        glUseProgram(shaderProgram);

        // Get elapsed time
        float time = (float)glfwGetTime();

        glUniform1f(timeLocation, time);

        // Draw cube
        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        // Swap buffers and process events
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
