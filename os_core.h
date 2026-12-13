#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Preferences.h>

#define TFT_BL_PIN 27
#define SPEAKER_PIN 26
#define BOOT_PIN 0
#define SD_CS_PIN 5
#define XPT2046_CS 33
#define XPT2046_CLK 25
#define XPT2046_MISO 39
#define XPT2046_MOSI 32

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
Preferences prefs;

SPIClass touchSpi = SPIClass(VSPI);
XPT2046_Touchscreen tsVspi(XPT2046_CS);
XPT2046_Touchscreen tsHspi(XPT2046_CS);

struct SysConfig {
    int cursorSize = 1;
    int cursorSpeed = 4;
    int cursorSkin = 0;
    int cursorColor = 0;
    int uiTheme = 0;
    int bgShape = 0;
    bool autoColor2m = false;
    int iconSize = 0;
    char password[8] = "1234";
    char wifiSsid[36] = "FPT DUC";
    char wifiPass[36] = "0935133784";
    char pcIp[20] = "192.168.1.10";
    int brightness = 100;
    bool soundBeep = true;
    bool autoLockOnBoot = false;
    uint8_t screenRot = 1;

    int playerSkin = 0;
    int gdBest[10] = {0};
    int gdDemons = 0;
    int gdSelfCreatedCount = 0;
    int gdTotalAttempts = 0;
    int gdSkinId = 0;
    int gdColPrimary = 0;
    int gdColSecondary = 1;
    uint16_t gdAchievements = 0;
} sysCfg;

bool globalMusicActive = false;
int scrW = 320;
int scrH = 240;
float mouseX = 160.0f, mouseY = 120.0f;

void applyBrightness() {
    int duty = map(constrain(sysCfg.brightness, 20, 100), 0, 100, 0, 255);
    analogWrite(TFT_BL_PIN, duty);
}

void applyScreenRotation(uint8_t rot) {
    sysCfg.screenRot = rot % 4;
    bool isPort = (sysCfg.screenRot == 0 || sysCfg.screenRot == 2);
    scrW = isPort ? 240 : 320;
    scrH = isPort ? 320 : 240;

    tft.setRotation(sysCfg.screenRot);
    tft.fillScreen(TFT_BLACK);
    tsVspi.setRotation(sysCfg.screenRot);
    tsHspi.setRotation(sysCfg.screenRot);

    spr.deleteSprite();
    spr.createSprite(scrW, scrH);
    mouseX = scrW / 2.0f;
    mouseY = scrH / 2.0f;
}

void playUiBeep(int freq = 1400, int durMs = 18) {
    if (!sysCfg.soundBeep || globalMusicActive) return;
    tone(SPEAKER_PIN, freq, durMs);
}

void saveConfig() {
    prefs.begin("cyd_os61", false);
    prefs.putBytes("cfg", &sysCfg, sizeof(SysConfig));
    prefs.end();
}

void loadConfig() {
    prefs.begin("cyd_os61", true);
    if (prefs.isKey("cfg")) prefs.getBytes("cfg", &sysCfg, sizeof(SysConfig));
    prefs.end();
}

int moveDir = 0;
const int dirDX[8] = {0, 1, 1, 1, 0, -1, -1, -1};
const int dirDY[8] = {-1, -1, 0, 1, 1, 1, 0, -1};

bool cursorVisible = true;
bool touchWasDown = false;
unsigned long bootPressTime = 0, lastTapTime = 0, lastSpinStepMs = 0;
int tapCount = 0;
bool bootIsDown = false, bootHoldTriggered = false;
int spinMode = 0;
bool leftClickEvent = false, rawActionJustPressed = false, rawActionHeld = false;

int holdToggleCount = 0;
int currentHoldDir = 0;

int bootMacroEvent = 0;
bool quickFlashlightOn = false;

enum AppID {
    APP_LOCK = 0, APP_DESKTOP, APP_GAMEHUB,
    APP_MUSIC, APP_CASIO, APP_FILES, APP_CLOCK, APP_SETTINGS, APP_SECRET_MENU,
    APP_GD, APP_TAPTAP, APP_CARO, APP_CANGUA, APP_PLAT, APP_FLAPPY, APP_SNAKE, APP_BREAKOUT, APP_SPACE,
    APP_PAINT, APP_RICKROLL, APP_AI, APP_REMOTE, APP_MONITOR2, APP_TASKMGR
};
AppID currentApp = APP_DESKTOP;

bool inRect(int tx, int ty, int rx, int ry, int rw, int rh) {
    return tx >= rx && tx <= rx + rw && ty >= ry && ty <= ry + rh;
}

bool readScreenTouch(int& outX, int& outY) {
    TS_Point p;
    bool touched = false;
    if (tsHspi.touched()) {
        p = tsHspi.getPoint();
        if (p.z > 200 && p.x > 100 && p.x < 4000) touched = true;
    }
    if (!touched && tsVspi.touched()) {
        p = tsVspi.getPoint();
        if (p.z > 200 && p.x > 100 && p.x < 4000) touched = true;
    }
    if (touched) {
        outX = constrain(map(p.x, 220, 3800, 0, scrW), 0, scrW - 1);
        outY = constrain(map(p.y, 240, 3800, 0, scrH), 0, scrH - 1);
    }
    return touched;
}

