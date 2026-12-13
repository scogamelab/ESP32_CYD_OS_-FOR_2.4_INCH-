#pragma once
#include "os_core.h"
#include "app_geodash.h"
#include "apps_games2.h"

// ================= 1. TAP TAP DASH v2.0 (8 CHIEU & 3 CAP DO KHO) =================
struct TtdNode8 { int x; int y; int dir; };
TtdNode8 ttdPath8[90];
int ttdCount8 = 0;
bool ttdRun8 = false;
float ttdX8 = 160, ttdY8 = 160;
int ttdCurDir = 0;   // 0..7 (8 huong)
int ttdNextDir = 0;
int ttdScore8 = 0, ttdBest8 = 0;

// 8 vector huong: 0:Len, 1:CheoTrenPhai, 2:Phai, 3:CheoDuoiPhai, 4:Xuong, 5:CheoDuoiTrai, 6:Trai, 7:CheoTrenTrai
const int ttdDX8[8] = {0, 1, 1, 1, 0, -1, -1, -1};
const int ttdDY8[8] = {-1, -1, 0, 1, 1, 1, 0, -1};

void initTapTapDash8() {
    ttdCount8 = 0;
    int cx = 160, cy = 160;
    int d = 0; // Bat dau di len
    for (int i = 0; i < 85; i++) {
        int len = random(65, 110);
        ttdPath8[ttdCount8++] = {cx, cy, d};
        cx += ttdDX8[d] * len;
        cy += ttdDY8[d] * len;
        // Chon huong re ngau nhien trong 8 chieu (khong quay dau 180 do)
        int turn = random(-2, 3);
        if (turn == 0) turn = 1;
        d = (d + turn + 8) % 8;
    }
    ttdPath8[ttdCount8++] = {cx, cy, d};
    ttdX8 = 160; ttdY8 = 160;
    ttdCurDir = ttdPath8[0].dir;
    ttdNextDir = ttdPath8[1].dir;
    ttdScore8 = 0;
    ttdRun8 = true;
}

