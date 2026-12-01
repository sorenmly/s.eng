
#include <Shader.h>

#include <fstream>
#include <sstream>

#include <Logging.h>
#include <glad/glad.h>

GLenum toGLShaderType(SENG_ShaderType type) {
  switch (type) {
  case SENG_ShaderType::Vertex:
    return GL_VERTEX_SHADER;

  case SENG_ShaderType::Fragment:
    return GL_FRAGMENT_SHADER;

  case SENG_ShaderType::Geometry:
    return GL_GEOMETRY_SHADER;

    return 0;
  };
}
Shader::Shader(const std::string &path, SENG_ShaderType type) {
  std::ifstream file(path);

  if (!file.is_open()) {
    seng::log::error("Couldn't open shader file: " + path);
    return;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  const std::string source = buffer.str();
  const char *csource = source.c_str();

  const GLenum shaderType = toGLShaderType(type);

  if (shaderType == 0) {
    seng::log::error("Invalid shader type.");
    return;
  }

  m_ID = glCreateShader(shaderType);

  glShaderSource(m_ID, 1, &csource, nullptr);
  glCompileShader(m_ID);

  GLint success = GL_FALSE;
  glGetShaderiv(m_ID, GL_COMPILE_STATUS, &success);

  if (!success) {
    GLint length = 0;
    glGetShaderiv(m_ID, GL_INFO_LOG_LENGTH, &length);

    std::string infoLog(length > 0 ? length : 1, '\0');

    glGetShaderInfoLog(m_ID, length, nullptr, infoLog.data());

    seng::log::error("Shader compilation failed (" + path + "):\n" + infoLog);

    glDeleteShader(m_ID);
    m_ID = 0;
  }
}

Shader::~Shader() {
  if (m_ID != 0)
    glDeleteShader(m_ID);
}

ShaderProgram::ShaderProgram(Shader &vert, Shader &frag) {
  m_ID = glCreateProgram();
  glAttachShader(m_ID, vert.m_ID);
  glAttachShader(m_ID, frag.m_ID);
  glLinkProgram(m_ID);
}
void ShaderProgram::bind() const { glUseProgram(m_ID); }

ShaderProgram::~ShaderProgram() { glDeleteProgram(m_ID); }
