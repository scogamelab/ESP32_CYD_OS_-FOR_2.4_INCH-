#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <TJpg_Decoder.h>
#include <Preferences.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>
#include <FS.h>
#include <LittleFS.h>
#include <SD.h>

#define TFT_BL_PIN 27
#define BOOT_BTN   0
#define TOUCH_CS   33
#define TOUCH_IRQ  36
#define SD_CS      5

#define WIFI_SSID  "FPT DUC"
#define WIFI_PASS  "0935133784"
#define PROXY_HOST "192.168.1.100"
#define PROXY_PORT 8080

TFT_eSPI tft = TFT_eSPI();
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);
Preferences prefs;

struct SysSettings {
  int cursorSize;     // 1: Nho, 2: Vua, 3: Lon
  int cursorSpeed;    // Toc do di chuyen chuot
  int uiTheme;        // 0..3
  int iconSize;       // 0: Tieu chuan, 1: Lon
  bool forceLandscape;// true: Ngang het luon, false: Web doc
  char pin[8];
  int skinColorIdx;
};

SysSettings sysCfg;

int currentApp = -1;
int desktopPage = 0;
bool isLandscape = true;

// Con tro ao & 8 goc theo chieu kim dong ho (0=Phai, 1=Xuong-Phai, ..., 6=Len, 7=Len-Phai)
bool cursorVisible = true;
float curX = 160.0f, curY = 120.0f;
int cursorDir = 0;
const float dirDX[8] = { 1.0f,   0.707f,  0.0f, -0.707f, -1.0f, -0.707f,  0.0f,  0.707f};
const float dirDY[8] = { 0.0f,   0.707f,  1.0f,  0.707f,  0.0f, -0.707f, -1.0f, -0.707f};

// May trang thai nut BOOT (GPIO 0)
static bool prevRawBoot = HIGH;
static unsigned long downAt = 0;
static unsigned long upAt = 0;
static int tapQueue = 0;
static bool isHoldingBoot = false;
static int holdParityCount = 0;

struct InputEvent {
  bool tapped;       // Click chuot trai (BOOT 1 lan) hoac cham man hinh
  int x, y;
  bool touching;
  bool bootClick1;   // Nhan tha nhanh 1 lan
  bool bootClick2;   // Nhan tha nhanh 2 lan (doi 8 goc theo chieu kim dong ho)
  bool bootHolding;  // Dang nhan giu (chay theo huong)
  int holdDir;       // -1: Lan giu le, 1: Lan giu chan, 0: Khong giu
};

InputEvent inp;

uint16_t getBgColor() {
  if (sysCfg.uiTheme == 1) return 0x10A2;
  if (sysCfg.uiTheme == 2) return 0x2008;
  if (sysCfg.uiTheme == 3) return 0x0221;
  return 0x098F;
}

uint16_t getAccentColor() {
  if (sysCfg.uiTheme == 1) return TFT_CYAN;
  if (sysCfg.uiTheme == 2) return TFT_MAGENTA;
  if (sysCfg.uiTheme == 3) return TFT_GREEN;
  return TFT_YELLOW;
}

void loadSettings() {
  prefs.begin("cyd_os", false);
  sysCfg.cursorSize = prefs.getInt("cSize", 2);
  sysCfg.cursorSpeed = prefs.getInt("cSpd", 5);
  sysCfg.uiTheme = prefs.getInt("theme", 0);
  sysCfg.iconSize = prefs.getInt("iSize", 0);
  sysCfg.forceLandscape = prefs.getBool("fLand", false);
  sysCfg.skinColorIdx = prefs.getInt("skin", 0);
  String p = prefs.getString("pin", "1234");
  strncpy(sysCfg.pin, p.c_str(), 7);
  sysCfg.pin[7] = '\0';
}

void saveSettings() {
  prefs.putInt("cSize", sysCfg.cursorSize);
  prefs.putInt("cSpd", sysCfg.cursorSpeed);
  prefs.putInt("theme", sysCfg.uiTheme);
  prefs.putInt("iSize", sysCfg.iconSize);
  prefs.putBool("fLand", sysCfg.forceLandscape);
  prefs.putInt("skin", sysCfg.skinColorIdx);
  prefs.putString("pin", sysCfg.pin);
}

void setScreenOrientation(bool landscape) {
  if (isLandscape == landscape) return;
  isLandscape = landscape;
  tft.setRotation(isLandscape ? 1 : 0);
  int maxW = isLandscape ? 319 : 239;
  int maxH = isLandscape ? 239 : 319;
  curX = constrain(curX, 0.0f, (float)maxW);
  curY = constrain(curY, 0.0f, (float)maxH);
}

bool readTouchMapped(int &sx, int &sy) {
  if (!ts.touched()) return false;
  TS_Point p = ts.getPoint();
  if (p.z < 350) return false;
  int rawX = constrain(p.x, 300, 3800);
  int rawY = constrain(p.y, 300, 3800);
  if (isLandscape) {
    sx = map(rawY, 300, 3800, 0, 320);
    sy = map(rawX, 3800, 300, 0, 240);
  } else {
    sx = map(rawX, 300, 3800, 0, 240);
    sy = map(rawY, 300, 3800, 0, 320);
  }
  return true;
}

