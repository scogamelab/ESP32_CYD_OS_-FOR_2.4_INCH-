#pragma once
#include <LittleFS.h>
#include "os_core.h"

// ================= DU LIEU VAT THE & MAP GEOMETRY DASH =================
enum GDObjectType {
    OBJ_NONE = 0,
    OBJ_BLOCK = 1,     // Khoi vuong nhay len duoc
    OBJ_SPIKE = 2,     // Gai nhon
    OBJ_PAD = 3,       // Be nhay cao vang
    OBJ_TRAP = 4,      // Bay gai an bat len khi lai gan
    OBJ_DECO = 5,      // Dam may / bui cay trang tri
    OBJ_STARTPOS = 6,  // Co diem xuat phat test
    OBJ_COLOR = 7,     // Color Trigger doi mau nen
    OBJ_SPEED = 8      // Speed Portal (0.5x, 1x, 2x, 3x, 4x)
};

struct GDObject {
    uint8_t type;
    uint16_t gx; // Toa do luoi X (moi o = 16px)
    uint8_t gy;  // Toa do luoi Y (0..11, mat dat la 11)
    uint8_t param; // Speed: 0=0.5x, 1=1x, 2=2x, 3=3x, 4=4x | Color: 0..5
};

#define MAX_GD_OBJS 140
GDObject gdObjs[MAX_GD_OBJS];
int gdObjCount = 0;

// Trang thai man hinh GD:
// 0: Menu Chinh, 1: Dang Choi, 2: Skin & Thanh Tuu, 3: Menu My Levels, 4: Level Editor, 5: Mini-game Ca Map
int gdScreen = 0;
int gdLevel = 0;
bool gdNoclip = false;
bool gdIsCustomLevel = false;
bool gdIsPlaytest = false;
String gdActiveCustomFile = "";

// Trang thai vat ly nhan vat
float gdPx = 0, gdPy = 176, gdVy = 0;
bool gdGrounded = true;
int gdAtt = 1;
float gdSpeedMult = 1.0f;
uint16_t gdBgColor = 0x019F;
float gdTrailX[12], gdTrailY[12];

// Trang thai Bossfight (Man 10 & Custom Boss)
bool gdHasBoss = false;
float bossY = 90, bossVy = 1.5f;
int bossShotX = -20, bossShotY = 160;

// Bang mau Skin & Thanh Tuu
const uint16_t gdPalette[8] = {TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA, TFT_RED, TFT_WHITE, TFT_ORANGE, 0x781F};
const char* gdAchNames[10] = {
    "1. Khoi hanh (Beat Lv1)",
    "2. Vuot qua thu thach (Beat Lv4)",
    "3. Diet quy (Beat 1 Demon)",
    "4. Chinh phuc Boss (Beat Lv10)",
    "5. Nha kien tao (Verify 1 map)",
    "6. Kien truc su (Verify 10 map)",
    "7. Bac thay Editor (Verify 20 map)",
    "8. Toc do anh sang (Cham 4x)",
    "9. Kien tri (100 Attempts)",
    "10. Huyen thoai (Mo Ca Map!)"
};

void unlockGDAchievement(int idx) {
    if (idx < 0 || idx >= 10) return;
    if (!(sysCfg.gdAchievements & (1 << idx))) {
        sysCfg.gdAchievements |= (1 << idx);
        saveConfig();
        playUiBeep(2000, 60);
    }
}

bool isAllMainBeaten() {
    for (int i = 0; i < 10; i++) if (sysCfg.gdBest[i] < 100) return false;
    return true;
}

// Ve Skin nhan vat chi tiet (8 kieu hoa van hinh hoc)
void drawDetailedCube(TFT_eSprite& target, int x, int y, int sz, int skinId, uint16_t c1, uint16_t c2) {
    target.fillRect(x, y, sz, sz, c1);
    target.drawRect(x, y, sz, sz, TFT_BLACK);

    if (skinId == 0) { // Classic Smiley
        target.fillRect(x + 3, y + 4, 3, 3, c2);
        target.fillRect(x + sz - 6, y + 4, 3, 3, c2);
        target.fillRect(x + 3, y + sz - 5, sz - 6, 2, c2);
    } else if (skinId == 1) { // Creeper Face
        target.fillRect(x + 3, y + 3, 4, 4, TFT_BLACK);
        target.fillRect(x + sz - 7, y + 3, 4, 4, TFT_BLACK);
        target.fillRect(x + 6, y + 7, 4, 4, TFT_BLACK);
        target.fillRect(x + 4, y + 10, 8, 4, TFT_BLACK);
    } else if (skinId == 2) { // Ninja Headband
        target.fillRect(x, y + 3, sz, 4, TFT_RED);
        target.fillRect(x + 3, y + 4, 3, 2, TFT_WHITE);
        target.fillRect(x + sz - 6, y + 4, 3, 2, TFT_WHITE);
    } else if (skinId == 3) { // Cyber Visor
        target.fillRect(x + 2, y + 4, sz - 4, 4, c2);
        target.drawRect(x + 2, y + 2, sz - 4, sz - 4, c2);
    } else if (skinId == 4) { // King Crown
        target.fillTriangle(x + 2, y + 5, x + 5, y + 1, x + 8, y + 5, TFT_YELLOW);
        target.fillTriangle(x + 8, y + 5, x + 11, y + 1, x + 14, y + 5, TFT_YELLOW);
        target.fillRect(x + 4, y + 8, 3, 3, c2);
        target.fillRect(x + sz - 7, y + 8, 3, 3, c2);
    } else if (skinId == 5) { // Demon Horns
        target.fillTriangle(x + 1, y + 4, x + 3, y, x + 5, y + 4, TFT_RED);
        target.fillTriangle(x + sz - 5, y + 4, x + sz - 3, y, x + sz - 1, y + 4, TFT_RED);
        target.fillRect(x + 3, y + 6, 4, 3, TFT_YELLOW);
        target.fillRect(x + sz - 7, y + 6, 4, 3, TFT_YELLOW);
    } else if (skinId == 6) { // Cat Ears
        target.fillTriangle(x + 1, y + 4, x + 3, y, x + 6, y + 4, c2);
        target.fillTriangle(x + sz - 6, y + 4, x + sz - 3, y, x + sz - 1, y + 4, c2);
        target.fillCircle(x + 5, y + 8, 2, TFT_BLACK);
        target.fillCircle(x + sz - 5, y + 8, 2, TFT_BLACK);
    } else { // Matrix Core
        target.drawRect(x + 3, y + 3, sz - 6, sz - 6, c2);
        target.fillRect(x + 6, y + 6, sz - 12, sz - 12, c2);
    }
}

