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
    glDrawArrays(GL_TRIANGLES, 0, 3);
    window.drawUpdate();
  }
}
