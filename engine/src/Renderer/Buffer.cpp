#include "Buffer.h"
#include <glad/glad.h>
#include <iostream>

void checkGLError(const char *file, int line) {
  GLenum error;

  while ((error = glGetError()) != GL_NO_ERROR) {
    std::cerr << "[OpenGL Error] "
              << "Code: " << error << " | File: " << file << " | Line: " << line
              << std::endl;
  }
}

#define SENG_GL_CHECK() checkGLError(__FILE__, __LINE__)

GLenum toGLBufferType(SENG_BufferType bf) {
  switch (bf) {
  case SENG_BufferType::StaticDraw:
    return GL_STATIC_DRAW;
  case SENG_BufferType::DynamicDraw:
    return GL_DYNAMIC_DRAW;
  case SENG_BufferType::StreamDraw:
    return GL_STREAM_DRAW;
  };

  return 0;
};

GLenum toGLType(SENG_Types type) {
  switch (type) {
  case SENG_Types::Float:
    return GL_FLOAT;
  case SENG_Types::Int:
    return GL_INT;
  }

  return GL_FLOAT;
}

Buffer::~Buffer() = default;

/* vbo */

VBO::VBO() {
  glGenBuffers(1, &m_ID);
  SENG_GL_CHECK();
}

void VBO::bind() {
  glBindBuffer(GL_ARRAY_BUFFER, m_ID);
  SENG_GL_CHECK();
}

void VBO::setData(size_t size, const void *data, SENG_BufferType btype) {
  glBufferData(GL_ARRAY_BUFFER, size, data, toGLBufferType(btype));
  SENG_GL_CHECK();
}

/* raii */
VBO::~VBO() { glDeleteBuffers(1, &m_ID); }

/* ebo */
EBO::EBO() { glGenBuffers(1, &m_ID); }

void EBO::bind() { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID); }

void EBO::setData(size_t size, const void *data, SENG_BufferType btype) {
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, toGLBufferType(btype));
}

EBO::~EBO() { glDeleteBuffers(1, &m_ID); }

/* vao */
VAO::VAO() { glGenVertexArrays(1, &m_ID); }

void VAO::bind() { glBindVertexArray(m_ID); }

void VAO::unbind() { glBindVertexArray(0); }

void VAO::setAttribute(unsigned int index, int attrib_size, SENG_Types type,
                       bool is_normalized, int stride, const void *pointer) {
  glVertexAttribPointer(index, attrib_size, toGLType(type), is_normalized,
                        stride, pointer);
  glEnableVertexAttribArray(index);
}

/* raii */

VAO::~VAO() { glDeleteVertexArrays(1, &m_ID); }
