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

/**
 *
 * @class Texture
 * @brief Represents a texture in the path and the settings (whose is
 * represented by the TextureSettings structure) given in the constructor.
 *
 * @note "=" operator overloading and copy constructor is deleted to prevent
 * double-free and other issues. (RAII)
 *
 */
class Texture {
private:
  int m_Width, m_Height, m_Channels;
  unsigned int m_ID;
  unsigned char *m_Data;
  TextureSettings m_Settings;

  /**
   *
   * @brief Set the settings for the texture and generates it, alongside with
   * the MipMap version.
   *
   * ///TODO: The 3d version switch case.
   */
  void make();

public:
  /**
   *
   * @brief Sets the m_Settings member variable, loads the texture given in the
   * path argument, loads it in the m_Data variable and generates the texture
   * resource in the GPU, assigning the id in m_ID.
   *
   * @param path The path of the file for loading relative to the root folder.
   * @param settings The settings of the Texture, in which is represented by the
   * TextureSettings structure.
   *
   */
  Texture(const char *path, TextureSettings settings);

  /**
   *
   * @brief Deleted copy constructor to ensure RAII.
   *
   */
  Texture(const Texture &other) = delete;

  /**
   *
   * @brief Deleted opereator "=" overloading to ensure RAII.
   *
   */

  Texture &operator=(const Texture &other) = delete;

  /**
   *
   * @brief Binds the texture for posthumous use.
   *
   *
   * @note It does not generates the texture with the image loaded in the
   * constructor nor sets the settings. For this, use the member function
   * Texture::make()!
   *
   */
  void bind();

  /**
   *
   * @brief Unbinds the texture
   *
   */
  void unbind();

  /**
   *
   * @brief Frees the image from memory and the GL resource of the texture.
   *
   */
  ~Texture();
};

/**
 * @brief RAII guard that temporarily changes the binding of a texture.
 *
 * Saves the currently bound texture for the specified target when
 * constructed. When the guard is destroyed, the previous binding is
 * restored automatically.
 *
 * This is useful when performing operations that require a texture to
 * be bound, without permanently modifying the OpenGL binding state.
 *
 * @note The binding is saved for the currently active texture unit.
 * @note An active and valid OpenGL context must exist during the
 *       guard's lifetime.
 *
 * @warning This class is specific to texture bindings. Other OpenGL
 *          objects may have different state-management semantics.
 */
class TextureBindingGuard {
private:
  int m_Target;
  int m_PreviousBinding;
  bool m_Valid;

public:
  /**
   * @brief Saves the current texture binding for the given target.
   *
   * @param target OpenGL texture target (e.g. GL_TEXTURE_1D,
   *               GL_TEXTURE_2D or GL_TEXTURE_3D).
   */
  TextureBindingGuard(int target);

  /**
   * @brief Restores the previously saved texture binding.
   */
  ~TextureBindingGuard();

  TextureBindingGuard(const TextureBindingGuard &) = delete;
  TextureBindingGuard &operator=(const TextureBindingGuard &) = delete;
};