// Ve Emoji do kho cho 10 man chinh
void drawDifficultyEmoji(int cx, int cy, int lv) {
    uint16_t faceCol = TFT_BLUE;
    if (lv == 0) faceCol = TFT_CYAN;
    else if (lv <= 2) faceCol = TFT_GREEN;
    else if (lv <= 4) faceCol = TFT_YELLOW;
    else if (lv == 5) faceCol = TFT_ORANGE;
    else if (lv == 6) faceCol = TFT_MAGENTA;
    else faceCol = TFT_RED; // Demon

    spr.fillCircle(cx, cy, 14, faceCol);
    spr.drawCircle(cx, cy, 14, TFT_BLACK);

    // Sung quy neu la man Demon (lv >= 7)
    if (lv >= 7) {
        spr.fillTriangle(cx - 12, cy - 8, cx - 16, cy - 18, cx - 5, cy - 12, TFT_MAROON);
        spr.fillTriangle(cx + 12, cy - 8, cx + 16, cy - 18, cx + 5, cy - 12, TFT_MAROON);
    }

    // Mat & Mieng theo cap do
    spr.fillCircle(cx - 5, cy - 3, 2, TFT_BLACK);
    spr.fillCircle(cx + 5, cy - 3, 2, TFT_BLACK);
    if (lv <= 2) {
        spr.drawLine(cx - 5, cy + 5, cx, cy + 8, TFT_BLACK);
        spr.drawLine(cx, cy + 8, cx + 5, cy + 5, TFT_BLACK);
    } else if (lv <= 5) {
        spr.drawLine(cx - 5, cy + 6, cx + 5, cy + 6, TFT_BLACK);
    } else {
        // Mat gian & rang nanh Demon
        spr.drawLine(cx - 8, cy - 7, cx - 2, cy - 4, TFT_BLACK);
        spr.drawLine(cx + 8, cy - 7, cx + 2, cy - 4, TFT_BLACK);
        spr.fillRect(cx - 5, cy + 4, 10, 5, TFT_BLACK);
        spr.fillTriangle(cx - 4, cy + 4, cx - 2, cy + 8, cx, cy + 4, TFT_WHITE);
        spr.fillTriangle(cx + 4, cy + 4, cx + 2, cy + 8, cx, cy + 4, TFT_WHITE);
    }
}

// Sinh ban do rieng biet cho tung man trong 10 man chinh thuc
void loadMainLevelMap(int lv) {
    gdObjCount = 0;
    gdHasBoss = (lv == 9); // Man 10 co Bossfight
    uint16_t baseColors[10] = {0x019F, 0x02B5, 0x2810, 0x4100, 0x0320, 0x3008, 0x1082, 0x2008, 0x3800, 0x1800};
    gdBgColor = baseColors[lv];

    auto addObj = [&](uint8_t t, uint16_t gx, uint8_t gy, uint8_t p = 0) {
        if (gdObjCount < MAX_GD_OBJS) gdObjs[gdObjCount++] = {t, gx, gy, p};
    };

    // Dat may Deco trang tri xuyen suot man
    for (int x = 10; x < 160; x += 18) addObj(OBJ_DECO, x, 2 + (x % 3), 0);

    // Sinh dia hinh dac trung tung man
    int lenBlocks = 130 + lv * 12;
    if (lv >= 7) addObj(OBJ_SPEED, 15, 10, 2); // Demon bat dau nhanh 2x
    if (lv == 9) addObj(OBJ_SPEED, 45, 10, 3); // Man 10 tang len 3x

    for (int x = 18; x < lenBlocks - 15; x += (11 - lv / 3)) {
        int pattern = (x + lv * 3) % 6;
        if (pattern == 0) {
            addObj(OBJ_SPIKE, x, 10);
            if (lv >= 4) addObj(OBJ_SPIKE, x + 1, 10);
        } else if (pattern == 1) {
            addObj(OBJ_BLOCK, x, 10);
            addObj(OBJ_BLOCK, x + 1, 10);
            addObj(OBJ_BLOCK, x + 2, 9);
            if (lv >= 3) addObj(OBJ_SPIKE, x + 2, 10);
        } else if (pattern == 2) {
            addObj(OBJ_PAD, x, 10);
            addObj(OBJ_BLOCK, x + 3, 7);
            addObj(OBJ_BLOCK, x + 4, 7);
        } else if (pattern == 3) {
            addObj(OBJ_TRAP, x, 10); // Bay gai an
            if (lv >= 5) addObj(OBJ_COLOR, x + 2, 9, (lv + x) % 6);
        } else if (pattern == 4) {
            addObj(OBJ_BLOCK, x, 10);
            addObj(OBJ_SPIKE, x + 1, 10);
            addObj(OBJ_BLOCK, x + 2, 10);
        } else {
            addObj(OBJ_SPIKE, x, 10);
            if (lv >= 6) addObj(OBJ_SPEED, x + 3, 10, (x % 3) + 1);
        }
    }
}

