#pragma once
#include "os_core.h"

// 1. FLAPPY BIRD
bool fbPlaying = false;
float fbY = 120, fbVy = 0;
int fbPipeX = 320, fbGapY = 110, fbScore = 0, fbBest = 0;

void runFlappyBird() {
    if (!fbPlaying) {
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
            if (inRect(mx, my, 95, 145, 130, 38)) {
                fbPlaying = true; fbY = 110; fbVy = -4.5f; fbPipeX = 320; fbGapY = random(65, 165); fbScore = 0;
            }
        }
        spr.fillSprite(0x5E5F);
        spr.fillRect(0, 0, 320, 24, TFT_NAVY);
        spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("FLAPPY BIRD CYD", 10, 4, 2);
        drawHomeButton();
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(TFT_WHITE, 0x5E5F); spr.drawString("FLAPPY BIRD", 160, 72, 4);
        spr.setTextColor(TFT_YELLOW, 0x5E5F); spr.drawString("Ky luc: " + String(fbBest), 160, 110, 2);
        spr.setTextDatum(TL_DATUM);
        spr.fillRoundRect(95, 145, 130, 38, 6, TFT_DARKGREEN);
        spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("BAY NGAY", 125, 156, 2);
        drawCursor(); spr.pushSprite(0, 0); return;
    }
    if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { fbPlaying = false; return; }
    if (rawActionJustPressed) fbVy = -5.6f;
    fbVy += 0.35f; fbY += fbVy; fbPipeX -= 3;
    if (fbPipeX < -36) { fbPipeX = 320; fbGapY = random(65, 165); fbScore++; if (fbScore > fbBest) fbBest = fbScore; }

    spr.fillSprite(0x5E5F);
    spr.fillRect(0, 222, 320, 18, TFT_DARKGREEN);
    int gapH = 68;
    spr.fillRect(fbPipeX, 24, 34, fbGapY - gapH / 2 - 24, TFT_GREEN);
    spr.fillRect(fbPipeX, fbGapY + gapH / 2, 34, 222 - (fbGapY + gapH / 2), TFT_GREEN);
    spr.fillCircle(70, (int)fbY, 9, TFT_YELLOW);
    spr.drawCircle(70, (int)fbY, 9, TFT_BLACK);

    bool hitPipe = (78 > fbPipeX && 62 < fbPipeX + 34) && (fbY - 8 < fbGapY - gapH / 2 || fbY + 8 > fbGapY + gapH / 2);
    if (hitPipe || fbY > 214 || fbY < 26) { delay(300); fbPlaying = false; }
    spr.setTextColor(TFT_WHITE, 0x5E5F); spr.drawString("Diem: " + String(fbScore), 10, 6, 2);
    spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("EXIT", 282, 5, 1);
    spr.pushSprite(0, 0);
}

// 2. SQUARE PLATFORMER (CO SKIN + LE TRAI / CHAN PHAI)
bool platPlaying = false;
float platX = 20, platY = 180, platVy = 0;
bool platGrounded = false;
int platStage = 0;
const uint16_t skinColors[6] = {TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA, TFT_WHITE, TFT_ORANGE};

void resetPlatStage() { platX = 16; platY = 180; platVy = 0; platGrounded = true; }

