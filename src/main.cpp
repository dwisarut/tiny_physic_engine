#include "config.h"

void process_input(GLFWwindow *window);
void framebuffer_size_callback(GLFWwindow *window, int width, int height);

struct Engine {
    GLFWwindow *window;

    const double ASPECT_RATIO = 4.0 / 3.0;
    const unsigned int SCREEN_WIDTH = 1024;
    const unsigned int SCREEN_HEIGHT =
        (unsigned int)(SCREEN_WIDTH / ASPECT_RATIO);

    Engine() {

        if (!glfwInit()) {
            std::cerr << "Failed to initiate!\n";
            glfwTerminate();
            std::exit(EXIT_FAILURE);
        }

        // Force OpenGL 4.6
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Tiny Waterfall",
                                  NULL, NULL);
        if (window == NULL) {
            std::cerr << "Failed to create GLFW window\n";
            glfwTerminate();
            std::exit(EXIT_FAILURE);
        }

        glfwMakeContextCurrent(window);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

        glfwSwapInterval(1); // Vsync

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to initiate GLAD\n";
            glfwTerminate();
            std::exit(EXIT_FAILURE);
        }
    }

    void run_frame() {
        process_input(window);

        glClearColor(0.60f, 0.95f, 0.85f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
};

int main() {

    Engine engine;

    while (!glfwWindowShouldClose(engine.window)) {
        engine.run_frame();

        glfwSwapBuffers(engine.window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void process_input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}