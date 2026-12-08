/**
 * @file Buffer.hpp
 * @brief Defines the abstract buffer interface, Vertex Buffer Object (VBO) and
 * the Vertex Array Object (VAO).
 *
 * This file provides the base abstraction for GPU buffer management,
 * allowing different buffer types to be handled through a common interface.
 *
 * @author sorenmly
 * @date 29.11.26 (dd/mm/yy)
 */

#pragma once

#include <rendering/Renderer.h>

/**
 * @enum SENG_BufferType
 * @brief Specifies the intended usage pattern of a GPU buffer.
 *
 * These values determine how the graphics driver should handle
 * buffer data in terms of expected modification frequency and usage.
 */
enum class SENG_BufferType {
  /** @brief Data is modified frequently and used for drawing operations. */
  StreamDraw,

  /** @brief Data is specified once and used repeatedly for drawing. */
  StaticDraw,

  /** @brief Data is modified occasionally and used for drawing operations. */
  DynamicDraw
};

typedef unsigned int GLenum;

/**
 * @brief Converts an engine buffer type into its corresponding OpenGL value.
 *
 * Maps an SENG_BufferType value to the appropriate OpenGL buffer usage
 * hint, allowing the engine to abstract away API-specific constants.
 *
 * @param bf The engine buffer usage type to convert.
 *
 * @return The corresponding OpenGL GLenum value.
 */
GLenum toGLBufferType(SENG_BufferType bf);

/**
 * @class Buffer
 * @brief Abstract base class for GPU buffer objects.
 *
 * Provides a common interface for managing GPU buffers.
 * Derived classes are responsible for implementing the actual
 * buffer binding and data upload operations.
 *
 * This class is intended to be used as a polymorphic interface
 * for different types of graphics buffers.
 *
 * @note Copy construction and copy assignment are disabled to prevent
 *       accidental duplication of GPU resource ownership.
 */
class Buffer {
public:
  /**
   * @brief Constructs an empty buffer object.
   *
   * The actual GPU resource initialization is left to derived classes.
   */
  Buffer() = default;

  /**
   * @brief Binds this buffer to the appropriate graphics API target.
   *
   * Must be implemented by derived classes.
   */
  virtual void bind() = 0;

  /**
   * @brief Uploads data to the GPU buffer.
   *
   * Transfers the provided data to the buffer using the specified
   * usage pattern.
   *
   * @param size Size of the data in bytes.
   * @param data Pointer to the source data.
   * @param btype Intended buffer usage pattern.
   *
   * @note The interpretation of the data and the underlying GPU
   *       operations depend on the concrete buffer implementation.
   */
  virtual void setData(size_t size, const void *data,
                       SENG_BufferType btype) = 0;

  /**
   * @brief Deleted copy constructor.
   *
   * Prevents copying of buffer objects and potential duplication
   * of GPU resource ownership.
   *
   * @param other Buffer instance to copy.
   */
  Buffer(const Buffer &other) = delete;

  /**
   * @brief Deleted copy assignment operator.
   *
   * Prevents assigning one buffer instance to another.
   *
   * @param other Buffer instance to assign.
   * @return Not applicable.
   */
  Buffer &operator=(const Buffer &other) = delete;

  /**
   * @brief Virtual destructor.
   *
   * Ensures proper destruction of derived buffer objects
   * when deleted through a base class pointer.
   */
  virtual ~Buffer() = 0;

protected:
  /** @brief OpenGL identifier associated with this buffer object. */
  unsigned int m_ID;
};

/**
 * @class VBO
 * @brief Represents an OpenGL Vertex Buffer Object.
 *
 * A VBO is a GPU buffer used to store vertex-related data,
 * such as positions, normals, texture coordinates, and colors.
 *
 * This class implements the Buffer interface and provides
 * operations for binding the vertex buffer and uploading data.
 *
 * @note VBO instances are non-copyable to avoid multiple objects
 *       attempting to manage the same GPU resource.
 */
class VBO : public Buffer {
public:
  /**
   * @brief Constructs a VBO instance.
   *
   * GPU resource initialization is handled by the implementation.
   *
   * @note Wrapper to "glGenBuffers()"
   */
  VBO();