void runSquarePlatformer() {
    if (!platPlaying) {
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
            if (inRect(mx, my, 95, 110, 130, 32)) { sysCfg.playerSkin = (sysCfg.playerSkin + 1) % 6; saveConfig(); }
            else if (inRect(mx, my, 95, 152, 130, 38)) { platPlaying = true; resetPlatStage(); holdToggleCount = 0; }
        }
        spr.fillSprite(0x18E3);
        spr.fillRect(0, 0, 320, 24, TFT_NAVY);
        spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("SQUARE PLATFORMER", 10, 4, 2);
        drawHomeButton();
        spr.fillRect(144, 48, 32, 32, skinColors[sysCfg.playerSkin]);
        spr.drawRect(144, 48, 32, 32, TFT_BLACK);
        spr.fillRoundRect(95, 110, 130, 32, 5, TFT_BLUE);
        spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.setTextDatum(MC_DATUM);
        spr.drawString("DOI SKIN MAU", 160, 126, 2);
        spr.fillRoundRect(95, 152, 130, 38, 6, TFT_DARKGREEN);
        spr.drawString("VAO MAN " + String(platStage + 1), 160, 171, 2);
        spr.setTextDatum(TL_DATUM);
        spr.setTextColor(TFT_YELLOW, 0x18E3);
        spr.drawString("Giu BOOT lan le: Trai | Lan chan: Phai | Bam: Nhay", 12, 212, 1);
        drawCursor(); spr.pushSprite(0, 0); return;
    }
    if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { platPlaying = false; return; }
    if (rawActionJustPressed && platGrounded) { platVy = -8.5f; platGrounded = false; }

    int moveH = currentHoldDir;
    if (touchWasDown) moveH = (mouseX < 160) ? -1 : 1;
    platX = constrain(platX + moveH * 3.0f, 4.0f, 298.0f);
    platVy += 0.48f; platY += platVy; platGrounded = false;

    struct Block { int x, y, w, h; };
    Block blocks[5] = {{0, 210, 110, 30}, {135, 190, 90, 14}, {245, 165, 75, 14}, {130, 125, 85, 14}, {20, 95, 95, 14}};
    for (int i = 0; i < 5; i++) {
        if (platX + 16 > blocks[i].x && platX < blocks[i].x + blocks[i].w &&
            platY + 16 >= blocks[i].y && platY + 16 <= blocks[i].y + 14 && platVy >= 0) {
            platY = blocks[i].y - 16; platVy = 0; platGrounded = true;
        }
    }
    if (platY > 235) resetPlatStage();
    if (platX < 55 && platY < 96) { platStage = (platStage + 1) % 5; resetPlatStage(); }

    spr.fillSprite(0x10A2);
    spr.fillRect(0, 232, 320, 8, TFT_RED);
    for (int i = 0; i < 5; i++) spr.fillRect(blocks[i].x, blocks[i].y, blocks[i].w, blocks[i].h, 0x8410);
    spr.fillTriangle(39, 71, 39, 83, 54, 77, TFT_YELLOW);

    int nextDir = ((holdToggleCount + 1) % 2 == 1) ? -1 : 1;
    spr.fillRect((int)platX, (int)platY, 16, 16, skinColors[sysCfg.playerSkin]);
    spr.setTextColor(TFT_YELLOW, 0x10A2);
    spr.drawString(nextDir == -1 ? "<-" : "->", (int)platX + 2, (int)platY - 12, 1);
    spr.setTextColor(TFT_WHITE, 0x10A2);
    spr.drawString("Man: " + String(platStage + 1) + " | Ke tiep: " + (nextDir == -1 ? "TRAI" : "PHAI"), 8, 6, 1);
    spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("EXIT", 282, 5, 1);
    spr.pushSprite(0, 0);
}

// 3. SNAKE CLASSIC
bool snkPlaying = false;
int snkX[80], snkY[80], snkLen = 5, snkDir = 1, foodX = 160, foodY = 120, snkScore = 0;
unsigned long lastSnkStep = 0;

void initSnake() {
    snkLen = 5; snkDir = 1; snkScore = 0;
    for (int i = 0; i < snkLen; i++) { snkX[i] = 100 - i * 10; snkY[i] = 120; }
    foodX = random(2, 30) * 10; foodY = random(4, 22) * 10; snkPlaying = true;
}

