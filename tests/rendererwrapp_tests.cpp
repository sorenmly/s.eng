#include <Buffer.h>
#include <Renderer.h>
#include <Shader.h>
#include <iostream>
#include <seng.h>

#include <filesystem>
#include <glad/glad.h>
#include <iostream>

int main() {

  seng::window window(640, 360, "triangle test");
  seng::input input(window);

  float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};

  Shader vertex("tests/shaders/vertex.vert", SENG_ShaderType::Vertex);
  Shader fragment("tests/shaders/fragment.frag", SENG_ShaderType::Fragment);

  ShaderProgram shaderprogram(vertex, fragment);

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

    seng::renderer::clear(seng::vec4<float>{.4f, .3f, .2f, 1.0f});

    shaderprogram.bind();
    vao.bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    window.drawUpdate();
  }
}