  /**
   * @brief Binds this VBO as the active vertex buffer.
   *
   * Makes this buffer available for subsequent vertex buffer
   * operations within the current OpenGL context.
   *
   * @note Wrapper to "glBindBuffers()"
   */
  virtual void bind();

  /**
   * @brief Uploads vertex data to the GPU.
   *
   * Transfers the specified data to the VBO using the requested
   * buffer usage pattern.
   *
   * @param size Size of the vertex data in bytes.
   * @param data Pointer to the source vertex data.
   * @param btype Intended buffer usage pattern.
   *
   * @note The buffer usage pattern influences how the graphics
   *       driver may optimize memory allocation and data access. Although it's
   * not a obligation measure under the hood.
   *
   * @note Wrapper to "glBufferData()"
   */
  virtual void setData(size_t size, const void *data, SENG_BufferType btype);

  /**
   * @brief Deleted copy constructor.
   *
   * Prevents copying of VBO instances.
   *
   * @param other VBO instance to copy.
   */
  VBO(const VBO &other) = delete;

  /**
   * @brief Deletes the VBO.
   *
   * Ensures proper cleanup when destroying VBO instances
   * through a base Buffer pointer.
   */
  ~VBO();
};

/* EBO -----------------------------------*()*/ //<< idk tf is this pattern
                                                // fajskfdjkl
class EBO : public Buffer {
public:
  EBO();

  virtual void bind();

  virtual void setData(size_t size, const void *data, SENG_BufferType btype);

  ~EBO();
};

/* VAO -----------------------------------*()*/

/**
 * @enum SENG_Types
 *
 * @brief Wrapper for types in OpenGL (GLenum in GL_FLOAT, GL_INT...)
 *
 */
enum class SENG_Types { Float, Int };

/**
 *
 * @brief Converts SENG_Types values into GLenum for OpenGL functions.
 *
 * @param type The SENG_Types that will be converted and returned.
 *
 */
GLenum toGLType(SENG_Types type);

/**
 *
 * @class VAO
 *
 * @brief Wrapper for the Vertex Array Object in OpenGL.
 *
 * Has functions, like bind() and setAttribute() to help handling OpenGL's VAO's
 * with RAII.
 *
 *
 * @note As mentioned above "[...] with RAII", you can't copy this class nor
 * assign one to another to prevent shallow copy and a possible double-free.
 */
class VAO {
protected:
  /** @brief Id for OpenGL to referencee the VAO. */
  unsigned int m_ID;

public:
  /**
   *
   * @brief Generates the VAO as a resource in GPU and stores its Id in the "id"
   * variable from the class.
   *
   * @note Wrapper to "glGenVertexArrays()"
   */
  VAO();

  /**
   *
   * @brief Binds the current Vertex Array Object.
   *
   * @note Wrapper to "glBindVertexArray()"
   */
  void bind();

  /**
   *
   * @brief Sends to the current Vertex Shader in the program an array of
   * elements you define. The way the stride and how the data is organized in
   the code is defined in this function too!
   *
   * @param index The index (location) of the attribute in vertex shader.
   * @param attrib_size The size of the attribute, in dimensions (like vectors).
   Can be from 1 to 4 (representing each vec dimension)
   *
   * @param type The value type described as SENG_Types.
   * @param is_normalized If the data is mathematicaly normalized.
   * @param stride The size of the stride (size of one vertex attribute so
   OpenGL can jump to the other correctly).
   * @param pointer Specifies the offset of the first component.
   *
   * @note Custom Wrapper to "glVertexAttribPointer()", including
   "glEnableVertexAttribArray()"
   */
  void setAttribute(unsigned int index, int attrib_size, SENG_Types type,
                    bool is_normalized, int stride, const void *pointer);

  /**
   *
   * @brief Unbinds the current VAO.
   *
   * @note Wrapper to "glBindVertexArray(0)"
   *
   */
  void unbind();

  /**
   *
   * @brief Deletes the VAO.
   *
   *
   */
  ~VAO();

  /**
   *
   * @brief Copy constructor deleted to garantee RAII and prevent possible
   * double-free.
   *
   */
  VAO(const VAO &other) = delete;

  /**
   *
   * @brief Operator "=" deleted to garantee RAII and prevent possible
   * double-free.
   *
   */
  VAO &operator=(const VAO &other) = delete;
};
