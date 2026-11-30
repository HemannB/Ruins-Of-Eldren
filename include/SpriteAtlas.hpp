#pragma once
#include "Texture.hpp"
#include <string>

class SpriteAtlas final {
public:
  bool load(const std::string &file, int columns=3,int rows=3,
            bool trimTransparent=false) {
    columns_=columns; rows_=rows;
    return texture_.load(file,false,true,trimTransparent);
  }
  void reset() {texture_.reset();}
  void draw(float left,float bottom,float right,float top,int frame) const;
private:
  Texture texture_;
  int columns_=3,rows_=3;
};
