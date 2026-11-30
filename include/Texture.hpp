#pragma once
#include <string>

class Texture final {
public:
  Texture() = default;
  ~Texture();
  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  bool load(const std::string &filePath, bool repeat = true, bool nearest = false,
            bool trimTransparent = false);
  void bind() const;
  void reset();

private:
  unsigned int id_ = 0;
};