void runSnakeGame() {
    if (!snkPlaying) {
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
            if (inRect(mx, my, 95, 145, 130, 38)) { initSnake(); return; }
        }
        spr.fillSprite(0x0320);
        spr.fillRect(0, 0, 320, 24, TFT_DARKGREEN);
        spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("SNAKE CLASSIC", 10, 4, 2);
        drawHomeButton();
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(TFT_GREEN, 0x0320); spr.drawString("RAN SAN MOI", 160, 75, 4);
        spr.setTextColor(TFT_YELLOW, 0x0320); spr.drawString("1x BOOT: Re Trai | 2x BOOT: Re Phai", 160, 112, 1);
        spr.setTextDatum(TL_DATUM);
        spr.fillRoundRect(95, 145, 130, 38, 6, TFT_ORANGE);
        spr.setTextColor(TFT_BLACK, TFT_ORANGE); spr.drawString("BAT DAU", 128, 156, 2);
        drawCursor(); spr.pushSprite(0, 0); return;
    }
    if (leftClickEvent) {
        if (inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { snkPlaying = false; return; }
        snkDir = (snkDir + 3) % 4;
    }
    static int lastSnkMoveDir = moveDir;
    if (moveDir != lastSnkMoveDir) { lastSnkMoveDir = moveDir; snkDir = (snkDir + 2) % 4; }

    if (millis() - lastSnkStep > 120) {
        lastSnkStep = millis();
        for (int i = snkLen - 1; i > 0; i--) { snkX[i] = snkX[i - 1]; snkY[i] = snkY[i - 1]; }
        if (snkDir == 0) snkY[0] -= 10; else if (snkDir == 1) snkX[0] += 10;
        else if (snkDir == 2) snkY[0] += 10; else snkX[0] -= 10;
        if (snkX[0] < 0) snkX[0] = 310; if (snkX[0] > 310) snkX[0] = 0;
        if (snkY[0] < 30) snkY[0] = 230; if (snkY[0] > 230) snkY[0] = 30;
        if (snkX[0] == foodX && snkY[0] == foodY) {
            if (snkLen < 78) snkLen++;
            snkScore += 10; foodX = random(1, 31) * 10; foodY = random(4, 23) * 10;
        }
        for (int i = 1; i < snkLen; i++) if (snkX[0] == snkX[i] && snkY[0] == snkY[i]) { snkPlaying = false; return; }
    }
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(foodX, foodY, 9, 9, TFT_RED);
    for (int i = 0; i < snkLen; i++) spr.fillRect(snkX[i], snkY[i], 9, 9, i == 0 ? TFT_YELLOW : TFT_GREEN);
    spr.setTextColor(TFT_WHITE, TFT_BLACK); spr.drawString("Diem: " + String(snkScore), 10, 6, 2);
    spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("EXIT", 282, 5, 1);
    spr.pushSprite(0, 0);
}

// 4. BREAKOUT
bool brkPlaying = false;
float brkPadX = 130, brkBx = 160, brkBy = 180, brkVx = 2.8f, brkVy = -2.8f;
bool bricks[4][8];

void initBreakout() {
    brkPadX = 130; brkBx = 160; brkBy = 180; brkVx = 2.8f; brkVy = -2.8f;
    for (int r = 0; r < 4; r++) for (int c = 0; c < 8; c++) bricks[r][c] = true;
    brkPlaying = true;
}

void runBreakoutGame() {
    if (!brkPlaying) {
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
            if (inRect(mx, my, 95, 145, 130, 38)) { initBreakout(); return; }
        }
        spr.fillSprite(0x2008);
        spr.fillRect(0, 0, 320, 24, TFT_MAROON);
        spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("BREAKOUT CYD", 10, 4, 2);
        drawHomeButton();
        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(TFT_CYAN, 0x2008); spr.drawString("HUNG BONG PHA GACH", 160, 80, 2);
        spr.setTextDatum(TL_DATUM);
        spr.fillRoundRect(95, 145, 130, 38, 6, TFT_DARKGREEN);
        spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("CHOI NGAY", 122, 156, 2);
        drawCursor(); spr.pushSprite(0, 0); return;
    }
