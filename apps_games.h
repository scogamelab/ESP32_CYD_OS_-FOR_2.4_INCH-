#ifndef APPS_GAMES_H
#define APPS_GAMES_H

#include "config.h"

// ==========================================
// 6. GEOMETRY DASH (NHIEU MAN + LUU % KY LUC)
// ==========================================
void runGeometryDash() {
  setScreenOrientation(true);
  int level = 0; // 0: Stereo Madness, 1: Back On Track, 2: Polargeist
  const char* lvlNames[3] = {"1. Stereo Madness", "2. Back On Track", "3. Polargeist"};
  int bestPct[3] = {
    prefs.getInt("gd_b0", 0),
    prefs.getInt("gd_b1", 0),
    prefs.getInt("gd_b2", 0)
  };

  float py = 180, vy = 0;
  bool onGround = true;
  float dist = 0;
  const float levelLen = 2400.0;
  bool dead = false;

  // Chuong ngai vat tinh (x, type: 0=Gai nhon, 1=Khoi hop)
  const int obsCount = 24;
  int obsX[obsCount];
  int obsType[obsCount];

  auto initLevel = [&]() {
    py = 180; vy = 0; onGround = true; dist = 0; dead = false;
    for (int i = 0; i < obsCount; i++) {
      obsX[i] = 360 + i * (115 - level * 12);
      obsType[i] = (i % 3 == 1) ? 1 : 0;
    }
  };
  initLevel();

  while (currentApp == 6) {
    updateInput();
    if (checkHomeButton()) return;

    // Chuyen man choi khi bam nut LEVEL
    if (hitBox(6, 28, 150, 22)) {
      level = (level + 1) % 3;
      initLevel();
    }

    bool jumpInput = inp.touching || (digitalRead(BOOT_BTN) == LOW && !inp.tapped) || inp.bootClick1;
    // Khong tinh nhay neu dang bam nut HOME hoac nut chuyen man
    if (inp.touching && inp.y < 52) jumpInput = false;

    if (!dead) {
      float spd = 4.5 + level * 0.8;
      dist += spd;
      if (jumpInput && onGround) {
        vy = -8.8;
        onGround = false;
      }
      vy += 0.65;
      py += vy;
      if (py >= 180) {
        py = 180;
        vy = 0;
        onGround = true;
      }

      // Kiem tra va cham
      for (int i = 0; i < obsCount; i++) {
        float sx = obsX[i] - dist;
        if (sx > 30 && sx < 76) {
          if (obsType[i] == 0) {
            // Gai nhon
            if (py + 20 > 184) dead = true;
          } else {
            // Khoi hop co the nhay len
            if (py + 20 > 176 && py + 20 < 186 && vy >= 0) {
              py = 156; vy = 0; onGround = true;
            } else if (py + 20 > 182) {
              dead = true;
            }
          }
        }
      }

      int pct = min(100, (int)((dist / levelLen) * 100.0));
      if (pct > bestPct[level]) {
        bestPct[level] = pct;
        char k[10]; sprintf(k, "gd_b%d", level);
        prefs.putInt(k, pct);
      }
      if (pct >= 100) dead = true;
    } else {
      if (inp.tapped && inp.y > 55) initLevel();
    }

    // Ve khung hinh
    uint16_t bg = (level == 0) ? 0x0015 : (level == 1 ? 0x3008 : 0x0224);
    tft.fillScreen(bg);
    drawTopBar("Geometry Dash", true);

    tft.fillRoundRect(6, 28, 150, 22, 4, TFT_NAVY);
    tft.setTextColor(TFT_CYAN); tft.setTextSize(1);
    tft.setCursor(12, 35); tft.print(lvlNames[level]);

    int curPct = min(100, (int)((dist / levelLen) * 100.0));
    tft.setTextColor(TFT_YELLOW);
    tft.setCursor(170, 35);
    tft.printf("%d%% (Ky luc: %d%%)", curPct, bestPct[level]);

    // San dat
    tft.fillRect(0, 200, 320, 40, TFT_BLACK);
    tft.drawFastHLine(0, 200, 320, TFT_WHITE);

    // Ve chuong ngai vat
    for (int i = 0; i < obsCount; i++) {
      int sx = (int)(obsX[i] - dist);
      if (sx > -30 && sx < 330) {
        if (obsType[i] == 0) {
          tft.fillTriangle(sx, 200, sx + 12, 176, sx + 24, 200, TFT_RED);
          tft.drawTriangle(sx, 200, sx + 12, 176, sx + 24, 200, TFT_WHITE);
        } else {
          tft.fillRect(sx, 176, 24, 24, TFT_ORANGE);
          tft.drawRect(sx, 176, 24, 24, TFT_WHITE);
        }
      }
    }

    // Ve Icon Cube
    tft.fillRect(46, (int)py, 20, 20, TFT_YELLOW);
    tft.drawRect(46, (int)py, 20, 20, TFT_BLACK);
    tft.fillRect(50, (int)py + 4, 4, 4, TFT_CYAN);
    tft.fillRect(58, (int)py + 4, 4, 4, TFT_CYAN);
    tft.fillRect(50, (int)py + 12, 12, 3, TFT_CYAN);

    if (dead) {
      tft.fillRoundRect(75, 95, 170, 50, 6, TFT_BLACK);
      tft.drawRoundRect(75, 95, 170, 50, 6, TFT_YELLOW);
      tft.setTextColor(curPct >= 100 ? TFT_GREEN : TFT_RED);
      tft.setTextSize(2);
      tft.setCursor(92, 105);
      tft.print(curPct >= 100 ? "HOAN THANH!" : "THUA ROI!");
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(98, 128);
      tft.print("Cham de choi lai");
    }
    delay(22);
  }
}

