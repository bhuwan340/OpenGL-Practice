#include <stdio.h>

#include <epoxy/gl.h>
#include <GLFW/glfw3.h>

#define WIDTH 500
#define HEIGHT 500
#define CHANNELS 3

static unsigned char canvas[HEIGHT][WIDTH][CHANNELS];

static const unsigned char backgroundColor[CHANNELS] = {255, 255, 255};
static const unsigned char boundaryColor[CHANNELS] = {0, 0, 0};
static const unsigned char fillColor[CHANNELS] = {30, 144, 255};

static void setPixelColor(int x, int y, const unsigned char color[CHANNELS])
{
    for (int channel = 0; channel < CHANNELS; channel++)
    {
        canvas[y][x][channel] = color[channel];
    }
}

static int colorsMatch(
    const unsigned char pixel[CHANNELS],
    const unsigned char color[CHANNELS]
)
{
    for (int channel = 0; channel < CHANNELS; channel++)
    {
        if (pixel[channel] != color[channel])
        {
            return 0;
        }
    }

    return 1;
}

static void boundaryFill4(
    int x,
    int y,
    const unsigned char fill[CHANNELS],
    const unsigned char boundary[CHANNELS]
)
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return;
    }

    const unsigned char *pixel = canvas[y][x];
    if (!colorsMatch(pixel, boundary) && !colorsMatch(pixel, fill))
    {
        setPixelColor(x, y, fill);

        boundaryFill4(x + 1, y, fill, boundary);
        boundaryFill4(x - 1, y, fill, boundary);
        boundaryFill4(x, y + 1, fill, boundary);
        boundaryFill4(x, y - 1, fill, boundary);
    }
}

static void drawBoundary(void)
{
    const int left = 150;
    const int right = 350;
    const int bottom = 150;
    const int top = 350;

    for (int x = left; x <= right; x++)
    {
        setPixelColor(x, bottom, boundaryColor);
        setPixelColor(x, top, boundaryColor);
    }

    for (int y = bottom; y <= top; y++)
    {
        setPixelColor(left, y, boundaryColor);
        setPixelColor(right, y, boundaryColor);
    }
}

static void display(GLFWwindow *window)
{
    int width;
    int height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glClear(GL_COLOR_BUFFER_BIT);
    glRasterPos2f(-1.0f, -1.0f);
    glPixelZoom((float)width / WIDTH, (float)height / HEIGHT);
    glDrawPixels(
        WIDTH,
        HEIGHT,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        canvas
    );
    glPixelZoom(1.0f, 1.0f);
}

int main(void)
{
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            setPixelColor(x, y, backgroundColor);
        }
    }

    drawBoundary();
    boundaryFill4(250, 250, fillColor, boundaryColor);

    if (!glfwInit())
    {
        fprintf(stderr, "Failed to initialize GLFW.\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow *window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "4-Connected Boundary Fill",
        NULL,
        NULL
    );

    if (window == NULL)
    {
        fprintf(stderr, "Failed to create GLFW window.\n");
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    while (!glfwWindowShouldClose(window))
    {
        display(window);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}