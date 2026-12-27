#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <adder.h>
#include <GLFW/glfw3.h>

int main()
{
    std::cout << "Hey\n";

    std::cout << add(2.3f, 93.5f) << "\n";

    if (!glfwInit())
    {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return EXIT_FAILURE;
    }

    GLFWwindow *window = glfwCreateWindow(300, 300, "Gears", NULL, NULL);

    if (!window)
    {
        fprintf(stderr, "Failed to open GLFW window\n");
        glfwTerminate();
        return EXIT_FAILURE;
    }

    // OpenGL-Kontext aktivieren
    glfwMakeContextCurrent(window);

    // Fenster-Schleife
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}