void updateInput() {
  inp.tapped = false;
  inp.bootClick1 = false;
  inp.bootClick2 = false;
  inp.touching = false;

  int tx, ty;
  static bool wasTouching = false;
  if (readTouchMapped(tx, ty)) {
    inp.touching = true;
    inp.x = tx;
    inp.y = ty;
    cursorVisible = false;
    if (!wasTouching) {
      inp.tapped = true;
    }
    wasTouching = true;
  } else {
    wasTouching = false;
  }

  bool rawBoot = digitalRead(BOOT_BTN); // LOW = dang nhan, HIGH = nha
  unsigned long now = millis();

  // Phat hien canh xuong (bat dau nhan BOOT)
  if (rawBoot == LOW && prevRawBoot == HIGH) {
    downAt = now;
    isHoldingBoot = false;
    cursorVisible = true;
  }

  // Dang giu BOOT: sau 200ms chuyen sang che do chay con tro theo huong
  if (rawBoot == LOW && prevRawBoot == LOW) {
    if (!isHoldingBoot && (now - downAt >= 200)) {
      isHoldingBoot = true;
      tapQueue = 0;
      holdParityCount++;
    }
    if (isHoldingBoot) {
      int maxW = isLandscape ? 319 : 239;
      int maxH = isLandscape ? 239 : 319;
      float spd = (float)max(2, sysCfg.cursorSpeed);
      curX = constrain(curX + dirDX[cursorDir] * spd, 0.0f, (float)maxW);
      curY = constrain(curY + dirDY[cursorDir] * spd, 0.0f, (float)maxH);
    }
  }

  // Phat hien canh len (tha nut BOOT)
  if (rawBoot == HIGH && prevRawBoot == LOW) {
    unsigned long heldDuration = now - downAt;
    if (!isHoldingBoot && heldDuration < 200 && heldDuration >= 15) {
      // Nhan tha nhanh -> neu da co 1 tap truoc do trong 260ms thi thanh 2 lan (doi 8 goc)
      if (tapQueue == 1 && (now - upAt <= 260)) {
        tapQueue = 0;
        inp.bootClick2 = true;
        cursorDir = (cursorDir + 1) % 8; // Xoay 8 goc theo chieu kim dong ho
        cursorVisible = true;
      } else {
        tapQueue = 1;
        upAt = now;
      }
    }
    isHoldingBoot = false;
  }

  // Neu chi nhan tha nhanh 1 lan va het cua so 260ms -> thuc hien Click chuot tai vi tri con tro
  if (tapQueue == 1 && (now - upAt > 260)) {
    tapQueue = 0;
    inp.bootClick1 = true;
    cursorVisible = true;
    if (!inp.touching) {
      inp.tapped = true;
      inp.x = (int)curX;
      inp.y = (int)curY;
    }
  }

  inp.bootHolding = isHoldingBoot;
  inp.holdDir = isHoldingBoot ? ((holdParityCount % 2 == 1) ? -1 : 1) : 0;
  prevRawBoot = rawBoot;
}

void drawVirtualCursor() {
  if (!cursorVisible) return;
  int cx = (int)curX;
  int cy = (int)curY;
  int r = 4 + sysCfg.cursorSize * 2;
  int tipX = cx + (int)(dirDX[cursorDir] * (r + 8));
  int tipY = cy + (int)(dirDY[cursorDir] * (r + 8));

  tft.fillCircle(cx, cy, r, TFT_WHITE);
  tft.drawCircle(cx, cy, r, TFT_BLACK);
  tft.drawLine(cx, cy, tipX, tipY, TFT_RED);
  tft.fillCircle(tipX, tipY, 3, TFT_YELLOW);
}

void drawTopBar(const char* title, bool showHome = true) {
  int w = isLandscape ? 320 : 240;
  tft.fillRect(0, 0, w, 24, 0x0000);
  tft.drawFastHLine(0, 24, w, getAccentColor());
  tft.setTextColor(TFT_WHITE, 0x0000);
  tft.setTextSize(1);
  tft.setCursor(6, 8);
  tft.print(title);

  tft.setCursor(w - (showHome ? 96 : 56), 8);
  tft.setTextColor(WiFi.status() == WL_CONNECTED ? TFT_GREEN : TFT_RED, 0x0000);
  tft.print(WiFi.status() == WL_CONNECTED ? "WiFi" : "NoNet");

  if (showHome) {
    tft.fillRoundRect(w - 46, 2, 42, 20, 4, TFT_RED);
    tft.setTextColor(TFT_WHITE, TFT_RED);
    tft.setCursor(w - 37, 8);
    tft.print("HOME");
  }
}

bool checkHomeButton() {
  int w = isLandscape ? 320 : 240;
  if (inp.tapped && inp.x >= w - 48 && inp.y <= 25) {
    currentApp = 0;
    setScreenOrientation(true);
    return true;
  }
  return false;
}

bool hitBox(int x, int y, int w, int h) {
  return (inp.tapped && inp.x >= x && inp.x <= x + w && inp.y >= y && inp.y <= y + h);
}

#endif
