#include <GLFW/glfw3.h>
#include <core/Input.h>
#include <core/Window.h>

#include <unordered_map>

namespace seng {

input::input(seng::window &window) noexcept : window(window) {}

bool input::input_key_pressed(InputKey key) {
  static const std::unordered_map<InputKey, int> keyMap = {
      {InputKey::INPUT_KEY_SPACE, GLFW_KEY_SPACE},
      {InputKey::INPUT_KEY_APOSTROPHE, GLFW_KEY_APOSTROPHE},
      {InputKey::INPUT_KEY_COMMA, GLFW_KEY_COMMA},
      {InputKey::INPUT_KEY_MINUS, GLFW_KEY_MINUS},
      {InputKey::INPUT_KEY_PERIOD, GLFW_KEY_PERIOD},
      {InputKey::INPUT_KEY_SLASH, GLFW_KEY_SLASH},

      {InputKey::INPUT_KEY_0, GLFW_KEY_0},
      {InputKey::INPUT_KEY_1, GLFW_KEY_1},
      {InputKey::INPUT_KEY_2, GLFW_KEY_2},
      {InputKey::INPUT_KEY_3, GLFW_KEY_3},
      {InputKey::INPUT_KEY_4, GLFW_KEY_4},
      {InputKey::INPUT_KEY_5, GLFW_KEY_5},
      {InputKey::INPUT_KEY_6, GLFW_KEY_6},
      {InputKey::INPUT_KEY_7, GLFW_KEY_7},
      {InputKey::INPUT_KEY_8, GLFW_KEY_8},
      {InputKey::INPUT_KEY_9, GLFW_KEY_9},

      {InputKey::INPUT_KEY_SEMICOLON, GLFW_KEY_SEMICOLON},
      {InputKey::INPUT_KEY_EQUAL, GLFW_KEY_EQUAL},

      {InputKey::INPUT_KEY_A, GLFW_KEY_A},
      {InputKey::INPUT_KEY_B, GLFW_KEY_B},
      {InputKey::INPUT_KEY_C, GLFW_KEY_C},
      {InputKey::INPUT_KEY_D, GLFW_KEY_D},
      {InputKey::INPUT_KEY_E, GLFW_KEY_E},
      {InputKey::INPUT_KEY_F, GLFW_KEY_F},
      {InputKey::INPUT_KEY_G, GLFW_KEY_G},
      {InputKey::INPUT_KEY_H, GLFW_KEY_H},
      {InputKey::INPUT_KEY_I, GLFW_KEY_I},
      {InputKey::INPUT_KEY_J, GLFW_KEY_J},
      {InputKey::INPUT_KEY_K, GLFW_KEY_K},
      {InputKey::INPUT_KEY_L, GLFW_KEY_L},
      {InputKey::INPUT_KEY_M, GLFW_KEY_M},
      {InputKey::INPUT_KEY_N, GLFW_KEY_N},
      {InputKey::INPUT_KEY_O, GLFW_KEY_O},
      {InputKey::INPUT_KEY_P, GLFW_KEY_P},
      {InputKey::INPUT_KEY_Q, GLFW_KEY_Q},
      {InputKey::INPUT_KEY_R, GLFW_KEY_R},
      {InputKey::INPUT_KEY_S, GLFW_KEY_S},
      {InputKey::INPUT_KEY_T, GLFW_KEY_T},
      {InputKey::INPUT_KEY_U, GLFW_KEY_U},
      {InputKey::INPUT_KEY_V, GLFW_KEY_V},
      {InputKey::INPUT_KEY_W, GLFW_KEY_W},
      {InputKey::INPUT_KEY_X, GLFW_KEY_X},
      {InputKey::INPUT_KEY_Y, GLFW_KEY_Y},
      {InputKey::INPUT_KEY_Z, GLFW_KEY_Z},

      {InputKey::INPUT_KEY_LEFT_BRACKET, GLFW_KEY_LEFT_BRACKET},
      {InputKey::INPUT_KEY_BACKSLASH, GLFW_KEY_BACKSLASH},
      {InputKey::INPUT_KEY_RIGHT_BRACKET, GLFW_KEY_RIGHT_BRACKET},
      {InputKey::INPUT_KEY_GRAVE_ACCENT, GLFW_KEY_GRAVE_ACCENT},

      {InputKey::INPUT_KEY_WORLD_1, GLFW_KEY_WORLD_1},
      {InputKey::INPUT_KEY_WORLD_2, GLFW_KEY_WORLD_2},

      {InputKey::INPUT_KEY_ESCAPE, GLFW_KEY_ESCAPE},
      {InputKey::INPUT_KEY_ENTER, GLFW_KEY_ENTER},
      {InputKey::INPUT_KEY_TAB, GLFW_KEY_TAB},
      {InputKey::INPUT_KEY_BACKSPACE, GLFW_KEY_BACKSPACE},
      {InputKey::INPUT_KEY_INSERT, GLFW_KEY_INSERT},
      {InputKey::INPUT_KEY_DELETE, GLFW_KEY_DELETE},

      {InputKey::INPUT_KEY_RIGHT, GLFW_KEY_RIGHT},
      {InputKey::INPUT_KEY_LEFT, GLFW_KEY_LEFT},
      {InputKey::INPUT_KEY_DOWN, GLFW_KEY_DOWN},
      {InputKey::INPUT_KEY_UP, GLFW_KEY_UP},

      {InputKey::INPUT_KEY_PAGE_UP, GLFW_KEY_PAGE_UP},
      {InputKey::INPUT_KEY_PAGE_DOWN, GLFW_KEY_PAGE_DOWN},
      {InputKey::INPUT_KEY_HOME, GLFW_KEY_HOME},
      {InputKey::INPUT_KEY_END, GLFW_KEY_END},

      {InputKey::INPUT_KEY_CAPS_LOCK, GLFW_KEY_CAPS_LOCK},
      {InputKey::INPUT_KEY_SCROLL_LOCK, GLFW_KEY_SCROLL_LOCK},
      {InputKey::INPUT_KEY_NUM_LOCK, GLFW_KEY_NUM_LOCK},
      {InputKey::INPUT_KEY_PRINT_SCREEN, GLFW_KEY_PRINT_SCREEN},
      {InputKey::INPUT_KEY_PAUSE, GLFW_KEY_PAUSE},

      {InputKey::INPUT_KEY_F1, GLFW_KEY_F1},
      {InputKey::INPUT_KEY_F2, GLFW_KEY_F2},
      {InputKey::INPUT_KEY_F3, GLFW_KEY_F3},
      {InputKey::INPUT_KEY_F4, GLFW_KEY_F4},
      {InputKey::INPUT_KEY_F5, GLFW_KEY_F5},
      {InputKey::INPUT_KEY_F6, GLFW_KEY_F6},
      {InputKey::INPUT_KEY_F7, GLFW_KEY_F7},
      {InputKey::INPUT_KEY_F8, GLFW_KEY_F8},
      {InputKey::INPUT_KEY_F9, GLFW_KEY_F9},
      {InputKey::INPUT_KEY_F10, GLFW_KEY_F10},
      {InputKey::INPUT_KEY_F11, GLFW_KEY_F11},
      {InputKey::INPUT_KEY_F12, GLFW_KEY_F12},
      {InputKey::INPUT_KEY_F13, GLFW_KEY_F13},
      {InputKey::INPUT_KEY_F14, GLFW_KEY_F14},
      {InputKey::INPUT_KEY_F15, GLFW_KEY_F15},
      {InputKey::INPUT_KEY_F16, GLFW_KEY_F16},
      {InputKey::INPUT_KEY_F17, GLFW_KEY_F17},
      {InputKey::INPUT_KEY_F18, GLFW_KEY_F18},
      {InputKey::INPUT_KEY_F19, GLFW_KEY_F19},
      {InputKey::INPUT_KEY_F20, GLFW_KEY_F20},
      {InputKey::INPUT_KEY_F21, GLFW_KEY_F21},
      {InputKey::INPUT_KEY_F22, GLFW_KEY_F22},
      {InputKey::INPUT_KEY_F23, GLFW_KEY_F23},
      {InputKey::INPUT_KEY_F24, GLFW_KEY_F24},
      {InputKey::INPUT_KEY_F25, GLFW_KEY_F25},

      {InputKey::INPUT_KEY_KP_0, GLFW_KEY_KP_0},
      {InputKey::INPUT_KEY_KP_1, GLFW_KEY_KP_1},
      {InputKey::INPUT_KEY_KP_2, GLFW_KEY_KP_2},
      {InputKey::INPUT_KEY_KP_3, GLFW_KEY_KP_3},
      {InputKey::INPUT_KEY_KP_4, GLFW_KEY_KP_4},
      {InputKey::INPUT_KEY_KP_5, GLFW_KEY_KP_5},
      {InputKey::INPUT_KEY_KP_6, GLFW_KEY_KP_6},
      {InputKey::INPUT_KEY_KP_7, GLFW_KEY_KP_7},
      {InputKey::INPUT_KEY_KP_8, GLFW_KEY_KP_8},
      {InputKey::INPUT_KEY_KP_9, GLFW_KEY_KP_9},

      {InputKey::INPUT_KEY_KP_DECIMAL, GLFW_KEY_KP_DECIMAL},
      {InputKey::INPUT_KEY_KP_DIVIDE, GLFW_KEY_KP_DIVIDE},
      {InputKey::INPUT_KEY_KP_MULTIPLY, GLFW_KEY_KP_MULTIPLY},
      {InputKey::INPUT_KEY_KP_SUBTRACT, GLFW_KEY_KP_SUBTRACT},
      {InputKey::INPUT_KEY_KP_ADD, GLFW_KEY_KP_ADD},
      {InputKey::INPUT_KEY_KP_ENTER, GLFW_KEY_KP_ENTER},
      {InputKey::INPUT_KEY_KP_EQUAL, GLFW_KEY_KP_EQUAL},

      {InputKey::INPUT_KEY_LEFT_SHIFT, GLFW_KEY_LEFT_SHIFT},
      {InputKey::INPUT_KEY_LEFT_CONTROL, GLFW_KEY_LEFT_CONTROL},
      {InputKey::INPUT_KEY_LEFT_ALT, GLFW_KEY_LEFT_ALT},
      {InputKey::INPUT_KEY_LEFT_SUPER, GLFW_KEY_LEFT_SUPER},

      {InputKey::INPUT_KEY_RIGHT_SHIFT, GLFW_KEY_RIGHT_SHIFT},
      {InputKey::INPUT_KEY_RIGHT_CONTROL, GLFW_KEY_RIGHT_CONTROL},
      {InputKey::INPUT_KEY_RIGHT_ALT, GLFW_KEY_RIGHT_ALT},
      {InputKey::INPUT_KEY_RIGHT_SUPER, GLFW_KEY_RIGHT_SUPER},

      {InputKey::INPUT_KEY_MENU, GLFW_KEY_MENU}};

  const auto it = keyMap.find(key);

  if (it == keyMap.end())
    return false;

  if (!window.getWindowHandler())
    return false;

  return glfwGetKey(window.getWindowHandler(), it->second) == GLFW_PRESS;
}

} // namespace seng