void updateInput(bool allowCursorMove = true) {
    leftClickEvent = false;
    bootMacroEvent = 0;
    int tx = 0, ty = 0;
    bool touchDown = readScreenTouch(tx, ty);
    bool bootDown = (digitalRead(BOOT_PIN) == LOW);

    rawActionJustPressed = (bootDown && !bootIsDown) || (touchDown && !touchWasDown);
    rawActionHeld = (bootDown || touchDown);

    if (touchDown) {
        cursorVisible = false;
        tapCount = 0;
        spinMode = 0;
        mouseX = (float)tx;
        mouseY = (float)ty;
        if (!touchWasDown) {
            leftClickEvent = true;
            playUiBeep(1500, 15);
        }
    }
    touchWasDown = touchDown;

    if (bootDown && !bootIsDown) {
        cursorVisible = true;
        bootPressTime = millis();
        bootHoldTriggered = false;
        if (tapCount == 1 && (millis() - lastTapTime <= 360)) {
            spinMode = 1;
        } else if (tapCount == 2 && (millis() - lastTapTime <= 360)) {
            spinMode = 2;
        } else {
            spinMode = 0;
        }
    } else if (bootDown && bootIsDown) {
        cursorVisible = true;
        if (millis() - bootPressTime >= 165) {
            if (!bootHoldTriggered) {
                holdToggleCount++;
                currentHoldDir = (holdToggleCount % 2 == 1) ? -1 : 1;
            }
            bootHoldTriggered = true;
            tapCount = 0;

            if (spinMode == 1) {
                if (millis() - lastSpinStepMs >= 95) {
                    lastSpinStepMs = millis();
                    moveDir = (moveDir + 1) % 8;
                    playUiBeep(1100, 10);
                }
            } else if (spinMode == 2) {
                if (millis() - lastSpinStepMs >= 95) {
                    lastSpinStepMs = millis();
                    moveDir = (moveDir + 7) % 8;
                    playUiBeep(850, 10);
                }
            } else if (allowCursorMove) {
                mouseX = constrain(mouseX + dirDX[moveDir] * (float)sysCfg.cursorSpeed, 2.0f, (float)(scrW - 4));
                mouseY = constrain(mouseY + dirDY[moveDir] * (float)sysCfg.cursorSpeed, 2.0f, (float)(scrH - 4));
            }
        }
    } else if (!bootDown && bootIsDown) {
        currentHoldDir = 0;
        if (!bootHoldTriggered && (millis() - bootPressTime >= 20)) {
            tapCount++;
            lastTapTime = millis();
            playUiBeep(800 + tapCount * 80, 10);
            if (tapCount >= 15) {
                bootMacroEvent = 15;
                tapCount = 0;
            }
        }
        bootHoldTriggered = false;
        spinMode = 0;
    }

    if (tapCount > 0 && !bootDown && (millis() - lastTapTime > 380)) {
        if (tapCount == 1) {
            leftClickEvent = true;
        } else if (tapCount == 2) {
            moveDir = (moveDir + 1) % 8;
        } else if (tapCount == 3) {
            moveDir = (moveDir + 7) % 8;
        } else {
            bootMacroEvent = tapCount;
        }
        tapCount = 0;
    }
    bootIsDown = bootDown;
}

void drawCursor() {
    if (!cursorVisible) return;
    int mx = (int)mouseX, my = (int)mouseY;
    int s = (sysCfg.cursorSize == 0) ? 10 : ((sysCfg.cursorSize == 1) ? 14 : 18);
    int w = (sysCfg.cursorSize == 0) ? 7 : ((sysCfg.cursorSize == 1) ? 10 : 13);

    const uint16_t curCols[6] = {TFT_WHITE, TFT_CYAN, TFT_YELLOW, TFT_GREEN, TFT_MAGENTA, TFT_ORANGE};
    uint16_t cCol = curCols[sysCfg.cursorColor % 6];
    uint16_t borderCol = (cCol == TFT_WHITE || cCol == TFT_YELLOW) ? TFT_BLACK : TFT_WHITE;

    if (sysCfg.cursorSkin == 0) {
        spr.fillTriangle(mx, my, mx, my + s, mx + w, my + (s * 2) / 3, cCol);
        spr.drawTriangle(mx, my, mx, my + s, mx + w, my + (s * 2) / 3, borderCol);
    } else if (sysCfg.cursorSkin == 1) {
        int r = s / 2;
        spr.drawCircle(mx, my, r, cCol);
        spr.drawFastHLine(mx - r - 3, my, (r + 3) * 2, cCol);
        spr.drawFastVLine(mx, my - r - 3, (r + 3) * 2, cCol);
        spr.fillCircle(mx, my, 2, TFT_RED);
    } else if (sysCfg.cursorSkin == 2) {
        spr.fillRoundRect(mx - 2, my + 5, w + 3, s - 5, 3, cCol);
        spr.drawRoundRect(mx - 2, my + 5, w + 3, s - 5, 3, borderCol);
        spr.fillRect(mx, my, 3, 7, cCol);
        spr.drawRect(mx, my, 3, 7, borderCol);
    } else {
        spr.fillTriangle(mx, my, mx - w / 2, my + s, mx + w / 2, my + s - 3, cCol);
        spr.drawTriangle(mx, my, mx - w / 2, my + s, mx + w / 2, my + s - 3, borderCol);
    }

    int dist = s + 2;
    if (spinMode > 0) spr.drawCircle(mx, my, dist, TFT_YELLOW);
    spr.fillCircle(mx + dirDX[moveDir] * dist, my + dirDY[moveDir] * dist, 3, TFT_RED);
    spr.drawCircle(mx + dirDX[moveDir] * dist, my + dirDY[moveDir] * dist, 4, TFT_YELLOW);
}

void drawHomeButton() {
    int bx = scrW - 44;
    bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, bx, 2, 40, 20);
    spr.fillRoundRect(bx, 2, 40, 20, 3, hov ? TFT_RED : TFT_MAROON);
    spr.setTextColor(TFT_WHITE, hov ? TFT_RED : TFT_MAROON);
    spr.drawString("HOME", bx + 6, 5, 1);
}