// ==========================================
// 7. TAP TAP DASH (DUONG RONG DE CHOI)
// ==========================================
void runTapTapDash() {
  setScreenOrientation(true);
  // 16 doan duong ziczac 90 do mo rong be ngang (46px)
  int segX[16], segY[16], segW[16], segH[16];
  int segDir[16]; // 0: Phai, 1: Len

  auto buildTrack = [&]() {
    int cx = 40, cy = 170;
    for (int i = 0; i < 16; i++) {
      segDir[i] = i % 2;
      if (segDir[i] == 0) {
        segX[i] = cx; segY[i] = cy;
        segW[i] = 95; segH[i] = 46;
        cx += 49;
      } else {
        segX[i] = cx; segY[i] = cy - 65;
        segW[i] = 46; segH[i] = 111;
        cy -= 65;
      }
    }
  };
  buildTrack();

  float bx = 55, by = 185;
  int moveDir = 0; // 0: Phai, 1: Len
  int score = 0;
  bool gameOver = false;

  while (currentApp == 7) {
    updateInput();
    if (checkHomeButton()) return;

    if (!gameOver) {
      if (inp.tapped && inp.y > 26) {
        moveDir = 1 - moveDir; // Re 90 do
        score++;
      }
      float spd = 2.8 + min(2.0f, score * 0.05f);
      if (moveDir == 0) bx += spd;
      else by -= spd;

      // Camera cuon theo nhan vat
      float camX = bx - 80;
      float camY = by - 140;

      // Kiem tra nhan vat co nam tren duong khong
      bool onPath = false;
      for (int i = 0; i < 16; i++) {
        if (bx >= segX[i] - 4 && bx <= segX[i] + segW[i] + 4 &&
            by >= segY[i] - 4 && by <= segY[i] + segH[i] + 4) {
          onPath = true;
          if (i >= 12) {
            // Tao them doan duong vo tan
            buildTrack();
            bx = 55; by = 185; moveDir = 0;
          }
          break;
        }
      }
      if (!onPath) gameOver = true;

      tft.fillScreen(0x18E3);
      drawTopBar("Tap Tap Dash", true);
      tft.setTextColor(TFT_YELLOW); tft.setTextSize(1);
      tft.setCursor(10, 30); tft.printf("Diem: %d | Cham/BOOT de re 90 do", score);

      for (int i = 0; i < 16; i++) {
        tft.fillRect((int)(segX[i] - camX), (int)(segY[i] - camY), segW[i], segH[i], TFT_CYAN);
        tft.drawRect((int)(segX[i] - camX), (int)(segY[i] - camY), segW[i], segH[i], TFT_BLUE);
      }
      tft.fillCircle((int)(bx - camX), (int)(by - camY), 9, TFT_ORANGE);
      tft.fillCircle((int)(bx - camX), (int)(by - camY), 4, TFT_WHITE);
    } else {
      tft.fillRoundRect(75, 95, 170, 50, 6, TFT_BLACK);
      tft.setTextColor(TFT_RED); tft.setTextSize(2);
      tft.setCursor(98, 105); tft.print("ROI VUC!");
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(96, 128); tft.printf("Diem: %d - Cham lai", score);
      if (inp.tapped && inp.y > 26) {
        buildTrack();
        bx = 55; by = 185; moveDir = 0; score = 0; gameOver = false;
      }
    }
    delay(22);
  }
}

