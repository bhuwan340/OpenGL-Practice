
#include <stdio.h>
#include <math.h>
#include <epoxy/gl.h>
#include <GLFW/glfw3.h>

#define PI 3.14159265f

// Draw a filled circle
void drawCircle(float x, float y, float radius)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++)
    {
        float angle = 2.0f * PI * i / 100.0f;

        glVertex2f(
            x + radius * cosf(angle),
            y + radius * sinf(angle)
        );
    }

    glEnd();
}

// Display function
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    float A[2] = {-0.8f, -0.7f};
    float B[2] = { 0.15f, 0.8f};
    float C[2] = { 0.55f, -0.8f};
    float D[2] = {-0.25f, -0.15f};

    glLineWidth(5.0f);

    // Orange edge: A to B
    glColor3f(1.0f, 0.6f, 0.0f);
    glBegin(GL_LINES);
    glVertex2fv(A);
    glVertex2fv(B);
    glEnd();

    // Yellow edge: B to C
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2fv(B);
    glVertex2fv(C);
    glEnd();

    // Magenta edge: A to C
    glColor3f(1.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2fv(A);
    glVertex2fv(C);
    glEnd();

    // Green inner edge: A to D
    glColor3f(0.2f, 1.0f, 0.4f);
    glBegin(GL_LINES);
    glVertex2fv(A);
    glVertex2fv(D);
    glEnd();

    // Cyan inner edge: B to D
    glColor3f(0.0f, 0.7f, 0.9f);
    glBegin(GL_LINES);
    glVertex2fv(B);
    glVertex2fv(D);
    glEnd();

    // Red inner edge: C to D
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2fv(C);
    glVertex2fv(D);
    glEnd();

    // Green filled triangle
    glColor3f(0.8f, 1.0f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.55f, 0.10f);
    glVertex2f(0.85f, 0.70f);
    glVertex2f(1.15f, 0.05f);
    glEnd();

    // Blue nodes
    glColor3f(0.0f, 0.1f, 1.0f);

    drawCircle(A[0], A[1], 0.04f);
    drawCircle(B[0], B[1], 0.03f);
    drawCircle(C[0], C[1], 0.04f);
    drawCircle(D[0], D[1], 0.025f);

    glFlush();
}

// Handle window resizing
void framebufferSizeCallback(
    GLFWwindow* window,
    int width,
    int height
)
{
    (void)window;
    glViewport(0, 0, width, height);
}

// Initialize OpenGL
void init(void)
{
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-1.2, 1.3, -1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main function
int main(void)
{
    if (!glfwInit())
    {
        printf("GLFW initialization failed!\n");
        return -1;
    }

    // Request OpenGL 2.1 compatibility context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(
        1000, 700,
        "OpenGL Structure",
        NULL, NULL
    );

    if (!window)
    {
        printf("Window creation failed!\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));

    glfwSetFramebufferSizeCallback(
        window,
        framebufferSizeCallback
    );

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    init();

    // Main rendering loop
    while (!glfwWindowShouldClose(window))
    {
        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
