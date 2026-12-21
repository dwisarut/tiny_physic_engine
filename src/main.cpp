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
    }
};

int main() {

    Engine engine;

    Circle circle;
    glm::vec3 p0 = glm::vec3(0, 0, 0);
    float r = 10.0;
    std::vector<glm::vec3> vertices = circle.drawCircle(p0, r, 12);

    Gravity g;
    std::vector<Ball> balls(3);
    balls[0].radius = r;
    balls[1].radius = r;
    balls[2].radius = r;

    float init1 = 364 - balls[0].radius;
    float init2 = 384 - balls[1].radius;
    float init3 = 344 - balls[2].radius;

    balls[0].center_pos = glm::vec3(0, init1, 0);
    balls[1].center_pos = glm::vec3(-100, init2, 0);
    balls[2].center_pos = glm::vec3(100, init3, 0);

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

    double t0 = glfwGetTime();
    while (!glfwWindowShouldClose(engine.window)) {
        double t1 = glfwGetTime();
        double delta = t1 - t0;

        for (int i = 0; i < balls.size(); i++) {
            // if (balls[i].kinetic_e > 0) {
            // } else {}
            g.freefall_calculation(balls[i], delta);
            g.check_bound(balls[i], -384.0f);
        }
        engine.run_frame(ourShader);

        // std::cout << ball.center_pos << std::endl;

        // Projection
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 proj = glm::mat4(1.0f);
        // proj = glm::perspective(glm::radians(45.0f), AR_TEST, 0.1f, 100.0f);
        // Perspective is for 3D, 2D can use ortho view just fine
        proj = glm::ortho(-512.0f, 512.0f, -384.0f, 384.0f, 0.1f, 100.0f);
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -1.0f));

        ourShader.setMat4("proj", proj);
        ourShader.setMat4("view", view);

        glBindVertexArray(VAO);
        for (int i = 0; i < balls.size(); i++) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, balls[i].center_pos);
            ourShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLE_FAN, 0, vertices.size());
        }
        t0 = t1;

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