void startGDRun(bool fromStartPos = false) {
    gdPx = 0;
    gdPy = 176;
    gdVy = 0;
    gdGrounded = true;
    gdSpeedMult = 1.0f;
    bossY = 90; bossShotX = -20;

    if (fromStartPos) {
        for (int i = 0; i < gdObjCount; i++) {
            if (gdObjs[i].type == OBJ_STARTPOS) {
                gdPx = gdObjs[i].gx * 16.0f;
                gdPy = gdObjs[i].gy * 16.0f;
                break;
            }
        }
    }
    for (int i = 0; i < 12; i++) { gdTrailX[i] = gdPx; gdTrailY[i] = gdPy; }
    gdScreen = 1;
}

// ================= MENU MY LEVELS & LEVEL EDITOR =================
String customLevels[12];
int customLevelCount = 0;

void scanCustomLevels() {
    customLevelCount = 0;
    File root = LittleFS.open("/");
    if (!root) return;
    File f = root.openNextFile();
    while (f && customLevelCount < 12) {
        String n = String(f.name());
        if (!n.startsWith("/")) n = "/" + n;
        if (n.endsWith(".gd")) customLevels[customLevelCount++] = n;
        f = root.openNextFile();
    }
}

void saveCustomLevel(String fname) {
    File f = LittleFS.open(fname, "w");
    if (f) {
        f.write((uint8_t*)&gdObjCount, sizeof(int));
        f.write((uint8_t*)gdObjs, sizeof(GDObject) * gdObjCount);
        f.close();
    }
}

void loadCustomLevel(String fname) {
    gdObjCount = 0;
    gdHasBoss = false;
    gdBgColor = 0x019F;
    File f = LittleFS.open(fname, "r");
    if (f) {
        f.read((uint8_t*)&gdObjCount, sizeof(int));
        if (gdObjCount > MAX_GD_OBJS) gdObjCount = MAX_GD_OBJS;
        f.read((uint8_t*)gdObjs, sizeof(GDObject) * gdObjCount);
        f.close();
    }
}

int edTab = 0; // 0: BUILD, 1: EDIT, 2: DELETE
int edSelectedBuildType = OBJ_BLOCK;
int edSelectedParam = 1; // Speed 0..4 hoac Color 0..5
int edScrollGx = 0;
int edSelectedObjIdx = -1;

