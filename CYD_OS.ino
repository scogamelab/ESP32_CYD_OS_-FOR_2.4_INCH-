#include "os_core.h"
#include "app_music.h"
#include "os_apps.h"
#include "apps_gamehub.h"
#include "apps_extra.h"
#include "apps_pro.h"

struct AppIcon {
    const char* name;
    AppID id;
    uint16_t color;
};

bool startMenuOpen = false;
unsigned long lastAutoThemeMs = 0;

void drawAppGlyph(AppID id, int ix, int iy, int sz) {
    int cx = ix + sz / 2, cy = iy + sz / 2;
    if (id == APP_GAMEHUB) {
        spr.fillRoundRect(ix + 4, iy + 8, sz - 8, sz - 16, 4, TFT_WHITE);
        spr.fillRect(ix + 7, cy - 1, 5, 2, TFT_BLACK);
        spr.fillRect(ix + 9, cy - 3, 2, 5, TFT_BLACK);
        spr.fillCircle(ix + sz - 9, cy - 1, 2, TFT_RED);
        spr.fillCircle(ix + sz - 12, cy + 2, 2, TFT_BLUE);
    } else if (id == APP_MUSIC) {
        spr.fillCircle(cx - 4, cy + 5, 4, TFT_WHITE);
        spr.fillCircle(cx + 5, cy + 4, 4, TFT_WHITE);
        spr.fillRect(cx - 1, cy - 7, 2, 12, TFT_WHITE);
        spr.fillRect(cx + 8, cy - 8, 2, 12, TFT_WHITE);
        spr.fillRect(cx - 1, cy - 8, 11, 3, TFT_WHITE);
    } else if (id == APP_CASIO) {
        spr.fillRect(ix + 5, iy + 4, sz - 10, 7, 0x9E73);
        for (int r = 0; r < 2; r++)
            for (int c = 0; c < 3; c++)
                spr.fillRect(ix + 6 + c * ((sz - 10) / 3), iy + 14 + r * 7, 5, 4, TFT_LIGHTGREY);
    } else if (id == APP_FILES) {
        spr.fillRect(ix + 5, iy + 7, 11, 4, TFT_ORANGE);
        spr.fillRect(ix + 5, iy + 10, sz - 10, sz - 15, TFT_YELLOW);
    } else if (id == APP_CLOCK) {
        spr.drawCircle(cx, cy, sz / 3, TFT_WHITE);
        spr.drawLine(cx, cy, cx, cy - sz / 4, TFT_YELLOW);
        spr.drawLine(cx, cy, cx + sz / 5, cy, TFT_RED);
    } else if (id == APP_SETTINGS) {
        spr.fillCircle(cx, cy, sz / 3, TFT_WHITE);
        spr.fillCircle(cx, cy, sz / 6, TFT_DARKGREY);
    } else if (id == APP_PAINT) {
        spr.fillCircle(cx - 4, cy - 3, 4, TFT_RED);
        spr.fillCircle(cx + 4, cy - 3, 4, TFT_YELLOW);
        spr.fillCircle(cx, cy + 4, 4, TFT_GREEN);
    } else if (id == APP_RICKROLL) {
        spr.fillCircle(cx, cy - 4, 5, 0xFDB2);
        spr.fillRect(cx - 6, cy + 2, 12, 9, TFT_BLACK);
    } else if (id == APP_AI) {
        spr.drawCircle(cx, cy, sz / 3, TFT_CYAN);
        spr.fillCircle(cx - 3, cy - 2, 2, TFT_WHITE);
        spr.fillCircle(cx + 3, cy - 2, 2, TFT_WHITE);
        spr.drawLine(cx - 3, cy + 4, cx + 3, cy + 4, TFT_YELLOW);
    } else if (id == APP_REMOTE) {
        spr.drawRect(ix + 6, iy + 6, sz - 12, sz - 15, TFT_WHITE);
        spr.drawLine(cx - 4, iy + sz - 6, cx + 4, iy + sz - 6, TFT_CYAN);
    } else if (id == APP_MONITOR2) {
        spr.drawRect(ix + 4, iy + 6, sz - 12, sz - 14, TFT_WHITE);
        spr.drawRect(ix + 10, iy + 10, sz - 12, sz - 14, TFT_CYAN);
    } else if (id == APP_TASKMGR) {
        spr.drawRect(ix + 5, iy + 6, sz - 10, sz - 12, TFT_GREEN);
        spr.drawLine(ix + 7, cy + 2, cx - 2, cy - 3, TFT_GREEN);
        spr.drawLine(cx - 2, cy - 3, cx + 2, cy + 3, TFT_GREEN);
        spr.drawLine(cx + 2, cy + 3, ix + sz - 7, cy - 4, TFT_GREEN);
    }
}

