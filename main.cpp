#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "Math.h"
#include "Camera.h"

// ─── Wuerfel-Geometrie ───────────────────────────────────────────────────────
//
//   7─────6
//  /|    /|
// 3─────2 |       Y
// | 4───|─5       │  Z
// |/    |/        │ /
// 0─────1         └──── X
//
// Jeder Vertex: Position (x,y,z) + Farbe (r,g,b)

float vertices[] = {
//   x      y      z       r     g     b
    -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,  // 0  vorne unten links   rot
     0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,  // 1  vorne unten rechts  gruen
     0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,  // 2  vorne oben rechts   blau
    -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,  // 3  vorne oben links    gelb
    -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 1.0f,  // 4  hinten unten links  magenta
     0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,  // 5  hinten unten rechts cyan
     0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 1.0f,  // 6  hinten oben rechts  weiss
    -0.5f,  0.5f, -0.5f,   0.5f, 0.5f, 0.5f,  // 7  hinten oben links   grau
};

// 6 Seiten, je 2 Dreiecke = 36 Indices
unsigned int indices[] = {
    0, 1, 2,  2, 3, 0,  // vorne
    5, 4, 7,  7, 6, 5,  // hinten
    4, 0, 3,  3, 7, 4,  // links
    1, 5, 6,  6, 2, 1,  // rechts
    4, 5, 1,  1, 0, 4,  // unten
    3, 2, 6,  6, 7, 3,  // oben
};

// ─── Hauptprogramm ───────────────────────────────────────────────────────────

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Wuerfel", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);  // Tiefen-Test: naehere Flaechen verdecken weiter entfernte

    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");

    // ── VAO / VBO / EBO ──────────────────────────────────────────────────────
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Slot 0: Position (3 floats, Abstand = 6 floats, Offset = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Slot 1: Farbe (3 floats, Abstand = 6 floats, Offset = 3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    Camera camera({ 0.0f, 1.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });

    // ── Render-Loop ──────────────────────────────────────────────────────────
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float time = (float)glfwGetTime();

        // Model: dreht den Wuerfel (zuerst Y-Rotation, dann konstante X-Neigung)
        Mat4 model = multiply(rotateX(0.4f), rotateY(time));

        Mat4 view = camera.getView();

        // Projection: 45-Grad-Blickwinkel, Seitenverhaeltnis 800/600
        Mat4 proj = perspective(0.785f, 800.0f / 600.0f, 0.1f, 100.0f);

        shader.use();
        shader.setMat4("model",      model.m);
        shader.setMat4("view",       view.m);
        shader.setMat4("projection", proj.m);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glfwTerminate();
    return 0;
}
