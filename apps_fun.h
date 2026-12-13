#ifndef APPS_FUN_H
#define APPS_FUN_H

#include "config.h"

// ==========================================
// 11. BREAKOUT (HUNG BONG PHA GACH)
// ==========================================
void runBreakout() {
  setScreenOrientation(true);
  float padX = 130;
  float bx = 160, by = 180, vx = 2.8, vy = -2.8;
  bool bricks[4][8];
  for (int r = 0; r < 4; r++) for (int c = 0; c < 8; c++) bricks[r][c] = true;
  int score = 0;
  bool dead = false;

  while (currentApp == 11) {
    updateInput();
    if (checkHomeButton()) return;

    if (!dead) {
      if (inp.holdDir == -1) padX -= 5;
      else if (inp.holdDir == 1) padX += 5;
      if (inp.touching && inp.y > 30) padX = inp.x - 30;
      padX = constrain(padX, 0, 260);

      bx += vx; by += vy;
      if (bx <= 4 || bx >= 316) vx = -vx;
      if (by <= 28) vy = -vy;
      if (by >= 214 && bx >= padX && bx <= padX + 60 && vy > 0) {
        vy = -vy;
      }
      if (by > 238) dead = true;

      const uint16_t rowCols[4] = {TFT_RED, TFT_ORANGE, TFT_YELLOW, TFT_GREEN};
      for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 8; c++) {
          if (bricks[r][c]) {
            int rx = 8 + c * 39;
            int ry = 36 + r * 14;
            if (bx >= rx && bx <= rx + 36 && by >= ry && by <= ry + 11) {
              bricks[r][c] = false;
              vy = -vy;
              score += 10;
            }
          }
        }
      }

      tft.fillScreen(TFT_BLACK);
      drawTopBar("Breakout", true);
      for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 8; c++) {
          if (bricks[r][c]) tft.fillRect(8 + c * 39, 36 + r * 14, 36, 11, rowCols[r]);
        }
      }
      tft.fillRoundRect((int)padX, 218, 60, 8, 3, TFT_CYAN);
      tft.fillCircle((int)bx, (int)by, 4, TFT_WHITE);
    } else {
      tft.fillRoundRect(80, 100, 160, 44, 6, 0x2104);
      tft.setTextColor(TFT_RED); tft.setTextSize(2);
      tft.setCursor(98, 108); tft.print("ROT BONG!");
      if (inp.tapped && inp.y > 26) {
        bx = 160; by = 180; vy = -2.8; dead = false;
        for (int r = 0; r < 4; r++) for (int c = 0; c < 8; c++) bricks[r][c] = true;
      }
    }
    delay(18);
  }
}

// ==========================================
// 12. SPACE SHOOTER (BAN TAU VU TRU)
// ==========================================
void runSpaceShooter() {
  setScreenOrientation(true);
  float shipX = 150;
  float bulX[6], bulY[6];
  bool bulAct[6] = {false};
  float eneX[5], eneY[5];
  for (int i = 0; i < 5; i++) { eneX[i] = 30 + i * 60; eneY[i] = 35 + (i % 2) * 25; }
  int score = 0;
  bool dead = false;
  unsigned long lastShot = 0;

  while (currentApp == 12) {
    updateInput();
    if (checkHomeButton()) return;

    if (!dead) {
      if (inp.holdDir == -1) shipX -= 4.5;
      else if (inp.holdDir == 1) shipX += 4.5;
      if (inp.touching && inp.y > 30) shipX = inp.x - 10;
      shipX = constrain(shipX, 4, 296);

      // Tu dong ban laser
      if (millis() - lastShot > 260) {
        lastShot = millis();
        for (int i = 0; i < 6; i++) {
          if (!bulAct[i]) {
            bulAct[i] = true; bulX[i] = shipX + 10; bulY[i] = 205; break;
          }
        }
      }

      tft.fillScreen(0x0008);
      drawTopBar("Space Shooter", true);
      tft.setTextColor(TFT_YELLOW); tft.setTextSize(1);
      tft.setCursor(8, 28); tft.printf("Diem: %d", score);

      for (int i = 0; i < 6; i++) {
        if (bulAct[i]) {
          bulY[i] -= 7;
          if (bulY[i] < 26) bulAct[i] = false;
          else tft.fillRect((int)bulX[i], (int)bulY[i], 3, 8, TFT_CYAN);
        }
      }

      for (int e = 0; e < 5; e++) {
        eneY[e] += 1.6;
        if (eneY[e] > 235) { eneY[e] = 30; eneX[e] = random(15, 290); }
        if (abs(eneX[e] - shipX) < 18 && eneY[e] > 195) dead = true;

        for (int b = 0; b < 6; b++) {
          if (bulAct[b] && abs(bulX[b] - (eneX[e] + 8)) < 12 && abs(bulY[b] - eneY[e]) < 12) {
            bulAct[b] = false;
            eneY[e] = 30; eneX[e] = random(15, 290);
            score += 20;
          }
        }
        tft.fillTriangle((int)eneX[e], (int)eneY[e], (int)eneX[e] + 16, (int)eneY[e], (int)eneX[e] + 8, (int)eneY[e] + 14, TFT_RED);
      }

      // Tau chien nguoi choi
      tft.fillTriangle((int)shipX + 10, 204, (int)shipX, 224, (int)shipX + 20, 224, TFT_GREEN);
    } else {
      tft.fillRoundRect(75, 95, 170, 48, 6, TFT_BLACK);
      tft.setTextColor(TFT_RED); tft.setTextSize(2);
      tft.setCursor(92, 103); tft.print("NO TAU ROI!");
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(98, 126); tft.printf("Diem: %d - Cham lai", score);
      if (inp.tapped && inp.y > 26) {
        dead = false; score = 0;
        for (int i = 0; i < 5; i++) eneY[i] = 35;
      }
    }
    delay(20);
  }
}