void runTapTapDash() {
    if (!ttdRun8) {
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_GAMEHUB; return; }
            if (inRect(mx, my, 90, 145, 140, 40)) { initTapTapDash8(); return; }
        }
        spr.fillSprite(0x04A0);
        spr.fillRect(0, 0, 320, 24, TFT_DARKGREEN);
        spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("TAP TAP DASH 8-WAY", 10, 4, 2);
        spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("HUB", 285, 5, 1);

        spr.setTextDatum(MC_DATUM);
        spr.setTextColor(TFT_YELLOW, 0x04A0); spr.drawString("TAP TAP DASH v2.0", 160, 66, 4);
        spr.setTextColor(TFT_WHITE, 0x04A0); spr.drawString("8 Huong | Cap 1 (1x) -> Cap 2 (2x) -> Cap 3 (4x)", 160, 100, 1);
        spr.setTextColor(TFT_CYAN, 0x04A0); spr.drawString("Ky luc: " + String(ttdBest8), 160, 120, 2);
        spr.setTextDatum(TL_DATUM);

        spr.fillRoundRect(90, 145, 140, 40, 6, TFT_ORANGE);
        spr.setTextColor(TFT_BLACK, TFT_ORANGE); spr.drawString("BAT DAU CHOI", 108, 157, 2);
        drawCursor(); spr.pushSprite(0, 0); return;
    }

    // Xac dinh Cap do kho theo diem
    int diffLv = 1;
    float spdMult = 1.0f;
    uint16_t roadCol = 0xF7BE;
    if (ttdScore8 >= 35) { diffLv = 3; spdMult = 2.0f; roadCol = TFT_MAGENTA; }      // Cap 3 (Sieu nhanh)
    else if (ttdScore8 >= 15) { diffLv = 2; spdMult = 1.45f; roadCol = TFT_CYAN; }   // Cap 2 (Nhanh 2x)

    if (rawActionJustPressed) {
        // Tim doan duong gan nhat phia truoc de re dung huong 8 chieu
        int bestSeg = -1;
        float bestD = 9999;
        for (int i = 0; i + 1 < ttdCount8; i++) {
            float dx = ttdPath8[i + 1].x - ttdX8;
            float dy = ttdPath8[i + 1].y - ttdY8;
            float dist = sqrt(dx * dx + dy * dy);
            if (dist < 48.0f && dist < bestD) { bestD = dist; bestSeg = i + 1; }
        }
        if (bestSeg != -1 && bestSeg < ttdCount8) ttdCurDir = ttdPath8[bestSeg].dir;
        else ttdCurDir = (ttdCurDir + 1) % 8;

        ttdScore8++;
        if (ttdScore8 > ttdBest8) ttdBest8 = ttdScore8;
        playUiBeep(1200 + diffLv * 300, 15);
    }

    float spd = 2.5f * spdMult;
    float stepScale = (ttdCurDir % 2 == 1) ? 0.72f : 1.0f; // Can bang toc do di cheo
    ttdX8 += ttdDX8[ttdCurDir] * spd * stepScale;
    ttdY8 += ttdDY8[ttdCurDir] * spd * stepScale;

    int camX = (int)ttdX8 - 160, camY = (int)ttdY8 - 130;
    spr.fillSprite(0x1082);

    bool onRoad = false;
    int roadR = 26;

    for (int i = 0; i + 1 < ttdCount8; i++) {
        int x1 = ttdPath8[i].x, y1 = ttdPath8[i].y;
        int x2 = ttdPath8[i + 1].x, y2 = ttdPath8[i + 1].y;

        // Kiem tra khoang cach tu nhan vat toi doan thang (x1,y1)-(x2,y2)
        float vx = x2 - x1, vy = y2 - y1;
        float wx = ttdX8 - x1, wy = ttdY8 - y1;
        float c1 = wx * vx + wy * vy;
        float c2 = vx * vx + vy * vy;
        float b = (c2 > 0) ? constrain(c1 / c2, 0.0f, 1.0f) : 0.0f;
        float pbx = x1 + b * vx, pby = y1 + b * vy;
        float distToSeg = sqrt((ttdX8 - pbx) * (ttdX8 - pbx) + (ttdY8 - pby) * (ttdY8 - pby));
        if (distToSeg <= roadR) onRoad = true;

        // Ve doan duong rong rai
        int sx1 = x1 - camX, sy1 = y1 - camY, sx2 = x2 - camX, sy2 = y2 - camY;
        if ((sx1 > -60 && sx1 < 380) || (sx2 > -60 && sx2 < 380)) {
            for (int off = -18; off <= 18; off += 6) {
                spr.drawLine(sx1 + off, sy1, sx2 + off, sy2, roadCol);
                spr.drawLine(sx1, sy1 + off, sx2, sy2 + off, roadCol);
            }
            spr.fillCircle(sx2, sy2, 16, roadCol);
            spr.fillCircle(sx2, sy2, 5, TFT_ORANGE); // Diem re
        }
    }

    // Ve nhan vat + mui ten chi huong dang di
    int px = (int)ttdX8 - camX, py = (int)ttdY8 - camY;
    spr.fillCircle(px, py, 9, TFT_RED);
    spr.drawCircle(px, py, 9, TFT_WHITE);
    spr.drawLine(px, py, px + ttdDX8[ttdCurDir] * 16, py + ttdDY8[ttdCurDir] * 16, TFT_YELLOW);

    spr.setTextColor(TFT_WHITE, 0x1082);
    spr.drawString("Diem: " + String(ttdScore8) + " | CAP " + String(diffLv) + (diffLv == 3 ? " (4x)" : (diffLv == 2 ? " (2x)" : " (1x)")), 8, 6, 2);

    if (!onRoad) { playUiBeep(300, 80); delay(300); ttdRun8 = false; }
    spr.pushSprite(0, 0);
}

// ================= 2. CO CARO (10x10 - 5 QUAN THANG) =================
uint8_t caroBoard[10][10]; // 0: Trong, 1: Nguoi (X), 2: May (O)
int caroWinner = 0;
bool caroVsAi = true;
int caroTurn = 1;

void initCaro() {
    memset(caroBoard, 0, sizeof(caroBoard));
    caroWinner = 0; caroTurn = 1;
}

int checkCaroWin() {
    const int dx[4] = {1, 0, 1, 1};
    const int dy[4] = {0, 1, 1, -1};
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            uint8_t p = caroBoard[r][c];
            if (p == 0) continue;
            for (int d = 0; d < 4; d++) {
                int cnt = 1;
                for (int k = 1; k < 5; k++) {
                    int nr = r + dy[d] * k, nc = c + dx[d] * k;
                    if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && caroBoard[nr][nc] == p) cnt++;
                    else break;
                }
                if (cnt >= 5) return p;
            }
        }
    }
    return 0;
}

