#pragma once

#include <Buffer.h>
#include <string>
#include <utilities/Util.h>

enum class SENG_ShaderType {
  Vertex,
  Fragment,
  Geometry,
};
typedef unsigned int GLenum;

GLenum toGLShaderType(SENG_ShaderType type);

/**
 *
 * @class Shader
 * @brief Represents an shader. Its constructor compiles the source given.
 *
 * Used in ShaderProgram as an argument in the majority of the cases.
 */
class Shader {
  friend class ShaderProgram;

private:
  /** @brief The ID representing the shader in memory. */
  unsigned int m_ID;

public:
  /**
   *
   * @brief Reads the given path, creates and compiles the shader, assigning the
   * m_ID handler to the shader.
   *
   * @param path The path of the file, relative to the root folder.
   * @param type The shader type described as SENG_ShaderType.
   */
  Shader(const std::string &path, SENG_ShaderType type);

  /**
   *
   * @brief Virtual destructor to force implementation (thus for prevent
   * double-free). Automatically and deletes shader.
   *
   */
  virtual ~Shader();

  /**
   *
   * @brief Delete operator overloading for "=" to prevent shallow copy.
   *
   */
  Shader &operator=(const Shader &other) = delete;

  /**
   *
   * @brief Delete copy constructor to prevent shallow copy.
   *
   */
  Shader(const Shader &other) = delete;
};

/**
 *
 * @class ShaderProgram
 *
 * @brief Represents a shader group component, made of a vertex and a fragment
 * shader.
 *
 */
class ShaderProgram {
public:
  /**
   *
   * @brief Creates the shader program an attaches the vertex and fragment
   * shaders to it.
   *
   * @param vertex A vertex shader reference represented by the Shader class.
   * @param fragmment A fragment shader reference represented by the Shader
   * class.
   *
   * @note The parameters are references because the Shader class copy
   * constructor is deleted.
   *
   */
  ShaderProgram(Shader &vertex, Shader &fragment);

  /**
   *
   * @brief Deletes the program automatically.
   *
   */
  virtual ~ShaderProgram();

  /**
   *
   * @brief Binds the current program (use).
   *
   * @note Wrapper to "glUseProgram"
   *
   */
  void bind() const;

  /**
   *
   * @brief Unbinds the current program.
   *
   */
  void unbind() const;

  /**
   *
   * @brief Sends an integer to shader via uniforms.
   *
   * @param name The uniform name in the shader.
   * @param value The value of the uniform.
   *
   */
  void setInt(const std::string &name, int value);

  /**
   *
   * @brief Sends a float to shader via uniforms.
   *
   * @param name The uniform name in the shader.
   * @param value The value of the uniform.
   *
   */
  void setFloat(const std::string &name, float value);

  /**
   * @brief Sends a vector 2 (vec2) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec2<T> of the uniform.
   */
  void setVec2(const std::string &name, const seng::vec2<float> &value);

  /**
   * @brief Sends a vector 2 (vec2) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec2<T> of the uniform.
   */
  void setVec2(const std::string &name, const seng::vec2<int> &value);

  /**
   * @brief Sends a vector 3 (vec3) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec3<T> of the uniform.
   */
  void setVec3(const std::string &name, const seng::vec3<float> &value);

  /**
   * @brief Sends a vector 3 (vec3) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec3<T> of the uniform.
   */
  void setVec3(const std::string &name, const seng::vec3<int> &value);

  /**
   * @brief Sends a vector 4 (vec4) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec4<T> of the uniform.
   */
  void setVec4(const std::string &name, const seng::vec4<float> &value);

  /**
   * @brief Sends a vector 4 (vec4) to shader via uniforms
   *
   * @param name The uniform name in the shader.
   * @param value The value as seng::vec4<T> of the uniform.
   */
  void setVec4(const std::string &name, const seng::vec4<int> &value);

private:
  unsigned int m_ID;
};
