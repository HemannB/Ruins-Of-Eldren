#include "SpriteAtlas.hpp"
#include <GL/glew.h>
#include <algorithm>

void SpriteAtlas::draw(float left,float bottom,float right,float top,int frame) const {
  const int count = columns_*rows_;
  frame=std::clamp(frame,0,count-1);
  const int col=frame%columns_,row=frame/columns_;
  const float u0=float(col)/columns_,u1=float(col+1)/columns_;

  const float v0=1.0F-float(row+1)/rows_,v1=1.0F-float(row)/rows_;
  texture_.bind();
  glBegin(GL_QUADS);
  glTexCoord2f(u0,v0);glVertex2f(left,bottom);
  glTexCoord2f(u1,v0);glVertex2f(right,bottom);
  glTexCoord2f(u1,v1);glVertex2f(right,top);
  glTexCoord2f(u0,v1);glVertex2f(left,top);
  glEnd();
}