void aiMoveCaro() {
    // AI tim o gan quan X hoac O nhat de chan / tan cong
    int bestR = 4, bestC = 4, bestScore = -1;
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            if (caroBoard[r][c] != 0) continue;
            int sc = random(1, 5);
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10) {
                        if (caroBoard[nr][nc] == 1) sc += 12;
                        else if (caroBoard[nr][nc] == 2) sc += 15;
                    }
                }
            }
            if (sc > bestScore) { bestScore = sc; bestR = r; bestC = c; }
        }
    }
    if (caroBoard[bestR][bestC] == 0) caroBoard[bestR][bestC] = 2;
}

void runCaroGame() {
    static bool caroInit = false;
    if (!caroInit) { initCaro(); caroInit = true; }

    int cell = 20;
    int ox = 15, oy = 30;

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_GAMEHUB; return; }
        if (inRect(mx, my, 224, 50, 88, 32)) { initCaro(); return; }
        if (inRect(mx, my, 224, 90, 88, 32)) { caroVsAi = !caroVsAi; initCaro(); return; }

        if (caroWinner == 0 && inRect(mx, my, ox, oy, 10 * cell, 10 * cell)) {
            int c = (mx - ox) / cell;
            int r = (my - oy) / cell;
            if (caroBoard[r][c] == 0) {
                caroBoard[r][c] = caroTurn;
                caroWinner = checkCaroWin();
                if (caroWinner == 0) {
                    if (caroVsAi) {
                        aiMoveCaro();
                        caroWinner = checkCaroWin();
                    } else {
                        caroTurn = (caroTurn == 1) ? 2 : 1;
                    }
                }
            }
        }
    }

    spr.fillSprite(0x18E3);
    spr.fillRect(0, 0, 320, 24, TFT_NAVY);
    spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("CO CARO (5 QUAN THANG)", 8, 4, 2);
    spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("HUB", 285, 5, 1);

    // Ve ban co 10x10
    spr.fillRect(ox, oy, 10 * cell, 10 * cell, 0xF7BE);
    for (int i = 0; i <= 10; i++) {
        spr.drawFastVLine(ox + i * cell, oy, 10 * cell, TFT_DARKGREY);
        spr.drawFastHLine(ox, oy + i * cell, 10 * cell, TFT_DARKGREY);
    }
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            int cx = ox + c * cell + cell / 2, cy = oy + r * cell + cell / 2;
            if (caroBoard[r][c] == 1) {
                spr.drawLine(cx - 6, cy - 6, cx + 6, cy + 6, TFT_RED);
                spr.drawLine(cx + 6, cy - 6, cx - 6, cy + 6, TFT_RED);
            } else if (caroBoard[r][c] == 2) {
                spr.drawCircle(cx, cy, 6, TFT_BLUE);
            }
        }
    }

    spr.fillRoundRect(224, 50, 88, 32, 4, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("VAN MOI", 242, 60, 1);
    spr.fillRoundRect(224, 90, 88, 32, 4, TFT_BLUE); spr.drawString(caroVsAi ? "DAU MAY" : "2 NGUOI", 242, 100, 1);

    if (caroWinner != 0) {
spr.setTextColor(TFT_YELLOW, 0x18E3);
spr.drawString(caroWinner == 1 ? "X THANG!" : "O THANG!", 230, 145, 2);
} else {
spr.setTextColor(TFT_WHITE, 0x18E3);
spr.drawString(caroTurn == 1 ? "Luot: X" : "Luot: O", 232, 145, 2);
}
drawCursor(); spr.pushSprite(0, 0);
}
// ================= 3. CO CA NGUA (LUDO MINI 2 DOI: DO vs XANH) =================
int horsePos[2][2] = {{-1, -1}, {-1, -1}}; // -1: Trong chuong, 0..27: Tren duong dua, 28: Ve dich
int horseTurn = 0; // 0: Doi Do (Nguoi), 1: Doi Xanh (May)
int diceVal = 6;
bool diceRolled = false;
void resetCaNgua() {
horsePos[0][0] = -1; horsePos[0][1] = -1;
horsePos[1][0] = -1; horsePos[1][1] = -1;
horseTurn = 0; diceVal = 6; diceRolled = false;
}
void moveHorseLogic(int team, int hIdx, int steps) {
if (horsePos[team][hIdx] == -1) {
if (steps == 6) horsePos[team][hIdx] = 0; // Xuat quan
} else if (horsePos[team][hIdx] < 28) {
horsePos[team][hIdx] = min(28, horsePos[team][hIdx] + steps);
// Kiem tra da ngua doi phuong
int opp = 1 - team;
int myGlobal = (horsePos[team][hIdx] + team * 14) % 28;
for (int j = 0; j < 2; j++) {
if (horsePos[opp][j] >= 0 && horsePos[opp][j] < 28) {
int oppGlobal = (horsePos[opp][j] + opp * 14) % 28;
if (myGlobal == oppGlobal) {
horsePos[opp][j] = -1; // Da ve chuong!
playUiBeep(1800, 40);
}
}
}
}
}
void runCaNguaGame() {
// 28 o vong tron quanh ban co vuong
int trackX[28], trackY[28];
for (int i = 0; i < 28; i++) {
float ang = (i * 2.0f * PI) / 28.0f;
trackX[i] = 115 + (int)(cos(ang) * 84);
trackY[i] = 132 + (int)(sin(ang) * 84);
}
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_GAMEHUB; return; }
if (inRect(mx, my, 224, 190, 88, 32)) { resetCaNgua(); return; }
if (horseTurn == 0) {
// Tung xuc xac
if (!diceRolled && inRect(mx, my, 224, 42, 88, 42)) {
diceVal = random(1, 7);
diceRolled = true;
playUiBeep(1300, 25);
// Neu ca 2 ngua trong chuong ma khong tung ra 6 -> Mat luot
if (horsePos[0][0] == -1 && horsePos[0][1] == -1 && diceVal != 6) {
diceRolled = false; horseTurn = 1;
}
return;
}
// Chon Ngua 1 hoac Ngua 2 de di
if (diceRolled) {
if (inRect(mx, my, 224, 96, 88, 34)) {
moveHorseLogic(0, 0, diceVal);
diceRolled = false;
if (diceVal != 6) horseTurn = 1;
return;
}
if (inRect(mx, my, 224, 138, 88, 34)) {
moveHorseLogic(0, 1, diceVal);
diceRolled = false;
if (diceVal != 6) horseTurn = 1;
return;
}
}
}
}
// Luot cua May (Doi Xanh)
if (horseTurn == 1) {
delay(350);
int aiDice = random(1, 7);
diceVal = aiDice;
int pick = (horsePos[1][0] >= 0 && horsePos[1][0] < 28) ? 0 : 1;
moveHorseLogic(1, pick, aiDice);
if (aiDice != 6) horseTurn = 0;
}
spr.fillSprite(0x0841);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("CO CA NGUA (DO vs XANH)", 8, 4, 2);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("HUB", 285, 5, 1);
// Ve vong dua 28 o
for (int i = 0; i < 28; i++) {
uint16_t c = (i == 0) ? TFT_RED : ((i == 14) ? TFT_CYAN : TFT_LIGHTGREY);
spr.fillCircle(trackX[i], trackY[i], 7, c);
spr.drawCircle(trackX[i], trackY[i], 7, TFT_BLACK);
}
// Chuong Do (Goc tren trai) & Chuong Xanh (Goc duoi phai)
spr.fillRoundRect(10, 32, 42, 42, 5, TFT_MAROON);
spr.fillRoundRect(178, 190, 42, 42, 5, TFT_NAVY);
// Ve quan ngua 2 doi
for (int h = 0; h < 2; h++) {
int rx = (horsePos[0][h] == -1) ? (22 + h * 18) : ((horsePos[0][h] >= 28) ? 105 : trackX[horsePos[0][h]]);
int ry = (horsePos[0][h] == -1) ? 52 : ((horsePos[0][h] >= 28) ? 125 : trackY[horsePos[0][h]]);
spr.fillCircle(rx, ry, 6, TFT_RED); spr.drawCircle(rx, ry, 6, TFT_WHITE);
int bx = (horsePos[1][h] == -1) ? (190 + h * 18) : ((horsePos[1][h] >= 28) ? 125 : trackX[(horsePos[1][h] + 14) % 28]);
int by = (horsePos[1][h] == -1) ? 210 : ((horsePos[1][h] >= 28) ? 138 : trackY[(horsePos[1][h] + 14) % 28]);
spr.fillCircle(bx, by, 6, TFT_CYAN); spr.drawCircle(bx, by, 6, TFT_WHITE);
}
// Bang dieu khien ben phai
spr.fillRoundRect(224, 42, 88, 42, 5, diceRolled ? TFT_DARKGREY : TFT_ORANGE);
spr.setTextColor(TFT_BLACK, diceRolled ? TFT_DARKGREY : TFT_ORANGE);
spr.setTextDatum(MC_DATUM); spr.drawString("XUC XAC: " + String(diceVal), 268, 63, 1);
spr.fillRoundRect(224, 96, 88, 34, 4, diceRolled ? TFT_RED : 0x2945);
spr.setTextColor(TFT_WHITE, diceRolled ? TFT_RED : 0x2945);
spr.drawString("DI NGUA 1", 268, 113, 1);
spr.fillRoundRect(224, 138, 88, 34, 4, diceRolled ? TFT_RED : 0x2945);
spr.drawString("DI NGUA 2", 268, 155, 1);
spr.fillRoundRect(224, 190, 88, 32, 4, TFT_DARKGREEN);
spr.drawString("CHOI LAI", 268, 206, 1);
spr.setTextDatum(TL_DATUM);
drawCursor(); spr.pushSprite(0, 0);
}
// ================= 4. GAME HUB (CHUA TOAN BO 9 GAME) =================
int hubPage = 0; // 0: Trang 1 (5 game), 1: Trang 2 (4 game)
void runGameHubApp() {
struct HubItem { const char* name; AppID id; uint16_t col; };
static const HubItem hubGames[2][5] = {
{
{"GeoDash", APP_GD,       TFT_YELLOW},
{"TapTap8", APP_TAPTAP,   TFT_ORANGE},
{"CoCaro",  APP_CARO,     TFT_BLUE},
{"CaNgua",  APP_CANGUA,   TFT_RED},
{"Square",  APP_PLAT,     0x18E3}
},
{
{"Flappy",  APP_FLAPPY,   0x5E5F},
{"Snake",   APP_SNAKE,    TFT_DARKGREEN},
{"PhaGach", APP_BREAKOUT, TFT_MAROON},
{"VuTru",   APP_SPACE,    0x0010},
{"",        APP_GAMEHUB,  0}
}
};
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 40, 188, 95, 30)) { hubPage = 1 - hubPage; return; }
if (inRect(mx, my, 185, 188, 95, 30)) { hubPage = 1 - hubPage; return; }
int count = (hubPage == 0) ? 5 : 4;
int sz = 46;
int gap = (320 - count * sz) / (count + 1);
for (int i = 0; i < count; i++) {
int ix = gap + i * (sz + gap);
int iy = 80;
if (inRect(mx, my, ix - 4, iy - 4, sz + 8, sz + 22)) {
currentApp = hubGames[hubPage][i].id;
if (currentApp == APP_GD) gdScreen = 0;
return;
}
}
}
spr.fillSprite(0x1082);
spr.fillRect(0, 0, 320, 24, 0x4010);
spr.setTextColor(TFT_CYAN, 0x4010); spr.drawString("CYD GAME HUB (9 GAMES)", 10, 4, 2);
drawHomeButton();
spr.setTextDatum(MC_DATUM);
spr.setTextColor(TFT_YELLOW, 0x1082);
spr.drawString(hubPage == 0 ? "KHO GAME - TRANG 1/2" : "KHO GAME - TRANG 2/2", 160, 48, 2);
spr.setTextDatum(TL_DATUM);
int count = (hubPage == 0) ? 5 : 4;
int sz = 46;
int gap = (320 - count * sz) / (count + 1);
for (int i = 0; i < count; i++) {
int ix = gap + i * (sz + gap);
int iy = 80;
HubItem item = hubGames[hubPage][i];
bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, ix - 4, iy - 4, sz + 8, sz + 22);
if (hov) spr.drawRoundRect(ix - 4, iy - 4, sz + 8, sz + 22, 6, TFT_YELLOW);
spr.fillRoundRect(ix, iy, sz, sz, 9, item.col);
spr.setTextColor(TFT_WHITE, item.col);
spr.setTextDatum(MC_DATUM);
spr.drawString(String(item.name).substring(0, 3), ix + sz / 2, iy + sz / 2, 2);
spr.setTextColor(TFT_WHITE, 0x1082);
spr.drawString(item.name, ix + sz / 2, iy + sz + 11, 1);
spr.setTextDatum(TL_DATUM);
}
spr.fillRoundRect(40, 188, 95, 30, 5, TFT_BLUE);
spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.setTextDatum(MC_DATUM); spr.drawString("< TRANG TRUOC", 87, 203, 1);
spr.fillRoundRect(185, 188, 95, 30, 5, TFT_BLUE);
spr.drawString("TRANG SAU >", 232, 203, 1);
spr.setTextDatum(TL_DATUM);
drawCursor(); spr.pushSprite(0, 0);
}
