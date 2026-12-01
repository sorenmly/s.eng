#include "Renderer.h"
#include <Buffer.h>
#include <iostream>
#include <seng.h>

#include <glad/glad.h>

int main() {
  seng::window window(640, 360, "triangle test");
  seng::input input(window);

  float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};

  const char *vertexShaderSource =
      "#version 330 core\n"
      "layout (location = 0) in vec3 aPos;\n"
      "void main()\n"
      "{\n"
      "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
      "}\0";
  const char *fragmentShaderSource =
      "#version 330 core\n"
      "out vec4 FragColor;\n"
      "void main()\n"
      "{\n"
      "   FragColor = vec4(0.0f, 0.369f, 0.67f, 1.0f);\n"
      "}\0";
  unsigned int vertexShader;
  vertexShader = glCreateShader(GL_VERTEX_SHADER);

  glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertexShader);

  unsigned int fragmentShader;
  fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  unsigned int shaderProgram;
  shaderProgram = glCreateProgram();

  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);

  VBO vbo;
  VAO vao;
  vao.bind();
  vbo.bind();
  vbo.setData(sizeof(vertices), vertices, SENG_BufferType::StaticDraw);

  vao.setAttribute(0, 3, SENG_Types::Float, false, 3 * sizeof(float),
                   (void *)0);

  vao.unbind();
  while (!window.shouldClose()) {
    window.eventUpdate();

    std::cout << input.input_key_pressed(seng::input::InputKey::INPUT_KEY_ENTER)
              << std::endl;

    seng::renderer::clear(seng::vec4<float>{.4f, .3f, .2f, 1.0f});
    glUseProgram(shaderProgram);
    vao.bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    window.drawUpdate();
  }
}