// ==========================================
// 8. FLAPPY BIRD (LUU DIEM CAO NHAT)
// ==========================================
void runFlappyBird() {
  setScreenOrientation(true);
  int highScore = prefs.getInt("fb_hi", 0);
  float birdY = 120, birdV = 0;
  int pipeX[2] = {240, 410};
  int pipeGapY[2] = {90, 130};
  bool passed[2] = {false, false};
  int score = 0;
  bool dead = false;

  while (currentApp == 8) {
    updateInput();
    if (checkHomeButton()) return;

    if (!dead) {
      if (inp.tapped && inp.y > 26) birdV = -5.6;
      birdV += 0.42;
      birdY += birdV;
      if (birdY < 26 || birdY > 224) dead = true;

      for (int i = 0; i < 2; i++) {
        pipeX[i] -= 3;
        if (pipeX[i] < -32) {
          pipeX[i] = 320;
          pipeGapY[i] = random(65, 165);
          passed[i] = false;
        }
        if (!passed[i] && pipeX[i] + 30 < 60) {
          passed[i] = true;
          score++;
          if (score > highScore) {
            highScore = score;
            prefs.putInt("fb_hi", highScore);
          }
        }
        if (pipeX[i] < 72 && pipeX[i] + 30 > 48) {
          if (birdY - 8 < pipeGapY[i] - 34 || birdY + 8 > pipeGapY[i] + 34) dead = true;
        }
      }
    } else {
      if (inp.tapped && inp.y > 26) {
        birdY = 120; birdV = 0;
        pipeX[0] = 240; pipeX[1] = 410;
        passed[0] = passed[1] = false;
        score = 0; dead = false;
      }
    }

    tft.fillScreen(0x4E5F);
    drawTopBar("Flappy Bird", true);
    for (int i = 0; i < 2; i++) {
      tft.fillRect(pipeX[i], 25, 30, pipeGapY[i] - 34 - 25, TFT_DARKGREEN);
      tft.fillRect(pipeX[i], pipeGapY[i] + 34, 30, 240 - (pipeGapY[i] + 34), TFT_DARKGREEN);
    }
    tft.fillCircle(60, (int)birdY, 9, TFT_YELLOW);
    tft.fillCircle(64, (int)birdY - 2, 2, TFT_BLACK);
    tft.fillTriangle(68, (int)birdY, 74, (int)birdY + 2, 68, (int)birdY + 4, TFT_ORANGE);

    tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
    tft.setCursor(10, 30); tft.printf("Diem: %d | Ky luc: %d", score, highScore);

    if (dead) {
      tft.fillRoundRect(80, 95, 160, 48, 6, TFT_BLACK);
      tft.setTextColor(TFT_RED); tft.setTextSize(2);
      tft.setCursor(102, 103); tft.print("GAME OVER");
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(104, 126); tft.print("Cham de bay lai");
    }
    delay(22);
  }
}

// ==========================================
// 9. SQUARE PLATFORMER (6 SKIN + BOOT LE/CHAN)
// ==========================================
void runSquarePlatformer() {
  setScreenOrientation(true);
  const uint16_t skins[6] = {TFT_YELLOW, TFT_CYAN, TFT_MAGENTA, TFT_GREEN, TFT_ORANGE, TFT_WHITE};
  const char* skinNames[6] = {"Vang", "Xanh Ngoc", "Hong", "Xanh La", "Cam", "Trang"};

  float px = 30, py = 180, vy = 0;
  bool onGround = true;
  int level = 1;

  while (currentApp == 9) {
    updateInput();
    if (checkHomeButton()) return;

    // Tu do doi 6 mau Skin o thanh tren
    if (hitBox(6, 28, 130, 22)) {
      sysCfg.skinColorIdx = (sysCfg.skinColorIdx + 1) % 6;
      saveSettings();
    }

    // Co che dieu khien dac biet: Giu BOOT lan le (-1) = Trai, lan chan (+1) = Phai
    if (inp.holdDir == -1) px -= 3.5;
    else if (inp.holdDir == 1) px += 3.5;

    // Ho tro them cham nua trai/phai neu dung cam ung
    if (inp.touching && inp.y > 55) {
      if (inp.x < 100) px -= 3.5;
      else if (inp.x > 220) px += 3.5;
    }

    // Bam nha nhanh BOOT hoac cham giua man hinh de Nhay
    if ((inp.bootClick1 || (inp.tapped && inp.y > 55)) && onGround) {
      vy = -8.5;
      onGround = false;
    }

    vy += 0.55;
    py += vy;
    px = constrain(px, 4, 296);

    // Cac bac them tinh
    onGround = false;
    if (py >= 190) { py = 190; vy = 0; onGround = true; }
    // Bac 1
    if (px + 18 > 80 && px < 160 && py + 18 >= 150 && py + 18 <= 162 && vy >= 0) {
      py = 132; vy = 0; onGround = true;
    }
    // Bac 2
    if (px + 18 > 180 && px < 270 && py + 18 >= 110 && py + 18 <= 122 && vy >= 0) {
      py = 92; vy = 0; onGround = true;
    }

    // Cham co dich o goc tren phai
    if (px + 18 > 240 && py < 95) {
      level++;
      px = 30; py = 180;
    }

    tft.fillScreen(0x1082);
    drawTopBar("Square Platformer", true);

    tft.fillRoundRect(6, 28, 130, 22, 4, skins[sysCfg.skinColorIdx]);
    tft.setTextColor(TFT_BLACK); tft.setTextSize(1);
    tft.setCursor(12, 35); tft.printf("Skin: %s", skinNames[sysCfg.skinColorIdx]);

    tft.setTextColor(TFT_WHITE);
    tft.setCursor(145, 35);
    tft.printf("Man %d | Giu BOOT Le:<- Chan:->", level);

    // San & Bac nhay
    tft.fillRect(0, 208, 320, 32, TFT_DARKGREEN);
    tft.fillRect(80, 150, 80, 10, TFT_BROWN);
    tft.fillRect(180, 110, 90, 10, TFT_BROWN);

    // Co dich
    tft.fillRect(250, 75, 4, 35, TFT_WHITE);
    tft.fillTriangle(254, 75, 274, 83, 254, 91, TFT_RED);

    // Nhan vat hinh vuong theo mau Skin
    uint16_t sc = skins[sysCfg.skinColorIdx];
    tft.fillRect((int)px, (int)py, 18, 18, sc);
    tft.drawRect((int)px, (int)py, 18, 18, TFT_BLACK);
    tft.fillRect((int)px + 4, (int)py + 5, 3, 3, TFT_BLACK);
    tft.fillRect((int)px + 11, (int)py + 5, 3, 3, TFT_BLACK);

    delay(20);
  }
}

