#pragma once

enum class SENG_TextureWrapping {
  Repeat,
  MirroredRepeat,
  ClampToEdge,
  ClampToBorder
};

enum class SENG_TextureFiltering {
  Nearest,
  Linear,
  MipmapNearest,
  MipmapLinear
};

enum class SENG_TextureType { OneD, TwoD, ThreeD };

enum class SENG_TextureColFormat { RGB, RGBA };

struct TextureSettings {
  SENG_TextureWrapping wrapping;
  SENG_TextureFiltering min_filtering;
  SENG_TextureFiltering max_filtering;
  SENG_TextureType type;
  SENG_TextureColFormat colformat;
};

class Texture {
private:
  int m_Width, m_Height, m_Channels;
  unsigned int m_ID;
  unsigned char *m_Data;
  TextureSettings m_Settings;

public:
  Texture(const char *path, TextureSettings settings);

  void bind();

  void make();

  void unbind();

  ~Texture();
};