if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { brkPlaying = false; return; }
if (touchWasDown) brkPadX = constrain(mouseX - 30.0f, 2.0f, 258.0f);
else brkPadX = constrain(brkPadX + currentHoldDir * 5.0f, 2.0f, 258.0f);
brkBx += brkVx; brkBy += brkVy;
if (brkBx <= 4 || brkBx >= 312) brkVx = -brkVx;
if (brkBy <= 28) brkVy = -brkVy;
if (brkBy >= 214 && brkBy <= 224 && brkBx >= brkPadX && brkBx <= brkPadX + 60) brkVy = -abs(brkVy);
if (brkBy > 238) { brkPlaying = false; return; }
spr.fillSprite(TFT_BLACK);
uint16_t rowCols[4] = {TFT_RED, TFT_ORANGE, TFT_YELLOW, TFT_GREEN};
bool anyLeft = false;
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 8; c++) {
if (!bricks[r][c]) continue;
anyLeft = true;
int gx = 4 + c * 39, gy = 32 + r * 16;
if (brkBx + 4 > gx && brkBx - 4 < gx + 36 && brkBy + 4 > gy && brkBy - 4 < gy + 12) {
bricks[r][c] = false; brkVy = -brkVy;
} else spr.fillRect(gx, gy, 36, 12, rowCols[r]);
}
}
if (!anyLeft) initBreakout();
spr.fillRoundRect((int)brkPadX, 220, 60, 8, 3, TFT_CYAN);
spr.fillCircle((int)brkBx, (int)brkBy, 5, TFT_WHITE);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("EXIT", 282, 5, 1);
spr.pushSprite(0, 0);
}
// 5. SPACE SHOOTER
bool spcPlaying = false;
float spcShipX = 150;
int spcBulX = -10, spcBulY = -10, spcEnX = 150, spcEnY = 30, spcScore = 0;
void runSpaceShooter() {
if (!spcPlaying) {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 95, 145, 130, 38)) { spcPlaying = true; spcShipX = 150; spcEnY = 30; spcScore = 0; }
}
spr.fillSprite(0x0008);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("SPACE SHOOTER", 10, 4, 2);
drawHomeButton();
spr.setTextDatum(MC_DATUM);
spr.setTextColor(TFT_YELLOW, 0x0008); spr.drawString("CHIEN CO VU TRU", 160, 80, 2);
spr.setTextDatum(TL_DATUM);
spr.fillRoundRect(95, 145, 130, 38, 6, TFT_BLUE);
spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.drawString("XUAT KICH", 122, 156, 2);
drawCursor(); spr.pushSprite(0, 0); return;
}
if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { spcPlaying = false; return; }
if (touchWasDown) spcShipX = constrain(mouseX - 12.0f, 6.0f, 290.0f);
else spcShipX = constrain(spcShipX + currentHoldDir * 4.5f, 6.0f, 290.0f);
if (spcBulY < 24) { spcBulX = (int)spcShipX + 11; spcBulY = 200; }
spcBulY -= 9; spcEnY += 2 + (spcScore / 50);
if (abs(spcBulX - (spcEnX + 12)) < 16 && abs(spcBulY - (spcEnY + 10)) < 14) {
spcScore += 10; spcEnY = 26; spcEnX = random(20, 280); spcBulY = -10;
}
if (spcEnY > 215) { spcPlaying = false; return; }
spr.fillSprite(TFT_BLACK);
int sx = (int)spcShipX;
spr.fillTriangle(sx + 12, 202, sx, 226, sx + 24, 226, TFT_CYAN);
spr.fillRect(spcBulX, spcBulY, 3, 10, TFT_YELLOW);
spr.fillRoundRect(spcEnX, spcEnY, 24, 18, 4, TFT_RED);
spr.setTextColor(TFT_WHITE, TFT_BLACK); spr.drawString("Diem: " + String(spcScore), 10, 6, 2);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("EXIT", 282, 5, 1);
spr.pushSprite(0, 0);
}