// ==========================================
// 10. SNAKE CLASSIC (BOOT 1=TRAI, 2=PHAI)
// ==========================================
void runSnakeClassic() {
  setScreenOrientation(true);
  int sx[64], sy[64];
  int len = 4;
  int dir = 0; // 0: Phai, 1: Xuong, 2: Trai, 3: Len
  for (int i = 0; i < len; i++) { sx[i] = 10 - i; sy[i] = 10; }
  int fx = 18, fy = 10;
  int score = 0;
  bool dead = false;
  unsigned long lastStep = 0;

  while (currentApp == 10) {
    updateInput();
    if (checkHomeButton()) return;

    if (!dead) {
      // Bam 1 lan BOOT re trai, bam dup BOOT re phai
      if (inp.bootClick1) dir = (dir + 3) % 4;
      if (inp.bootClick2) dir = (dir + 1) % 4;

      // Ho tro cham 4 canh man hinh
      if (inp.touching && inp.y > 26) {
        if (inp.y < 70 && dir != 1) dir = 3;
        else if (inp.y > 190 && dir != 3) dir = 1;
        else if (inp.x < 80 && dir != 0) dir = 2;
        else if (inp.x > 240 && dir != 2) dir = 0;
      }

      if (millis() - lastStep > 140) {
        lastStep = millis();
        for (int i = len - 1; i > 0; i--) { sx[i] = sx[i - 1]; sy[i] = sy[i - 1]; }
        if (dir == 0) sx[0]++;
        else if (dir == 1) sy[0]++;
        else if (dir == 2) sx[0]--;
        else if (dir == 3) sy[0]--;

        if (sx[0] < 0 || sx[0] >= 32 || sy[0] < 3 || sy[0] >= 24) dead = true;
        for (int i = 1; i < len; i++) if (sx[0] == sx[i] && sy[0] == sy[i]) dead = true;

        if (sx[0] == fx && sy[0] == fy) {
          if (len < 63) len++;
          score += 10;
          fx = random(1, 30);
          fy = random(4, 22);
        }

        tft.fillScreen(TFT_BLACK);
        drawTopBar("Snake Classic", true);
        tft.setTextColor(TFT_YELLOW); tft.setTextSize(1);
        tft.setCursor(8, 28); tft.printf("Diem: %d | BOOT x1:Trai x2:Phai", score);

        tft.fillRect(fx * 10, fy * 10, 9, 9, TFT_RED);
        for (int i = 0; i < len; i++) {
          tft.fillRect(sx[i] * 10, sy[i] * 10, 9, 9, i == 0 ? TFT_YELLOW : TFT_GREEN);
        }
      }
    } else {
      tft.fillRoundRect(80, 95, 160, 48, 6, 0x2104);
      tft.setTextColor(TFT_RED); tft.setTextSize(2);
      tft.setCursor(104, 103); tft.print("RAN CHET!");
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(102, 126); tft.print("Cham/BOOT choi lai");
      if (inp.tapped && inp.y > 26) {
        len = 4; dir = 0; score = 0; dead = false;
        for (int i = 0; i < len; i++) { sx[i] = 10 - i; sy[i] = 10; }
      }
    }
    delay(15);
  }
}

#endif