void drawWin11Logo(int x, int y, int s) {
    int half = (s - 2) / 2;
    spr.fillRect(x, y, half, half, 0x05BF);
    spr.fillRect(x + half + 2, y, half, half, 0x05BF);
    spr.fillRect(x, y + half + 2, half, half, 0x05BF);
    spr.fillRect(x + half + 2, y + half + 2, half, half, 0x05BF);
}

void drawDesktopWallpaper() {
    uint16_t paletteBg[6] = {0x0112, 0x0841, 0x280C, 0x0228, 0x3800, 0x3180};
    uint16_t bgCol = paletteBg[sysCfg.uiTheme % 6];
    spr.fillSprite(bgCol);

    int cx = scrW / 2, cy = scrH / 2 - 10;
    if (sysCfg.bgShape == 0) {
        spr.fillCircle(cx, cy, 70, bgCol + 0x0863);
        spr.fillCircle(cx + 16, cy - 10, 48, bgCol + 0x10A5);
        spr.fillCircle(cx - 14, cy + 8, 36, 0x0298);
    } else if (sysCfg.bgShape == 1) {
        for (int x = 0; x < scrW; x += 24) spr.drawFastVLine(x, 0, scrH, bgCol + 0x1082);
        for (int y = 0; y < scrH; y += 24) spr.drawFastHLine(0, y, scrW, bgCol + 0x1082);
    } else if (sysCfg.bgShape == 2) {
        spr.drawCircle(cx, cy, 35, TFT_CYAN);
        spr.drawCircle(cx, cy, 65, TFT_MAGENTA);
        spr.drawCircle(cx, cy, 95, TFT_BLUE);
    } else if (sysCfg.bgShape == 3) {
        for (int x = 0; x < scrW; x += 6) {
            int y1 = cy + (int)(sin(x * 0.04f) * 35);
            int y2 = cy + (int)(cos(x * 0.04f) * 35);
            spr.fillCircle(x, y1, 2, TFT_CYAN);
            spr.fillCircle(x, y2, 2, TFT_YELLOW);
        }
    }
}

