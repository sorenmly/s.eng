#include "Texture.h"
#include <glad/gl.h>
#include <utilities/Logging.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

GLenum toGLTextureType(SENG_TextureType type) {
  switch (type) {
  case SENG_TextureType::OneD:
    return GL_TEXTURE_1D;
  case SENG_TextureType::TwoD:
    return GL_TEXTURE_2D;
  case SENG_TextureType::ThreeD:
    return GL_TEXTURE_3D;
  }
}

int toGLTextureSettingsWrapping(SENG_TextureWrapping type) {
  switch (type) {
  case SENG_TextureWrapping::Repeat:
    return GL_REPEAT;

  case SENG_TextureWrapping::MirroredRepeat:
    return GL_MIRRORED_REPEAT;

  case SENG_TextureWrapping::ClampToEdge:
    return GL_CLAMP_TO_EDGE;

  case SENG_TextureWrapping::ClampToBorder:
    return GL_CLAMP_TO_BORDER;
  }
}

int toGLTextureSettingsFiltering(SENG_TextureFiltering type) {
  switch (type) {
  case SENG_TextureFiltering::Linear:
    return GL_LINEAR;

  case SENG_TextureFiltering::Nearest:
    return GL_NEAREST;

  case SENG_TextureFiltering::MipmapLinear:
    return GL_LINEAR_MIPMAP_LINEAR;

  case SENG_TextureFiltering::MipmapNearest:
    return GL_NEAREST_MIPMAP_NEAREST;
  }
}

GLenum toGLTextureColFormat(SENG_TextureColFormat type) {
  switch (type) {
  case SENG_TextureColFormat::RGB:
    return GL_RGB;
  case SENG_TextureColFormat::RGBA:
    return GL_RGBA;
  }
}

Texture::Texture(const char *path, TextureSettings settings) {
  m_Settings = settings;
  this->m_Data = stbi_load(path, &m_Width, &m_Height, &m_Channels, 0);
  glGenTextures(1, &m_ID);

  if (!m_Data) {
    seng::log::error("Failed to load texture!");
  }
}

void Texture::bind() { glBindTexture(toGLTextureType(m_Settings.type), m_ID); }

void Texture::make() {
  switch (m_Settings.type) {
  case SENG_TextureType::OneD:
    glTexImage1D(GL_TEXTURE_1D, 0, toGLTextureColFormat(m_Settings.colformat),
                 m_Width, 0, toGLTextureColFormat(m_Settings.colformat),
                 GL_UNSIGNED_BYTE, m_Data);
    glGenerateMipmap(GL_TEXTURE_1D);
    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S,
                    toGLTextureSettingsWrapping(m_Settings.wrapping));
    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER,
                    toGLTextureSettingsFiltering(m_Settings.min_filtering));
    glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER,
                    toGLTextureSettingsFiltering(m_Settings.max_filtering));
    break;
  case SENG_TextureType::TwoD:
    glTexImage2D(GL_TEXTURE_2D, 0, toGLTextureColFormat(m_Settings.colformat),
                 m_Width, m_Height, 0,
                 toGLTextureColFormat(m_Settings.colformat), GL_UNSIGNED_BYTE,
                 m_Data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
                    toGLTextureSettingsWrapping(m_Settings.wrapping));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
                    toGLTextureSettingsWrapping(m_Settings.wrapping));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                    toGLTextureSettingsFiltering(m_Settings.min_filtering));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,
                    toGLTextureSettingsFiltering(m_Settings.max_filtering));
    break;
  case SENG_TextureType::ThreeD:
    /* TODO: Implement this shi */
    seng::log::error("3D Textures isn't supported yet...");
    break;
  }
}

void Texture::unbind() { glBindTexture(toGLTextureType(m_Settings.type), 0); }

Texture::~Texture() {
  stbi_image_free(m_Data);
  glDeleteTextures(1, &m_ID);
}