void runLevelEditor() {
    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        // Thanh cong cu tren cung
        if (inRect(mx, my, 274, 2, 42, 20)) {
saveCustomLevel(gdActiveCustomFile);
scanCustomLevels();
gdScreen = 3; return;
}
if (inRect(mx, my, 214, 2, 56, 20)) {
saveCustomLevel(gdActiveCustomFile);
gdIsCustomLevel = true;
gdIsPlaytest = true;
startGDRun(true);
return;
}
// Nut cuon luoi trai / phai
if (inRect(mx, my, 4, 2, 34, 20)) { edScrollGx = max(0, edScrollGx - 4); return; }
if (inRect(mx, my, 42, 2, 34, 20)) { edScrollGx += 4; return; }
// 3 Tab o day man hinh (y = 214..240)
if (inRect(mx, my, 4, 214, 100, 24)) { edTab = 0; return; }
if (inRect(mx, my, 110, 214, 100, 24)) { edTab = 1; return; }
if (inRect(mx, my, 216, 214, 100, 24)) { edTab = 2; return; }
// Bang chon con cua tung Tab (y = 184..210)
if (edTab == 0 && my >= 184 && my <= 210) {
int slot = mx / 40; // 8 vat the
uint8_t types[8] = {OBJ_BLOCK, OBJ_SPIKE, OBJ_PAD, OBJ_TRAP, OBJ_DECO, OBJ_STARTPOS, OBJ_COLOR, OBJ_SPEED};
if (slot >= 0 && slot < 8) {
if (edSelectedBuildType == types[slot]) {
// Bam lan nua vao Speed/Color de doi muc (0.5x..4x)
edSelectedParam = (edSelectedParam + 1) % 5;
} else {
edSelectedBuildType = types[slot];
edSelectedParam = (edSelectedBuildType == OBJ_SPEED) ? 2 : 0;
}
}
return;
}
if (edTab == 1 && my >= 184 && my <= 210 && edSelectedObjIdx != -1) {
if (mx < 64) gdObjs[edSelectedObjIdx].gx = max(0, (int)gdObjs[edSelectedObjIdx].gx - 1);
else if (mx < 128) gdObjs[edSelectedObjIdx].gx++;
else if (mx < 192) gdObjs[edSelectedObjIdx].gy = max(1, (int)gdObjs[edSelectedObjIdx].gy - 1);
else if (mx < 256) gdObjs[edSelectedObjIdx].gy = min(10, (int)gdObjs[edSelectedObjIdx].gy + 1);
else gdObjs[edSelectedObjIdx].param = (gdObjs[edSelectedObjIdx].param + 1) % 5;
return;
}
// Thao tac tren vung luoi (y = 24..180, moi o 16x16, 10 hang)
if (my >= 24 && my <= 180) {
int gx = edScrollGx + (mx / 16);
int gy = (my - 24) / 16;
if (gy > 10) gy = 10;
int hitIdx = -1;
for (int i = 0; i < gdObjCount; i++) {
if (gdObjs[i].gx == gx && gdObjs[i].gy == gy) { hitIdx = i; break; }
}
if (edTab == 0) { // BUILD
if (hitIdx != -1) {
gdObjs[hitIdx] = {(uint8_t)edSelectedBuildType, (uint16_t)gx, (uint8_t)gy, (uint8_t)edSelectedParam};
} else if (gdObjCount < MAX_GD_OBJS) {
gdObjs[gdObjCount++] = {(uint8_t)edSelectedBuildType, (uint16_t)gx, (uint8_t)gy, (uint8_t)edSelectedParam};
}
} else if (edTab == 1) { // EDIT
edSelectedObjIdx = hitIdx;
} else if (edTab == 2 && hitIdx != -1) { // DELETE
for (int j = hitIdx; j + 1 < gdObjCount; j++) gdObjs[j] = gdObjs[j + 1];
gdObjCount--;
edSelectedObjIdx = -1;
}
}
}
spr.fillSprite(0x0841);
// Ve luoi toa do
for (int c = 0; c <= 20; c++) spr.drawFastVLine(c * 16, 24, 160, 0x18E3);
for (int r = 0; r <= 10; r++) spr.drawFastHLine(0, 24 + r * 16, 320, 0x18E3);
// Ve cac vat the dang co trong man
const char* spdLabels[5] = {"0.5x", "1x", "2x", "3x", "4x"};
for (int i = 0; i < gdObjCount; i++) {
int sx = ((int)gdObjs[i].gx - edScrollGx) * 16;
int sy = 24 + gdObjs[i].gy * 16;
if (sx < -16 || sx > 320) continue;
uint8_t t = gdObjs[i].type;
if (t == OBJ_BLOCK) { spr.fillRect(sx, sy, 16, 16, TFT_BLUE); spr.drawRect(sx, sy, 16, 16, TFT_WHITE); }
else if (t == OBJ_SPIKE) { spr.fillTriangle(sx, sy + 16, sx + 8, sy, sx + 16, sy + 16, TFT_RED); }
else if (t == OBJ_PAD) { spr.fillRect(sx + 2, sy + 11, 12, 5, TFT_YELLOW); }
else if (t == OBJ_TRAP) { spr.drawTriangle(sx, sy + 16, sx + 8, sy + 4, sx + 16, sy + 16, TFT_ORANGE); }
else if (t == OBJ_DECO) { spr.fillCircle(sx + 8, sy + 8, 6, TFT_LIGHTGREY); }
else if (t == OBJ_STARTPOS) { spr.fillRect(sx + 2, sy, 3, 16, TFT_GREEN); spr.fillTriangle(sx + 5, sy, sx + 15, sy + 5, sx + 5, sy + 10, TFT_GREEN); }
else if (t == OBJ_COLOR) { spr.fillCircle(sx + 8, sy + 8, 7, gdPalette[gdObjs[i].param % 8]); spr.drawCircle(sx + 8, sy + 8, 7, TFT_WHITE); }
else if (t == OBJ_SPEED) {
spr.fillRoundRect(sx + 1, sy, 14, 16, 4, TFT_MAGENTA);
spr.setTextColor(TFT_WHITE, TFT_MAGENTA); spr.drawString(spdLabels[gdObjs[i].param % 5], sx, sy + 4, 1);
}
if (edTab == 1 && edSelectedObjIdx == i) spr.drawRect(sx - 1, sy - 1, 18, 18, TFT_YELLOW);
}
// Thanh tren cung Editor
spr.fillRect(0, 0, 320, 23, TFT_NAVY);
spr.fillRoundRect(4, 2, 34, 19, 3, TFT_DARKGREY); spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString("<<", 14, 5, 1);
spr.fillRoundRect(42, 2, 34, 19, 3, TFT_DARKGREY); spr.drawString(">>", 52, 5, 1);
spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("X:" + String(edScrollGx), 82, 5, 1);
spr.fillRoundRect(214, 2, 56, 19, 3, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("PLAYTEST", 218, 5, 1);
spr.fillRoundRect(274, 2, 42, 19, 3, TFT_MAROON); spr.drawString("LUU", 285, 5, 1);
// Thanh cong cu con (y = 184..210)
spr.fillRect(0, 184, 320, 28, 0x1082);
if (edTab == 0) {
const char* bNames[8] = {"Blk", "Spk", "Pad", "Trp", "Dec", "Pos", "Col", spdLabels[edSelectedParam % 5]};
uint8_t types[8] = {OBJ_BLOCK, OBJ_SPIKE, OBJ_PAD, OBJ_TRAP, OBJ_DECO, OBJ_STARTPOS, OBJ_COLOR, OBJ_SPEED};
for (int i = 0; i < 8; i++) {
bool sel = (edSelectedBuildType == types[i]);
spr.fillRoundRect(i * 40 + 1, 186, 38, 24, 3, sel ? TFT_BLUE : 0x2945);
spr.setTextColor(sel ? TFT_YELLOW : TFT_WHITE, sel ? TFT_BLUE : 0x2945);
spr.drawString(bNames[i], i * 40 + 6, 193, 1);
}
} else if (edTab == 1) {
if (edSelectedObjIdx != -1) {
const char* eBtns[5] = {"< Trai", "Phai >", "Len ^", "Xuong v", "Doi GiaTri"};
for (int i = 0; i < 5; i++) {
spr.fillRoundRect(i * 64 + 2, 186, 60, 24, 3, TFT_DARKGREEN);
spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString(eBtns[i], i * 64 + 6, 193, 1);
}
} else {
spr.setTextColor(TFT_YELLOW, 0x1082); spr.drawString("Cham vao 1 vat the tren luoi de sua!", 45, 193, 1);
}
} else {
spr.setTextColor(TFT_RED, 0x1082); spr.drawString("CHE DO XOA: Cham vao vat the de xoa bo!", 40, 193, 1);
}
// 3 Tab chinh o day
auto drawEdTab = [&](int x, const char* txt, bool act, uint16_t col) {
spr.fillRoundRect(x, 214, 100, 24, 4, act ? col : 0x2104);
spr.setTextColor(TFT_WHITE, act ? col : 0x2104);
spr.setTextDatum(MC_DATUM); spr.drawString(txt, x + 50, 226, 2); spr.setTextDatum(TL_DATUM);
};
drawEdTab(4, "BUILD", edTab == 0, TFT_BLUE);
drawEdTab(110, "EDIT", edTab == 1, TFT_DARKGREEN);
drawEdTab(216, "DELETE", edTab == 2, TFT_MAROON);
drawCursor(); spr.pushSprite(0, 0);
}
// ================= MINI-GAME MO KHOA: CA MAP CAN CA CON =================
float sharkY = 120;
int fishX = 320, fishY = 100, fishSize = 6, sharkScore = 0;
void runSharkMiniGame() {
if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { gdScreen = 0; return; }
if (rawActionHeld) sharkY = max(30.0f, sharkY - 4.5f);
else sharkY = min(215.0f, sharkY + 3.5f);
fishX -= 4;
if (fishX < -20) {
fishX = 320; fishY = random(40, 210);
fishSize = (random(0, 4) == 0) ? 18 : random(5, 11); // Ca map to hon thi phai ne!
}
if (abs(65 - fishX) < (14 + fishSize) && abs((int)sharkY - fishY) < (12 + fishSize)) {
if (fishSize <= 12) {
sharkScore += 10; fishX = 320; fishY = random(40, 210); playUiBeep(1800, 20);
} else {
sharkScore = 0; fishX = 320; playUiBeep(400, 80);
}
}
spr.fillSprite(0x019F);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("CA MAP CAN CA CON | Diem: " + String(sharkScore), 8, 4, 1);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("THOAT", 280, 5, 1);
// Ve Ca Map nguoi choi
spr.fillTriangle(45, (int)sharkY - 10, 45, (int)sharkY + 10, 82, (int)sharkY, TFT_CYAN);
spr.fillTriangle(35, (int)sharkY - 8, 35, (int)sharkY + 8, 48, (int)sharkY, TFT_BLUE);
spr.fillCircle(70, (int)sharkY - 3, 2, TFT_BLACK);
// Ve Ca Con (Xanh/Vang) hoac Ca Map Khong Lo (Do)
uint16_t fCol = (fishSize <= 12) ? TFT_YELLOW : TFT_RED;
spr.fillCircle(fishX, fishY, fishSize, fCol);
spr.fillTriangle(fishX + fishSize, fishY, fishX + fishSize + 8, fishY - 6, fishX + fishSize + 8, fishY + 6, fCol);
spr.pushSprite(0, 0);
}
// ================= VONG LAP CHINH GEOMETRY DASH =================
void runGeometryDash() {
const char* lvNames[10] = {
"1. Stereo Madness", "2. Back On Track", "3. Polargeist", "4. Dry Out", "5. Base After Base",
"6. Can't Let Go", "7. Jumper", "8. Time Machine [Demon]", "9. Cycles [Demon]", "10. Deadlocked [BOSS]"
};
// SCREEN 0: MENU CHINH GD
if (gdScreen == 0) {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 14, 128, 56, 36)) gdLevel = (gdLevel + 9) % 10;
else if (inRect(mx, my, 250, 128, 56, 36)) gdLevel = (gdLevel + 1) % 10;
else if (inRect(mx, my, 80, 128, 160, 36)) {
gdIsCustomLevel = false; gdIsPlaytest = false; gdAtt = 1;
loadMainLevelMap(gdLevel);
startGDRun(false);
return;
}
// Hang nut duoi: Skin Kit | My Levels (Editor) | Noclip | Ca Map
else if (inRect(mx, my, 10, 178, 72, 36)) { gdScreen = 2; return; }
else if (inRect(mx, my, 88, 178, 82, 36)) { scanCustomLevels(); gdScreen = 3; return; }
else if (inRect(mx, my, 176, 178, 66, 36)) { gdNoclip = !gdNoclip; return; }
else if (inRect(mx, my, 248, 178, 62, 36)) {
if (isAllMainBeaten() || gdNoclip) { gdScreen = 5; return; }
}
}
spr.fillSprite(0x019F);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("GEOMETRY DASH v2.5", 8, 4, 2);
spr.setTextColor(TFT_RED, TFT_NAVY); spr.drawString("Demons: " + String(sysCfg.gdDemons), 185, 4, 2);
drawHomeButton();
// Ve Emoji do kho & Ten man
drawDifficultyEmoji(160, 52, gdLevel);
spr.setTextDatum(MC_DATUM);
spr.setTextColor(TFT_YELLOW, 0x019F); spr.drawString(lvNames[gdLevel], 160, 82, 2);
spr.setTextColor(TFT_WHITE, 0x019F);
spr.drawString("Tien do: " + String(sysCfg.gdBest[gdLevel]) + "%", 160, 104, 2);
spr.setTextDatum(TL_DATUM);
spr.fillRoundRect(14, 128, 56, 36, 4, TFT_DARKGREY); spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString("<", 38, 138, 2);
spr.fillRoundRect(80, 128, 160, 36, 5, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("CHOI NGAY", 122, 138, 2);
spr.fillRoundRect(250, 128, 56, 36, 4, TFT_DARKGREY); spr.drawString(">", 274, 138, 2);
// 4 Nut chuc nang phia duoi
spr.fillRoundRect(10, 178, 72, 36, 4, TFT_BLUE); spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.drawString("SKIN KIT", 16, 190, 1);
spr.fillRoundRect(88, 178, 82, 36, 4, 0x4010); spr.drawString("MY LEVELS", 96, 190, 1);
spr.fillRoundRect(176, 178, 66, 36, 4, gdNoclip ? TFT_ORANGE : 0x2945); spr.drawString(gdNoclip ? "NOCLIP:ON" : "NOCLIP", 181, 190, 1);
bool sharkOpen = isAllMainBeaten();
spr.fillRoundRect(248, 178, 62, 36, 4, sharkOpen ? TFT_CYAN : TFT_DARKGREY);
spr.setTextColor(sharkOpen ? TFT_BLACK : TFT_LIGHTGREY, sharkOpen ? TFT_CYAN : TFT_DARKGREY);
spr.drawString(sharkOpen ? "CA MAP!" : "KHOA", 256, 190, 1);
drawCursor(); spr.pushSprite(0, 0); return;
}
// SCREEN 2: SKIN KIT & THANH TUU
if (gdScreen == 2) {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { gdScreen = 0; return; }
if (inRect(mx, my, 16, 86, 86, 26)) { sysCfg.gdSkinId = (sysCfg.gdSkinId + 1) % 8; saveConfig(); }
else if (inRect(mx, my, 114, 86, 92, 26)) { sysCfg.gdColPrimary = (sysCfg.gdColPrimary + 1) % 8; saveConfig(); }
else if (inRect(mx, my, 214, 86, 92, 26)) { sysCfg.gdColSecondary = (sysCfg.gdColSecondary + 1) % 8; saveConfig(); }
}
spr.fillSprite(0x1082);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("ICON KIT & THANH TUU", 8, 4, 2);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("BACK", 282, 5, 1);
// Xem truoc Cube chi tiet
drawDetailedCube(spr, 144, 34, 32, sysCfg.gdSkinId, gdPalette[sysCfg.gdColPrimary], gdPalette[sysCfg.gdColSecondary]);
spr.setTextColor(TFT_YELLOW, 0x1082);
spr.drawString("Demons: " + String(sysCfg.gdDemons) + " | Verify Map: " + String(sysCfg.gdSelfCreatedCount), 14, 70, 1);
spr.fillRoundRect(16, 86, 86, 26, 4, TFT_BLUE); spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.drawString("Kieu Skin", 26, 93, 1);
spr.fillRoundRect(114, 86, 92, 26, 4, TFT_DARKGREEN); spr.drawString("Mau Chinh", 126, 93, 1);
spr.fillRoundRect(214, 86, 92, 26, 4, 0x4010); spr.drawString("Mau Phu", 232, 93, 1);
// Danh sach thanh tuu
spr.fillRect(12, 118, 296, 116, 0x18E3);
int achDone = 0;
for (int i = 0; i < 10; i++) if (sysCfg.gdAchievements & (1 << i)) achDone++;
spr.setTextColor(TFT_CYAN, 0x18E3);
spr.drawString("THANH TUU DA MO (" + String(achDone) + "/10):", 18, 122, 1);
for (int i = 0; i < 6; i++) {
bool ok = (sysCfg.gdAchievements & (1 << i));
spr.setTextColor(ok ? TFT_GREEN : TFT_LIGHTGREY, 0x18E3);
spr.drawString((ok ? "[OK] " : "[  ] ") + String(gdAchNames[i]), 18, 136 + i * 15, 1);
}
drawCursor(); spr.pushSprite(0, 0); return;
}
// SCREEN 3: MENU MY LEVELS (CO 3 NUT: PLAY | EDIT | DEL)
if (gdScreen == 3) {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { gdScreen = 0; return; }
if (inRect(mx, my, 150, 2, 120, 20)) {
// Tao file man choi moi
String newName = "/custom_" + String(millis() % 10000) + ".gd";
gdObjCount = 0;
gdActiveCustomFile = newName;
saveCustomLevel(newName);
edScrollGx = 0; edTab = 0;
gdScreen = 4; return;
}
for (int i = 0; i < customLevelCount && i < 6; i++) {
int ry = 32 + i * 32;
if (inRect(mx, my, 165, ry, 44, 24)) { // PLAY
loadCustomLevel(customLevels[i]);
gdActiveCustomFile = customLevels[i];
gdIsCustomLevel = true; gdIsPlaytest = false; gdAtt = 1;
startGDRun(false); return;
} else if (inRect(mx, my, 214, ry, 46, 24)) { // EDIT
loadCustomLevel(customLevels[i]);
gdActiveCustomFile = customLevels[i];
edScrollGx = 0; edTab = 0;
gdScreen = 4; return;
} else if (inRect(mx, my, 265, ry, 44, 24)) { // DEL
LittleFS.remove(customLevels[i]);
scanCustomLevels(); return;
}
}
}
spr.fillSprite(0x10A2);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("MY LEVELS", 8, 4, 2);
spr.fillRoundRect(150, 2, 120, 20, 3, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("+ TAO MAN MOI", 162, 5, 1);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("BACK", 282, 5, 1);
if (customLevelCount == 0) {
spr.setTextColor(TFT_LIGHTGREY, 0x10A2);
spr.drawString("Chua co man nao. Bam '+ TAO MAN MOI'!", 35, 115, 2);
} else {
for (int i = 0; i < customLevelCount && i < 6; i++) {
int ry = 32 + i * 32;
spr.fillRoundRect(8, ry, 304, 26, 4, 0x18E3);
spr.setTextColor(TFT_WHITE, 0x18E3);
spr.drawString(customLevels[i].substring(1), 14, ry + 6, 1);
spr.fillRoundRect(165, ry + 1, 44, 24, 3, TFT_DARKGREEN); spr.drawString("PLAY", 173, ry + 7, 1);
spr.fillRoundRect(214, ry + 1, 46, 24, 3, TFT_BLUE); spr.drawString("EDIT", 224, ry + 7, 1);
spr.fillRoundRect(265, ry + 1, 44, 24, 3, TFT_MAROON); spr.drawString("DEL", 276, ry + 7, 1);
}
}
drawCursor(); spr.pushSprite(0, 0); return;
}
// SCREEN 4: LEVEL EDITOR
if (gdScreen == 4) { runLevelEditor(); return; }
// SCREEN 5: MINI-GAME CA MAP CAN CA CON
if (gdScreen == 5) { runSharkMiniGame(); return; }
// SCREEN 1: DANG CHOI GAME / PLAYTEST
if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 272, 2, 44, 20)) {
gdScreen = gdIsPlaytest ? 4 : (gdIsCustomLevel ? 3 : 0);
return;
}
if (rawActionHeld && gdGrounded) {
gdVy = -7.8f;
gdGrounded = false;
}
gdVy += 0.48f;
gdPy += gdVy;
gdGrounded = false;
if (gdPy >= 176.0f) {
gdPy = 176.0f;
gdVy = 0;
gdGrounded = true;
}
float baseSpd = 4.2f * gdSpeedMult;
gdPx += baseSpd;
// Luu quy dao trail
for (int i = 0; i < 11; i++) { gdTrailX[i] = gdTrailX[i + 1]; gdTrailY[i] = gdTrailY[i + 1]; }
gdTrailX[11] = gdPx; gdTrailY[11] = gdPy;
int maxX = 2200;
for (int i = 0; i < gdObjCount; i++) {
int ox = gdObjs[i].gx * 16 + 16;
if (ox + 200 > maxX) maxX = ox + 200;
}
int pct = constrain((int)(gdPx * 100 / maxX), 0, 100);
if (!gdNoclip && !gdIsCustomLevel && pct > sysCfg.gdBest[gdLevel]) {
sysCfg.gdBest[gdLevel] = pct;
saveConfig();
}
spr.fillSprite(gdBgColor);
spr.fillRect(0, 192, 320, 48, 0x0841);
spr.drawFastHLine(0, 192, 320, TFT_WHITE);
// Ve quy dao nhay neu dang Playtest
if (gdIsPlaytest) {
for (int i = 0; i < 11; i++) {
int tx = (int)(gdTrailX[i] - gdPx) + 58;
int ty = (int)gdTrailY[i] + 8;
if (tx >= 0 && tx < 320) spr.fillCircle(tx, ty, 2, TFT_YELLOW);
}
}
bool died = false;
const float spdVals[5] = {0.6f, 1.0f, 1.35f, 1.7f, 2.1f};
for (int i = 0; i < gdObjCount; i++) {
int sx = (gdObjs[i].gx * 16) - (int)gdPx + 50;
int sy = 16 + gdObjs[i].gy * 16;
if (sx < -24 || sx > 330) continue;
uint8_t t = gdObjs[i].type;
if (t == OBJ_DECO) {
spr.fillCircle(sx + 8, sy + 8, 8, 0x7BEF);
spr.fillCircle(sx + 16, sy + 10, 6, 0x7BEF);
} else if (t == OBJ_BLOCK) {
spr.fillRect(sx, sy, 16, 16, TFT_BLUE);
spr.drawRect(sx, sy, 16, 16, TFT_CYAN);
if (sx < 64 && sx + 15 > 50 && gdPy + 16 >= sy && gdPy + 16 <= sy + 12 && gdVy >= 0) {
gdPy = sy - 16; gdVy = 0; gdGrounded = true;
} else if (sx < 62 && sx + 14 > 52 && gdPy + 14 > sy + 4 && gdPy < sy + 14) {
died = true;
}
} else if (t == OBJ_SPIKE) {
spr.fillTriangle(sx, sy + 16, sx + 8, sy + 2, sx + 16, sy + 16, TFT_RED);
spr.drawTriangle(sx, sy + 16, sx + 8, sy + 2, sx + 16, sy + 16, TFT_WHITE);
if (sx < 61 && sx + 13 > 53 && gdPy + 14 > sy + 5 && gdPy < sy + 15) died = true;
} else if (t == OBJ_PAD) {
spr.fillRect(sx + 2, sy + 11, 12, 5, TFT_YELLOW);
if (sx < 64 && sx + 14 > 50 && gdPy + 16 >= sy + 8 && gdPy <= sy + 16) {
gdVy = -11.2f; gdGrounded = false; playUiBeep(1900, 20);
}
} else if (t == OBJ_TRAP) {
// Bay gai an: khi lai gan cach 75px moi bat len!
if (sx < 130) {
spr.fillTriangle(sx, sy + 16, sx + 8, sy + 2, sx + 16, sy + 16, TFT_ORANGE);
if (sx < 61 && sx + 13 > 53 && gdPy + 14 > sy + 5) died = true;
} else {
spr.drawFastHLine(sx + 2, sy + 15, 12, TFT_ORANGE);
}
} else if (t == OBJ_COLOR) {
spr.drawCircle(sx + 8, sy + 8, 7, gdPalette[gdObjs[i].param % 8]);
if (abs(sx - 50) < 10) gdBgColor = gdPalette[gdObjs[i].param % 8];
} else if (t == OBJ_SPEED) {
uint16_t pCols[5] = {TFT_CYAN, TFT_GREEN, TFT_YELLOW, TFT_ORANGE, TFT_RED};
spr.fillRoundRect(sx + 2, sy - 8, 12, 24, 4, pCols[gdObjs[i].param % 5]);
if (abs(sx - 50) < 12) {
gdSpeedMult = spdVals[gdObjs[i].param % 5];
if (gdObjs[i].param == 4) unlockGDAchievement(7); // Cham cong 4x
}
}
}
// BOSSFIGHT O MAN 10
if (gdHasBoss) {
bossY += bossVy;
if (bossY < 40 || bossY > 145) bossVy = -bossVy;
bossShotX -= 6;
if (bossShotX < -20) { bossShotX = 260; bossShotY = (int)bossY + 12; }
// Ve Boss Quai Vat Do
spr.fillRoundRect(265, (int)bossY, 34, 34, 6, TFT_MAROON);
spr.drawRoundRect(265, (int)bossY, 34, 34, 6, TFT_RED);
spr.fillRect(272, (int)bossY + 8, 6, 6, TFT_YELLOW);
spr.fillRect(286, (int)bossY + 8, 6, 6, TFT_YELLOW);
// Cau lua Boss ban ra
spr.fillCircle(bossShotX, bossShotY, 6, TFT_ORANGE);
if (abs(bossShotX - 58) < 12 && abs(bossShotY - ((int)gdPy + 8)) < 12) died = true;
}
// Ve Cube nhan vat voi Skin & Mau da chon
drawDetailedCube(spr, 50, (int)gdPy, 16, sysCfg.gdSkinId, gdPalette[sysCfg.gdColPrimary], gdPalette[sysCfg.gdColSecondary]);
if (died && !gdNoclip) {
gdAtt++;
sysCfg.gdTotalAttempts++;
if (sysCfg.gdTotalAttempts >= 100) unlockGDAchievement(8);
playUiBeep(350, 40);
startGDRun(gdIsPlaytest);
return;
}
// Hoan thanh man choi (100%)
if (gdPx >= maxX) {
if (!gdNoclip && !gdIsPlaytest) {
if (!gdIsCustomLevel) {
sysCfg.gdBest[gdLevel] = 100;
if (gdLevel == 0) unlockGDAchievement(0);
if (gdLevel >= 3) unlockGDAchievement(1);
if (gdLevel >= 7) { sysCfg.gdDemons++; unlockGDAchievement(2); }
if (gdLevel == 9) unlockGDAchievement(3);
if (isAllMainBeaten()) unlockGDAchievement(9);
} else {
// Verify man choi tu tao thanh cong!
sysCfg.gdSelfCreatedCount++;
if (sysCfg.gdSelfCreatedCount >= 1) unlockGDAchievement(4);
if (sysCfg.gdSelfCreatedCount >= 10) unlockGDAchievement(5);
if (sysCfg.gdSelfCreatedCount >= 20) unlockGDAchievement(6);
}
saveConfig();
}
gdScreen = gdIsPlaytest ? 4 : (gdIsCustomLevel ? 3 : 0);
return;
}
// Thanh HUD tren cung
spr.setTextColor(TFT_WHITE, gdBgColor);
String hud = "Att:" + String(gdAtt) + " | " + String(pct) + "%";
if (gdNoclip) hud += " [NOCLIP - K.CongNhan]";
if (gdIsPlaytest) hud += " [PLAYTEST]";
spr.drawString(hud, 8, 5, 1);
spr.fillRoundRect(272, 2, 44, 20, 3, TFT_MAROON);
spr.setTextColor(TFT_WHITE, TFT_MAROON);
spr.drawString(gdIsPlaytest ? "STOP" : "EXIT", 280, 5, 1);
spr.pushSprite(0, 0);
}
