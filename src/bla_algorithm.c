
#include <stdio.h>
#include <stdlib.h>
#include <epoxy/gl.h>
#include <GLFW/glfw3.h>

// Line endpoints
int px0,py0,px1,py1;

// Draw a single pixel
void drawPixel(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Bresenham's Line Algorithm
void BLA_Line(int px0, int py0, int px1, int py1)
{
    int dx = px1 - px0;
    int dy = py1 - py0;

    // Initial decision parameter
    int p = 2 * dy - dx;

    int x = px0;
    int y = py0;

    while (x<=px1)
    {
        drawPixel(x,y);
        x++;
        if(p<0)
        {
            p=p+2*dy;
        }
        else
        {
            y++;
            p=p+2*dy-2*dx;
        }
    }
}

// Display function
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(2.0f);

    BLA_Line(px0, py0, px1, py1);

    glFlush();
}

// Initialize OpenGL
void init(void)
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(0, 500, 0, 500, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main function
int main(void)
{
    printf("=== Bresenham's Line Drawing Algorithm ===\n");
    printf("Enter px0 py0 px1 py1: ");
    if (scanf("%d %d %d %d", &px0, &py0, &px1, &py1) != 4)
    {
        printf("Invalid input!\n");
        return 1;
    }

    // Initialize GLFW
    if (!glfwInit())
    {
        printf("Failed to initialize GLFW!\n");
        return -1;
    }

    // Request OpenGL 2.1 compatibility context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        500, 500,
        "Bresenham's Line Drawing Algorithm",
        NULL,
        NULL
    );

    if (!window)
    {
        printf("Failed to create window!\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));

    // Initialize OpenGL settings
    init();

    // Main rendering loop
    while (!glfwWindowShouldClose(window))
    {
        display();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
