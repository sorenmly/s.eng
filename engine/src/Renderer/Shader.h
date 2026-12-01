#pragma once

#include <Buffer.h>
#include <Util.h>
#include <string>

enum class SENG_ShaderType {
  Vertex,
  Fragment,
  Geometry,
};
typedef unsigned int GLenum;

GLenum toGLShaderType(SENG_ShaderType type);

class Shader {
  friend class ShaderProgram;

private:
  unsigned int m_ID;

public:
  Shader(const std::string &path, SENG_ShaderType type);
  virtual ~Shader();

  Shader &operator=(const Shader &other) = delete;
  Shader(const Shader &other) = delete;
};

class ShaderProgram {
public:
  ShaderProgram(Shader &vertex, Shader &fragment);

  ~ShaderProgram();

  void bind() const;
  void unbind() const;

  void setInt(const std::string &name, int value);
  void setFloat(const std::string &name, float value);
  void setVec3(const std::string &name, const seng::vec3<float> &value);

private:
  unsigned int m_ID;
};
