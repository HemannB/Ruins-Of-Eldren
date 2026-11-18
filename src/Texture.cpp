#define STB_IMAGE_IMPLEMENTATION
#include "Texture.hpp"
#include "stb_image.h"
#include <GL/glew.h>
#include <iostream>

Texture::~Texture() { reset(); }

bool Texture::load(const std::string &filePath, bool repeat, bool nearest) {
  int width, height, channels;
  stbi_set_flip_vertically_on_load(1);
  auto *pixels = stbi_load(filePath.c_str(), &width, &height, &channels, 4);

  stbi_set_flip_vertically_on_load(0);
  if (!pixels) {
    std::cerr << "Falha ao carregar textura: " << filePath << '\n';
    return false;
  }
  GLint previousBinding, previousAlignment;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousBinding);
  glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousAlignment);
  GLuint nextId;
  glGenTextures(1, &nextId);
  glBindTexture(GL_TEXTURE_2D, nextId);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, pixels);
  const GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
  glPixelStorei(GL_UNPACK_ALIGNMENT, previousAlignment);
  stbi_image_free(pixels);

  const bool wasBound = id_ != 0 && static_cast<GLuint>(previousBinding) == id_;
  reset();
  id_ = nextId;
  glBindTexture(GL_TEXTURE_2D,
                wasBound ? id_ : static_cast<GLuint>(previousBinding));
  return true;
}

void Texture::bind() const { glBindTexture(GL_TEXTURE_2D, id_); }
void Texture::reset() {
  if (id_ == 0)
    return;
  glDeleteTextures(1, &id_);
  id_ = 0;
}
