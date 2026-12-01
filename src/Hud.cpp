#include "Hud.hpp"
#include <GL/glew.h>
#include <algorithm>
#include <array>
#include <string>

namespace {
std::array<unsigned char, 7> glyph(char letter) {
  switch (letter) {
  case 'A': return {14,17,17,31,17,17,17};
  case 'B': return {30,17,17,30,17,17,30};
  case 'C': return {14,17,16,16,16,17,14};
  case 'D': return {30,17,17,17,17,17,30};
  case 'E': return {31,16,16,30,16,16,31};
  case 'H': return {17,17,17,31,17,17,17};
  case 'I': return {14,4,4,4,4,4,14};
  case 'M': return {17,27,21,21,17,17,17};
  case 'N': return {17,25,21,19,17,17,17};
  case 'O': return {14,17,17,17,17,17,14};
  case 'P': return {30,17,17,30,16,16,16};
  case 'R': return {30,17,17,30,20,18,17};
  case 'S': return {15,16,16,14,1,1,30};
  case 'U': return {17,17,17,17,17,17,14};
  case 'V': return {17,17,17,17,17,10,4};
  case 'X': return {17,17,10,4,10,17,17};
  case 'Z': return {31,1,2,4,8,16,31};
  case '1': return {4,12,4,4,4,4,14};
  case '2': return {14,17,1,2,4,8,31};
  case '3': return {30,1,1,14,1,1,30};
  case '.': return {0,0,0,0,0,12,12};
  case ':': return {0,4,4,0,4,4,0};
  case '>': return {16,8,4,2,4,8,16};
  default: return {};
  }
}

void drawText(float x, float y, const std::string &text, float scale) {
  glBegin(GL_QUADS);
  for (char letter : text) {
    const auto rows = glyph(letter);
    for (int row = 0; row < 7; ++row) {
      for (int column = 0; column < 5; ++column) {
        if ((rows[row] & (1 << (4 - column))) == 0)
          continue;
        const float left = x + column * scale;
        const float bottom = y + (6 - row) * scale;
        glVertex2f(left, bottom);
        glVertex2f(left + scale, bottom);
        glVertex2f(left + scale, bottom + scale);
        glVertex2f(left, bottom + scale);
      }
    }
    x += 6 * scale;
  }
  glEnd();
}

void drawCenteredText(int width, float y, const std::string &text, float scale) {
  const float textWidth = (float(text.size()) * 6 - 1) * scale;
  drawText((width - textWidth) * 0.5F, y, text, scale);
}

void drawRectangle(float x, float y, float width, float height) {
  glBegin(GL_QUADS);
  glVertex2f(x, y);
  glVertex2f(x + width, y);
  glVertex2f(x + width, y + height);
  glVertex2f(x, y + height);
  glEnd();
}

void drawBar(float x, float y, float width, float ratio,
             float red, float green, float blue) {
  glColor4f(0.05F, 0.05F, 0.05F, 0.85F);
  drawRectangle(x, y, width, 12);
  glColor4f(red, green, blue, 1);
  drawRectangle(x + 2, y + 2, (width - 4) * std::clamp(ratio, 0.0F, 1.0F), 8);
}
}

void Hud::render(int width, int height, const Player &player,
                 const GamePlay &gameplay, bool swordEquipped) const {
  if (width <= 0 || height <= 0)
    return;

  const float barWidth = std::min(220.0F, width * 0.35F);
  glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT |
               GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
  glOrtho(0, width, 0, height, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();
  glDisable(GL_LIGHTING);
  glDisable(GL_FOG);
  glDisable(GL_DEPTH_TEST);
  glDepthMask(GL_FALSE);
  glDisable(GL_TEXTURE_2D);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  if (player.isDead() || gameplay.finished()) {
    glColor4f(0, 0, 0, 1);
    drawRectangle(0, 0, float(width), float(height));
    if (player.isDead()) {
      const float titleScale = std::min(width / 80.0F, height / 40.0F);
      const float hintScale = titleScale * 0.25F;
      glColor3f(0.85F, 0.18F, 0.16F);
      drawCenteredText(width, height * 0.55F, "VOCE MORREU", titleScale);
      glColor3f(0.85F, 0.85F, 0.85F);
      drawCenteredText(width, height * 0.40F, "R: REINICIAR", hintScale);
      drawCenteredText(width, height * 0.33F, "ESC: SAIR", hintScale);
    } else {
      const float textScale = std::min(width / 64.0F, height / 32.0F);
      glColor3f(1, 1, 1);
      drawCenteredText(width, (height - 7 * textScale) * 0.5F, "DEMO", textScale);
    }
  } else {
    drawBar(18, 38, barWidth, float(player.health()) / player.maximumHealth(),
            0.80F, 0.15F, 0.14F);
    drawBar(18, 18, barWidth, player.stamina() / player.maximumStamina(),
            0.20F, 0.75F, 0.35F);

    const float scale = width < 640 ? 1.0F : 2.0F;
    const float lineHeight = 11 * scale;
    const float inventoryWidth = 14 * 6 * scale;
    const float inventoryX = width - inventoryWidth - 18;
    glColor4f(0.03F, 0.03F, 0.03F, 0.75F);
    drawRectangle(inventoryX - 8, 12, inventoryWidth + 16, lineHeight * 3 + 8);
    const std::array<std::string, 3> slots = {
        "1. PUNHOS", gameplay.hasSword ? "2. ESPADA" : "2. VAZIO", "3. VAZIO"};
    for (int slot = 0; slot < 3; ++slot) {
      const bool selected = slot == (swordEquipped ? 1 : 0);
      if (selected) glColor3f(1.0F, 0.85F, 0.45F);
      else glColor3f(0.85F, 0.85F, 0.85F);
      drawText(inventoryX, 18 + (2 - slot) * lineHeight,
               std::string(selected ? "> " : "  ") + slots[slot], scale);
    }
    if (gameplay.canPickBox(player.positionX(), player.positionZ())) {
      const std::string prompt = "E: ABRIR CAIXA";
      glColor3f(1, 1, 1);
      drawText((width - prompt.size() * 6 * scale) * 0.5F, 90, prompt, scale);
    }
  }

  glPopMatrix();
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
  glPopAttrib();
}
