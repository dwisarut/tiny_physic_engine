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

    void run_frame(Shader &ourShader) {
        process_input(window);

        glClearColor(0.60f, 0.95f, 0.85f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ourShader.use();
        glClear(GL_COLOR_BUFFER_BIT);
    }
};

int main() {

    Engine engine;

    Circle circle;
    std::vector<glm::vec3> vertices =
        circle.drawCircle(glm::vec3(0, 0, 0), 0.2, 12);

    Shader ourShader("../src/shader.vert", "../src/shader.frag");

    unsigned VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * vertices.size(),
                 &vertices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(engine.window)) {
        engine.run_frame(ourShader);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, vertices.size());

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