void runDesktop() {
    drawDesktopWallpaper();

    static const AppIcon deskShortcuts[4] = {
        {"GameHub", APP_GAMEHUB, TFT_ORANGE},
        {"FileC++", APP_FILES,   TFT_GOLD},
        {"TroLyAI", APP_AI,      0x4010},
        {"Remote",  APP_REMOTE,  TFT_BLUE}
    };
    for (int i = 0; i < 4; i++) {
        int dx = 12, dy = 10 + i * 49;
        bool hovD = !startMenuOpen && inRect((int)mouseX, (int)mouseY, dx - 2, dy - 2, 40, 45);
        if (cursorVisible && hovD) spr.drawRoundRect(dx - 2, dy - 2, 40, 45, 4, TFT_CYAN);
        spr.fillRoundRect(dx + 5, dy, 26, 26, 6, deskShortcuts[i].color);
        drawAppGlyph(deskShortcuts[i].id, dx + 5, dy, 26);
        spr.setTextColor(TFT_WHITE, TFT_BLACK);
        spr.setTextDatum(MC_DATUM);
        spr.drawString(deskShortcuts[i].name, dx + 18, dy + 33, 1);
        spr.setTextDatum(TL_DATUM);
        if (leftClickEvent && hovD) {
            currentApp = deskShortcuts[i].id;
            if (currentApp == APP_FILES) { fileMode = 0; scanFiles(); }
            return;
        }
    }

    if (startMenuOpen) {
        int smW = 212, smH = 178;
        int smX = (scrW - smW) / 2, smY = (scrH - 28 - smH) / 2;
        spr.fillRoundRect(smX, smY, smW, smH, 8, 0x18E3);
        spr.drawRoundRect(smX, smY, smW, smH, 8, 0x4A69);

        spr.setTextColor(TFT_WHITE, 0x18E3);
        spr.drawString("Ung dung da ghim", smX + 10, smY + 8, 1);

        static const AppIcon startApps[12] = {
            {"GameHub", APP_GAMEHUB,  TFT_ORANGE},
            {"Nhac",    APP_MUSIC,    TFT_MAGENTA},
            {"FileC++", APP_FILES,    TFT_GOLD},
            {"Casio",   APP_CASIO,    0x2945},
            {"TroLyAI", APP_AI,       0x4010},
            {"Remote",  APP_REMOTE,   TFT_BLUE},
            {"ManHinh2",APP_MONITOR2, 0x0339},
            {"DongHo",  APP_CLOCK,    TFT_NAVY},
            {"TaskMgr", APP_TASKMGR,  0x2104},
            {"VeTranh", APP_PAINT,    TFT_WHITE},
            {"Rickroll",APP_RICKROLL, TFT_RED},
            {"CaiDat",  APP_SETTINGS, TFT_DARKGREY}
        };

        for (int idx = 0; idx < 12; idx++) {
            int col = idx % 4;
            int row = idx / 4;
            int ix = smX + 14 + col * 48;
            int iy = smY + 24 + row * 42;
            AppIcon item = startApps[idx];

            bool hovItem = inRect((int)mouseX, (int)mouseY, ix - 4, iy - 1, 42, 39);
            if (hovItem) spr.fillRoundRect(ix - 4, iy - 1, 42, 39, 4, 0x31A6);

            spr.fillRoundRect(ix + 5, iy, 24, 24, 6, item.color);
            drawAppGlyph(item.id, ix + 5, iy, 24);

            spr.setTextColor(TFT_WHITE, hovItem ? 0x31A6 : 0x18E3);
            spr.setTextDatum(MC_DATUM);
            spr.drawString(item.name, ix + 17, iy + 31, 1);
            spr.setTextDatum(TL_DATUM);

            if (leftClickEvent && hovItem) {
                startMenuOpen = false;
                currentApp = item.id;
                if (currentApp == APP_FILES) { fileMode = 0; scanFiles(); }
                if (currentApp == APP_SETTINGS) mainSetSub = 0;
                return;
            }
        }

        spr.fillRect(smX + 1, smY + smH - 24, smW - 2, 23, 0x1082);
        spr.setTextColor(TFT_LIGHTGREY, 0x1082);
        spr.drawString("CYD OS v6.0", smX + 10, smY + smH - 16, 1);

        bool hovPower = inRect((int)mouseX, (int)mouseY, smX + smW - 52, smY + smH - 21, 46, 18);
        spr.fillRoundRect(smX + smW - 52, smY + smH - 21, 46, 18, 4, hovPower ? TFT_RED : TFT_MAROON);
        spr.setTextColor(TFT_WHITE, hovPower ? TFT_RED : TFT_MAROON);
        spr.drawString("Khoa", smX + smW - 41, smY + smH - 16, 1);
        if (leftClickEvent && hovPower) { startMenuOpen = false; currentApp = APP_LOCK; return; }
    }

    int tbY = scrH - 28;
    spr.fillRect(0, tbY, scrW, 28, 0x10A2);
    spr.drawFastHLine(0, tbY, scrW, 0x31A6);

    int tbStartX = (scrW == 320) ? 68 : 24;
    bool hovStart = inRect((int)mouseX, (int)mouseY, tbStartX, tbY + 3, 22, 22);
    if (hovStart || startMenuOpen) spr.fillRoundRect(tbStartX, tbY + 3, 22, 22, 4, 0x31A6);
    drawWin11Logo(tbStartX + 4, tbY + 7, 14);
    if (leftClickEvent && hovStart) { startMenuOpen = !startMenuOpen; return; }

    static const AppIcon pinned[4] = {
        {"GameHub", APP_GAMEHUB, TFT_ORANGE},
        {"Nhac",    APP_MUSIC,   TFT_MAGENTA},
        {"File",    APP_FILES,   TFT_GOLD},
        {"CaiDat",  APP_SETTINGS,TFT_DARKGREY}
    };
    for (int i = 0; i < 4; i++) {
        int px = tbStartX + 28 + i * 26;
        bool hovP = inRect((int)mouseX, (int)mouseY, px, tbY + 3, 22, 22);
        if (hovP) spr.fillRoundRect(px, tbY + 3, 22, 22, 4, 0x31A6);
        spr.fillRoundRect(px + 2, tbY + 5, 18, 18, 4, pinned[i].color);
        drawAppGlyph(pinned[i].id, px + 2, tbY + 5, 18);
        if (leftClickEvent && hovP) {
            startMenuOpen = false;
            currentApp = pinned[i].id;
            if (currentApp == APP_FILES) { fileMode = 0; scanFiles(); }
            if (currentApp == APP_SETTINGS) mainSetSub = 0;
            return;
        }
    }

    bool wifiOk = (WiFi.status() == WL_CONNECTED);
    spr.setTextColor(wifiOk ? TFT_GREEN : TFT_ORANGE, 0x10A2);
    spr.drawString(wifiOk ? "WiFi" : "NoNet", scrW - 86, tbY + 10, 1);

    struct tm ti;
    char tStr[16] = "09:30";
    if (getLocalTime(&ti, 5)) snprintf(tStr, sizeof(tStr), "%02d:%02d", ti.tm_hour, ti.tm_min);
    spr.setTextColor(TFT_WHITE, 0x10A2);
spr.drawString(tStr, scrW - 42, tbY + 10, 1);
if (leftClickEvent && startMenuOpen && !inRect((int)mouseX, (int)mouseY, (scrW - 212) / 2, (scrH - 28 - 178) / 2, 212, 178)) {
startMenuOpen = false;
}
drawCursor();
spr.pushSprite(0, 0);
}
void setup() {
pinMode(BOOT_PIN, INPUT_PULLUP);
loadConfig();
currentApp = sysCfg.autoLockOnBoot ? APP_LOCK : APP_DESKTOP;
pinMode(TFT_BL_PIN, OUTPUT);
applyBrightness();
tft.init(); tft.fillScreen(TFT_BLACK);
spr.setColorDepth(8);
touchSpi.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
tsVspi.begin(touchSpi);
tsHspi.begin(tft.getSPIinstance());
applyScreenRotation(sysCfg.screenRot);
initStorageAndSamples();
WiFi.begin(sysCfg.wifiSsid, sysCfg.wifiPass);
configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
}
void loop() {
tickMusicBackground();
if (sysCfg.autoColor2m && (millis() - lastAutoThemeMs >= 120000)) {
lastAutoThemeMs = millis();
sysCfg.uiTheme = (sysCfg.uiTheme + 1) % 6;
}
bool inActiveGame = (currentApp == APP_GD && (gdScreen == 1 || gdScreen == 5)) ||
(currentApp == APP_TAPTAP && ttdRun8) ||
(currentApp == APP_FLAPPY && fbPlaying) ||
(currentApp == APP_PLAT && platPlaying) ||
(currentApp == APP_SNAKE && snkPlaying) ||
(currentApp == APP_BREAKOUT && brkPlaying) ||
(currentApp == APP_SPACE && spcPlaying);
updateInput(!inActiveGame);
if (bootMacroEvent == 4) {
if (currentApp != APP_DESKTOP) { currentApp = APP_DESKTOP; startMenuOpen = true; }
else startMenuOpen = !startMenuOpen;
} else if (bootMacroEvent == 5) {
currentApp = APP_GD; gdScreen = 0;
} else if (bootMacroEvent == 6) {
currentApp = APP_GAMEHUB;
} else if (bootMacroEvent == 7) {
quickFlashlightOn = !quickFlashlightOn;
} else if (bootMacroEvent == 8) {
currentApp = APP_LOCK;
} else if (bootMacroEvent == 10) {
uint8_t nextR = (sysCfg.screenRot == 1) ? 3 : ((sysCfg.screenRot == 3) ? 0 : ((sysCfg.screenRot == 0) ? 2 : 1));
applyScreenRotation(nextR); saveConfig();
} else if (bootMacroEvent == 15) {
currentApp = APP_SECRET_MENU; secretSub = 0;
}
if (quickFlashlightOn) {
delay(12); return;
}
if (currentApp == APP_LOCK) runLockScreen();
else if (currentApp == APP_DESKTOP) runDesktop();
else if (currentApp == APP_GAMEHUB) runGameHubApp();
else if (currentApp == APP_MUSIC) runMusicApp();
else if (currentApp == APP_CASIO) runCasioApp();
else if (currentApp == APP_FILES) runFilesApp();
else if (currentApp == APP_CLOCK) runClockAndTorchApp();
else if (currentApp == APP_SETTINGS) runSettingsApp();
else if (currentApp == APP_SECRET_MENU) runSecretMenuApp();
else if (currentApp == APP_GD) runGeometryDash();
else if (currentApp == APP_TAPTAP) runTapTapDash();
else if (currentApp == APP_CARO) runCaroGame();
else if (currentApp == APP_CANGUA) runCaNguaGame();
else if (currentApp == APP_PLAT) runSquarePlatformer();
else if (currentApp == APP_FLAPPY) runFlappyBird();
else if (currentApp == APP_SNAKE) runSnakeGame();
else if (currentApp == APP_BREAKOUT) runBreakoutGame();
else if (currentApp == APP_SPACE) runSpaceShooter();
else if (currentApp == APP_PAINT) runPaintApp();
else if (currentApp == APP_RICKROLL) runRickrollApp();
else if (currentApp == APP_AI) runAiApp();
else if (currentApp == APP_REMOTE) runRemotePcApp();
else if (currentApp == APP_MONITOR2) runSecondMonitorApp();
else if (currentApp == APP_TASKMGR) runTaskManagerApp();
delay(12);
}
