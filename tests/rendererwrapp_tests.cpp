#include <Buffer.h>
#include <Renderer.h>
#include <Shader.h>
#include <iostream>
#include <seng.h>

#include <filesystem>
#include <glad/glad.h>
#include <iostream>
/* TODO: Implement the missing shader and finish this class/wrapper */
int main() {

  seng::window window(640, 360, "triangle test");
  seng::input input(window);

  /// from learnopengl.com*
  float vertices[] = {
      0.5f,  0.5f,  0.0f, // top right
      0.5f,  -0.5f, 0.0f, // bottom right
      -0.5f, -0.5f, 0.0f, // bottom left
      -0.5f, 0.5f,  0.0f  // top left
  };
  unsigned int indices[] = {
      // note that we start from 0!
      0, 1, 3, // first triangle
      1, 2, 3  // second triangle
  };
  Shader vertex("tests/shaders/vertex.vert", SENG_ShaderType::Vertex);
  Shader fragment("tests/shaders/fragment.frag", SENG_ShaderType::Fragment);

  ShaderProgram shaderprogram(vertex, fragment);

  VBO vbo;
  VAO vao;
  EBO ebo;
  vao.bind();
  vbo.bind();
  vbo.setData(sizeof(vertices), vertices, SENG_BufferType::StaticDraw);
  ebo.bind();
  ebo.setData(sizeof(indices), indices, SENG_BufferType::StaticDraw);
  vao.setAttribute(0, 3, SENG_Types::Float, false, 3 * sizeof(float),
                   (void *)0);
  double count = 0.0;

  vao.unbind();
  while (!window.shouldClose()) {
    window.eventUpdate();
    count += 0.01;
    seng::renderer::clear(seng::vec4<float>{.4f, 0.3f, .2f, 1.0f});

    shaderprogram.bind();
    shaderprogram.setVec3("col",
                          seng::vec3<float>{(float)std::sin(count),
                                            (float)std::sin(count * .5) * 2,
                                            (float)std::sin(count * .1)});
    vao.bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    window.drawUpdate();
  }
}