// ==========================================
// 13. PAINT MINI (BANG VE 8 MAU + XOA)
// ==========================================
void runPaintMini() {
  setScreenOrientation(true);
  const uint16_t palette[8] = {TFT_BLACK, TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_CYAN, TFT_MAGENTA, TFT_ORANGE};
  uint16_t curColor = TFT_RED;

  auto clearCanvas = [&]() {
    tft.fillScreen(TFT_WHITE);
    drawTopBar("Paint Mini", true);
    tft.fillRect(0, 25, 320, 26, 0xD69A);
    for (int i = 0; i < 8; i++) {
      tft.fillRect(6 + i * 31, 28, 26, 20, palette[i]);
      if (palette[i] == curColor) tft.drawRect(5 + i * 31, 27, 28, 22, TFT_WHITE);
    }
    tft.fillRoundRect(260, 28, 54, 20, 3, TFT_RED);
    tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
    tft.setCursor(274, 34); tft.print("XOA");
  };

  clearCanvas();

  while (currentApp == 13) {
    updateInput();
    if (checkHomeButton()) return;

    if (inp.tapped) {
      for (int i = 0; i < 8; i++) {
        if (hitBox(6 + i * 31, 28, 26, 20)) {
          curColor = palette[i];
          tft.fillRect(0, 25, 256, 26, 0xD69A);
          for (int j = 0; j < 8; j++) {
            tft.fillRect(6 + j * 31, 28, 26, 20, palette[j]);
            if (palette[j] == curColor) tft.drawRect(5 + j * 31, 27, 28, 22, TFT_WHITE);
          }
        }
      }
      if (hitBox(260, 28, 54, 20)) clearCanvas();
    }

    // Ve bang cam ung hoac khi nhan giu BOOT
    if (inp.touching && inp.y > 53) {
      tft.fillCircle(inp.x, inp.y, 3, curColor);
    } else if (cursorVisible && inp.bootHolding && curY > 53) {
      tft.fillCircle((int)curX, (int)curY, 3, curColor);
    }
    delay(10);
  }
}

// ==========================================
// 14. RICKROLL MEME (60 FPS + NUT TROLL)
// ==========================================
void runRickrollMeme() {
  setScreenOrientation(true);
  int frame = 0;
  bool trolled = false;

  const char* lyrics[4] = {
    "Never gonna give you up!",
    "Never gonna let you down!",
    "Never gonna run around...",
    "and desert you! :D"
  };

  while (currentApp == 14) {
    updateInput();
    if (checkHomeButton()) return;

    if (hitBox(65, 196, 190, 34)) {
      trolled = !trolled;
    }

    tft.fillScreen(trolled ? 0x3000 : 0x10A2);
    drawTopBar("Rick Astley - 60 FPS", true);

    // Chuyen dong nhay mua 60 FPS
    float sway = sin(frame * 0.25) * 14.0;
    float bounce = abs(cos(frame * 0.25)) * 6.0;
    int cx = 160 + (int)sway;
    int cy = 95 - (int)bounce;

    // Toc cam bồng bềnh
    tft.fillCircle(cx, cy - 16, 16, TFT_ORANGE);
    // Khuon mat
    tft.fillCircle(cx, cy - 12, 12, 0xFDB2);
    // Ao vest den & ao trong
    tft.fillRect(cx - 16, cy + 2, 32, 44, TFT_BLACK);
    tft.fillTriangle(cx - 5, cy + 2, cx + 5, cy + 2, cx, cy + 22, TFT_WHITE);

    // Hai tay vung theo nhip nhac
    int armAngle = (int)(sin(frame * 0.5) * 18);
    tft.drawLine(cx - 16, cy + 8, cx - 34, cy + 16 + armAngle, TFT_BLACK);
    tft.drawLine(cx + 16, cy + 8, cx + 34, cy + 16 - armAngle, TFT_BLACK);

    // Loi bai hat chay nhip nhang
    tft.setTextColor(TFT_YELLOW); tft.setTextSize(1);
    const char* line = lyrics[(frame / 35) % 4];
    tft.setCursor(160 - strlen(line) * 3, 156);
    tft.print(line);

    if (trolled) {
      tft.setTextColor(TFT_GREEN);
      tft.setCursor(56, 174);
      tft.print("CHUC MUNG BAN DA BI RICKROLL! HAHA");
    }

    // Nut bam troll "NHAN QUA MIEN PHI"
    tft.fillRoundRect(65, 196, 190, 34, 6, TFT_RED);
    tft.drawRoundRect(65, 196, 190, 34, 6, TFT_YELLOW);
    tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
    tft.setCursor(98, 209);
    tft.print("NHAN QUA MIEN PHI");

    drawVirtualCursor();
    frame++;
    delay(16); // ~60 FPS
  }
}

#endif
