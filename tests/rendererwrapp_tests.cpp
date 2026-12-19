#include <Buffer.h>
#include <Shader.h>
#include <Texture.h>
#include <rendering/Renderer.h>
#include <seng.h>

#include "../vendor/glad/include/glad/gl.h"

int main() {

  seng::window window(640, 360, "triangle test");
  seng::input input(window);

  /// from learnopengl.com*

  float vertices[] = {
      // positions          // colors           // texture coords
      0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
      0.5f,  -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
      -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
      -0.5f, 0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f  // top left
  };
  unsigned int indices[] = {0, 1, 2, 0, 2, 3};

  Shader vertex("../../tests/shaders/vertex.vert", SENG_ShaderType::Vertex);
  Shader fragment("../../tests/shaders/fragment.frag",
                  SENG_ShaderType::Fragment);

  ShaderProgram shaderprogram(vertex, fragment);

  VBO vbo;
  VAO vao;
  EBO ebo;
  Texture tex("../../tests/images.jpg",
              TextureSettings{
                  SENG_TextureWrapping::MirroredRepeat,
                  SENG_TextureFiltering::Linear, SENG_TextureFiltering::Nearest,
                  SENG_TextureType::TwoD, SENG_TextureColFormat::RGB});

  Texture tex2("../../tests/images2.png",
               TextureSettings{SENG_TextureWrapping::MirroredRepeat,
                               SENG_TextureFiltering::Linear,
                               SENG_TextureFiltering::Nearest,
                               SENG_TextureType::TwoD,
                               SENG_TextureColFormat::RGB});

  vao.bind();
  vbo.bind();
  vbo.setData(sizeof(vertices), vertices, SENG_BufferType::StaticDraw);
  vao.setAttribute(0, 3, SENG_Types::Float, false, 8 * sizeof(float),
                   (void *)0);
  vao.setAttribute(1, 3, SENG_Types::Float, false, sizeof(float) * 8,
                   (void *)(sizeof(float) * 3));
  vao.setAttribute(2, 2, SENG_Types::Float, false, sizeof(float) * 8,
                   (void *)(sizeof(float) * 6));

  glActiveTexture(GL_TEXTURE0);
  tex.bind();

  glActiveTexture(GL_TEXTURE1);
  tex2.bind();

  ebo.bind();
  ebo.setData(sizeof(indices), indices, SENG_BufferType::StaticDraw);

  double count = 0.0;

  vao.unbind();
  tex.unbind();

  while (!window.shouldClose()) {
    window.eventUpdate();
    seng::renderer::clear(seng::vec4<float>{.4f, 0.3f, .2f, 1.0f});

    shaderprogram.bind();

    vao.bind();
    shaderprogram.setInt("tex1", 0);
    tex.bind();
    shaderprogram.setInt("tex2", 1);
    tex2.bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    window.drawUpdate();
  }
}
